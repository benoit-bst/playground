# Linux performance: CPU, memory, OOM and mutex contention

[Training index](../README.md) · [Linux internals](linux.md) · [NUMA](numa_cpu.md) · [Observability](observability.md)

## Interview answer pattern

**Define progress → scope the symptom → gather cheap evidence → form a hypothesis
→ collect a bounded profile/trace → mitigate → verify useful recovery.**

The commands below are examples for authorized Linux environments, not actions
performed on a production host. Replace PID/TID/cgroup paths. Profilers, stack
collection and tracing may need privileges, expose sensitive data, pause threads
or change timing; obtain approval and keep collection bounded.

## 1. How do you diagnose a process using 100% CPU without progressing?

**Short answer:** Define a useful progress counter, identify hot threads, and check CPU
quota and affinity. A bounded profile then separates useful computation from spinning,
retries, allocation/GC work or kernel overhead; validate recovery using completed work
and latency.

### First clarify what “100%” and “progress” mean

Depending on tool mode, 100% can mean one fully used logical CPU or the whole
machine. Inspect per-thread and per-CPU utilization and the container's actual
CPU allocation/quota. A process using one core may be at its legitimate limit.

Define a useful counter: completed requests, processed records, queue drain,
output bytes or iteration checkpoints. CPU consumption alone does not distinguish
valid expensive work from a busy loop, retry storm or spin lock.

### A practical sequence

1. Compare throughput/error/latency with a healthy baseline and the onset timeline.
2. Identify hot threads and whether CPU time is user or kernel time.
3. Inspect CPU quota/throttling, affinity and runnable-queue pressure.
4. Capture a bounded on-CPU profile with symbols matching the deployed build.
5. If needed, compare repeated stacks or syscall behavior to the progress counter.
6. Test one hypothesis and confirm recovered throughput, not merely lower CPU.

Cheap inspection:

```sh
ps -p PID -o pid,stat,pcpu,time,etime,comm
ps -L -p PID -o pid,tid,stat,pcpu,wchan:32,comm
top -H -p PID
cat /proc/PID/status
cat /proc/PID/sched
```

Where supported/approved:

```sh
# A bounded sampling capture; writes a local profiling artifact.
perf record -F 49 -g -p PID -- sleep 10
perf report

# A bounded syscall summary; attaching can perturb execution.
timeout 10s strace -f -c -p PID
```

A lack of syscalls does not prove a hang: useful computation and user-space
spinning can both avoid syscalls. ptrace restrictions, perf_event_paranoid,
container PID mappings and symbols affect these tools.

| Observation | Hypotheses | Next discriminating evidence |
| --- | --- | --- |
| One user-space loop dominates | Infinite loop, retry loop, expensive valid compute | Inputs, loop condition, work counters and code profile |
| Many threads consume CPU in atomics | Spin lock, livelock, contention | Lock/cache-line profile, repeated stacks, scaling test |
| Allocator/GC dominates | Allocation churn, retained heap, collection pressure | Allocation/heap/GC telemetry and workload changes |
| Kernel time dominates | Syscall churn, networking, page faults, reclaim | Kernel stacks, syscall counts, memory/network counters |
| High throttling, little throughput | CPU quota or burst behavior | Actual cpu.max/cpu.stat and request concurrency |
| CPU concentrated on one eligible CPU | Affinity, serial section, hot queue | Thread affinity, queue assignment and NUMA topology |

### Busy loop, deadlock and livelock

- **Busy loop:** repeatedly executes without the intended useful outcome.
- **Deadlock:** participants wait on an unresolvable dependency cycle; sleeping
  deadlocks often consume little CPU, though spin-based deadlocks can consume it.
- **Livelock:** participants keep changing/retrying but make no useful progress.
- **Starvation:** one participant repeatedly fails to obtain a needed resource.

Do not “fix” an unknown spin loop by increasing CPU limits without evidence.
Mitigations might include rollback, stopping repeated work, reducing concurrency
or isolating the affected instance; select them from the observed failure mode.

**Two-minute answer:** “I would define progress, identify the hot threads and
whether the time is user/kernel CPU, inspect quota and affinity, then take a
short profile. I would compare the dominant stacks with progress counters and
recent changes to distinguish useful computation from spinning, GC or retry
amplification, then validate one mitigation.”

## 2. RSS, VSZ and page cache

| Quantity | What it measures | What it does not mean |
| --- | --- | --- |
| VSZ / VIRT | Virtual mappings/reservations in a process address space | Physical RAM allocated solely to that process |
| RSS | Resident pages currently mapped into a process | Unique ownership; shared pages can be counted repeatedly |
| PSS | Resident memory with shared pages proportionally attributed | Exact cgroup charge or application object size |
| Page cache | Kernel-cached file contents | A separate nonoverlapping category from all process RSS |
| cgroup memory.current | Memory charged to a cgroup, including relevant categories | Simply the sum of member-process RSS |

### Examples

1. A process reserves a 100 GiB anonymous mapping without touching most pages:
   VSZ can rise dramatically while RSS barely changes.
2. Several processes map the same shared library: each can include its resident
   pages in RSS. Summing RSS overstates distinct physical pages.
3. A process mmaps a file and touches pages: those file-backed pages can be both
   page cache and part of the process RSS.
4. A process reads a file through buffered I/O: kernel page cache can grow even
   though the full file is not mapped into that process's RSS.

Page cache is often reclaimable, but reclaim has cost. Dirty pages may need
writeback; active working sets cannot be discarded without future misses. tmpfs
and shmem do not behave exactly like clean disk-backed cache.

Useful inspection:

```sh
grep -E 'VmSize|VmRSS|RssAnon|RssFile|RssShmem|VmSwap' /proc/PID/status
cat /proc/PID/smaps_rollup
grep -E 'MemFree|MemAvailable|Cached|Dirty|Writeback|Swap' /proc/meminfo
vmstat 1 5
```

RSS accounting interfaces can differ in precision/timing. smaps-based inspection
is more detailed but may cost more on large address spaces. meminfo Cached is
not a complete one-line explanation of reclaimability.

### Does memory staying high after free() prove a leak?

No. An allocator may retain arenas, fragmentation may prevent returning pages,
other threads may still own objects, caches may be intentional, and shared/file
mappings remain. Compare live allocations/retaining paths over time, workload,
allocator statistics and RSS/PSS before concluding that data is unreachable.

**Two-minute answer:** “VSZ is address-space size, RSS is currently resident mapped
memory, and page cache is kernel-managed cached file data. They are not three
disjoint buckets. I would use PSS/mapping details and cgroup accounting to avoid
counting shared pages twice or misattributing cache.”

## 3. How does the Linux OOM killer work?

**Short answer:** When reclaim and applicable memory constraints cannot satisfy an
allocation, an OOM path may select eligible victims using context and badness scoring.
Distinguish global/memcg OOM from kubelet eviction and userspace killers; exit code 137
alone is not proof.

### The path to OOM

An allocation can trigger reclaim/compaction and possibly swap. If the required
memory cannot be supplied within the relevant constraints, an OOM path may choose
eligible victim processes so memory can be recovered. Behavior depends on
allocation context, kernel configuration, memory policy and cgroup limits.

For ordinary global OOM selection, the badness heuristic accounts for eligible
tasks' memory footprint and oom_score_adj, among other constraints. It is not
simply “kill the largest RSS,” nor does every allocation failure necessarily invoke
an OOM kill. oom_score_adj = -1000 protects a task from normal OOM selection, but
using it broadly can leave the system with poor recovery options.

### Different mechanisms to distinguish

| Mechanism | Scope/evidence |
| --- | --- |
| Kernel global OOM | Host/kernel allocation context and kernel victim logs |
| Kernel memcg OOM | A cgroup/ancestor boundary; memory.events and kernel/runtime evidence |
| systemd-oomd | User-space pressure-based killing policy; daemon/journal evidence |
| Kubernetes eviction | Kubelet node-pressure policy and pod eviction events/status |
| Manual/automated SIGKILL | Signal without OOM mechanism; audit/operator/controller evidence |

A container can hit memory.max while the worker still has free RAM. Conversely,
a worker can be under pressure even when a particular container is below its own
limit. memory.high is primarily pressure/reclaim control, not the same hard
boundary as memory.max. memory.oom.group can change cgroup kill grouping.

Example inspection:

```sh
cat /proc/PID/oom_score
cat /proc/PID/oom_score_adj
cat /proc/PID/cgroup
# Use the actual cgroup v2 path found for this workload:
cat /sys/fs/cgroup/WORKLOAD/memory.current
cat /sys/fs/cgroup/WORKLOAD/memory.max
cat /sys/fs/cgroup/WORKLOAD/memory.events
cat /sys/fs/cgroup/WORKLOAD/memory.stat
```

Check ancestor limits too. Kernel logs/journal and cgroup files may require host
permissions. A killed process no longer has a usable /proc/PID entry; collect
historical telemetry and retained events rather than assuming it still exists.

In Kubernetes, inspect container last termination reason and pod events. Exit
137 is compatible with SIGKILL, not uniquely OOM. Kubernetes OOM scoring uses
QoS/resource-related policy, but Guaranteed does not mean unkillable.

### Mitigation and prevention

Preserve evidence, identify whether this is a limit, leak, burst, cache, placement
or system-pressure problem. Then consider workload/concurrency reduction,
rollback, capacity or carefully justified limits. Add memory/pressure telemetry
and test the peak/recovery path. Disabling OOM protection or adding swap is not a
universal solution, particularly for latency-sensitive workloads.

## 4. How do you identify mutex contention?

**Short answer:** Correlate throughput and latency with lock wait/hold times and
per-thread stacks. Use on-CPU profiles for spinning and off-CPU evidence for blocked
waiters, then verify the contended lock and owner before changing concurrency.

### Distinguish waiting from spinning

A mutex can have a fast user-space path and a blocking path that uses futexes.
Contention may spin briefly before sleeping. Not all futex activity is a mutex:
condition variables, semaphores and runtimes also use futexes.

- A blocked thread can use almost no CPU while hurting request latency.
- A spin lock can consume substantial CPU without useful progress.
- High lock hold time and many short contended acquisitions require different fixes.
- Lock wait time can include scheduler delay and a descheduled owner, not only
  useful work inside the critical section.

### Evidence-driven sequence

1. Correlate latency/throughput with concurrency and per-thread states.
2. Collect on-CPU and off-CPU/wait stacks appropriate to the runtime.
3. Identify the lock/contended call path and, when possible, its owner.
4. Measure wait-time distribution, hold time and contention frequency.
5. Determine why the critical section is long or the owner cannot run.
6. Change the narrowest justified cause and compare under the same workload.

Useful clues include repeated stacks around pthread_mutex_lock, runtime monitor
waits, futex syscalls or atomics. A short scoped strace -f -e futex capture can
show blocking behavior, but is not a complete lock profiler and can perturb timing.

perf lock targets supported **kernel lock** tracing; it is not automatically a
profiler for every user-space pthread mutex. Use runtime-specific mutex/block
profiles or carefully scoped userspace probes when available. Instrumentation,
symbols, kernel features and permissions determine what is possible.

### Common causes and fixes

| Cause | Possible response | Trade-off |
| --- | --- | --- |
| I/O or slow calls under a global lock | Move independent work outside the critical section | Must preserve invariants/lifetime |
| One shared hot map/counter | Shard/partition or use per-thread state | Merge cost and consistency complexity |
| Too much concurrency | Bound workers/admission | Lower parallelism may improve useful throughput |
| Long pauses while holding a lock | Reduce allocations, blocking or descheduling | Requires identifying the actual pause source |
| Inconsistent lock ordering | Define/enforce a global ordering | Needed for deadlock prevention, not just speed |
| Cache-line bouncing/false sharing | Separate hot independent data | More memory; measure rather than guess |

Lock-free is not automatically faster, starvation-free or simpler. Replacing a
mutex without an algorithmic/ownership argument can introduce memory-reclamation
and correctness bugs.

**Two-minute answer:** “I would compare on-CPU and blocked-thread evidence, then
measure the contended path's wait and hold times. I would identify the owner and
why it cannot release quickly, rather than infer contention from CPU alone. I
would validate a targeted change such as shorter critical sections, sharding or
bounded concurrency under the same load.”

## 5. Final interview checklist

- [ ] Define the measurement boundary, CPU convention and useful progress counter.
- [ ] Do not confuse virtual mappings, resident pages and cgroup charges.
- [ ] Establish which OOM/eviction mechanism acted before changing limits.
- [ ] Look off-CPU for sleeping contention and on-CPU for spinning.
- [ ] State profiler overhead, permissions, symbol and sampling limitations.
- [ ] Confirm throughput, tail latency, memory and correctness after mitigation.

## References

- [Linux proc filesystem](https://docs.kernel.org/filesystems/proc.html)
- [Linux memory concepts](https://docs.kernel.org/admin-guide/mm/concepts.html)
- [cgroup v2 memory controller](https://docs.kernel.org/admin-guide/cgroup-v2.html#memory)
- [Pressure Stall Information](https://docs.kernel.org/accounting/psi.html)
- [Kubernetes node-pressure eviction](https://kubernetes.io/docs/concepts/scheduling-eviction/node-pressure-eviction/)
- [perf documentation](https://perfwiki.github.io/main/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| CPU | Central Processing Unit — the processor executing instructions. |
| GC | Garbage Collection — automatic reclamation of unused managed memory. |
| GiB | Gibibyte — 2^30 bytes; a binary unit. |
| I/O | Input/Output — transfers between a processor/application and devices or external systems. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| PID | Process Identifier — identifies a process in a PID namespace. |
| PSS | Proportional Set Size — resident memory with shared pages proportionally attributed. |
| QoS | Quality of Service — resource/service classification; in Kubernetes, includes Pod resource classes. |
| RAM | Random-Access Memory — main memory used by running workloads. |
| RSS | Resident Set Size for memory accounting; Receive Side Scaling for NIC packet distribution. |
| SIGKILL | Kill signal — an uncatchable process-termination signal; its source is not necessarily an OOM killer. |
| TID | Thread Identifier — identifies a Linux thread/task. |
| VIRT | Virtual memory size — a tool label for a process's mapped/reserved address space. |
| VSZ | Virtual Size — the size of a process's virtual address space. |
| cgroup | Control Group — Linux resource accounting and control for groups of tasks. |
