# Linux internals for SRE interviews

**Priority: Very high.** Topics: CPU scheduling, memory, OOM, cgroups, namespaces,
eBPF and performance.

[Training index](../README.md) · [Performance deep dive](linux_performance.md) · [NUMA](numa_cpu.md)

## 1. Mental model

An application issues system calls; the kernel schedules threads, maps virtual
memory to physical pages, manages files/devices and implements networking.
Containers use this same host kernel. Namespaces change what a process sees;
cgroups account for and constrain what it can consume. Neither is a virtual
machine by itself.

Start every investigation by separating **demand, utilization, saturation,
errors and useful progress**. A busy CPU is not necessarily doing useful work,
and a process can be slow while consuming almost no CPU because it is waiting.

## 2. CPU scheduling

Linux schedules runnable **threads**, not whole applications as indivisible
units. A task may be running, runnable but waiting, sleeping, or blocked in
uninterruptible sleep. Inspect threads individually.

- Normal fair scheduling aims to share CPU according to policy and weights.
  Older explanations focus on CFS; modern mainline fair scheduling uses EEVDF
  (introduced in Linux 6.6), with release/vendor-specific details.
- nice values influence fair-class weight; they do not reserve CPU time.
- Real-time FIFO/RR and SCHED_DEADLINE are separate policies with important
  starvation/admission risks. Do not prescribe real-time scheduling casually.
- CPU affinity/cpusets restrict eligible CPUs. CPU quotas limit runtime over a
  period. A process may be throttled while other host CPUs are idle.
- SMT logical CPUs share physical-core resources. NUMA and cache placement can
  make two superficially identical CPU allocations perform differently.

**Question:** Why can CPU utilization look low while requests are slow?
Possible causes include queueing on one hot thread, lock/I/O waits, an exhausted
connection pool, quota throttling, remote memory, or aggregation across idle CPUs.
Explain which evidence distinguishes them.

**Load average is not CPU percent.** Linux load includes runnable tasks and
tasks in uninterruptible sleep; high load can reflect storage waits.

## 3. Virtual memory, RSS and page cache

Each process has a virtual address space. Mappings may be private/shared,
anonymous/file-backed, committed on access or reserved without resident pages.

| Term | Meaning | Common trap |
| --- | --- | --- |
| VSZ / VIRT | Size of mapped/reserved virtual address space | Large VSZ does not mean equivalent physical RAM consumption |
| RSS | Resident pages mapped into the process | Shared pages can be counted in several processes |
| PSS | Shared resident pages apportioned among their mappers | Useful for attribution, not a universal billing metric |
| Page cache | Cached file data managed by the kernel | It can contribute to RSS when mapped; it is not disjoint from RSS |
| Available memory | Estimate of memory usable without swapping | More informative than the free-page count alone |

Page faults are not all errors. A minor fault can populate mappings without
storage I/O; a major fault requires reading data from storage. File cache can
often be reclaimed, but dirty pages, active working sets and reclaim overhead
matter. tmpfs/shmem, pinned pages and device memory have additional accounting
and reclaim constraints.

See the [dedicated performance page](linux_performance.md#2-rss-vsz-and-page-cache)
for concrete examples and commands.

## 4. Reclaim, pressure and OOM

Memory pressure first causes reclaim, possibly writeback/swap and increased
latency. OOM can occur at a host or cgroup boundary. It is not simply “the machine
has zero free bytes.”

- Global OOM considers eligible tasks and their memory/badness scores, influenced
  by oom_score_adj and the allocation context. It does not always kill the process
  with the largest RSS.
- A cgroup memory.max breach can trigger a local cgroup OOM even when the host
  has free RAM.
- memory.high throttles/reclaims under pressure; it is not the same hard limit
  as memory.max.
- Kernel OOM killing, systemd-oomd action, and Kubernetes node-pressure eviction
  are different mechanisms.
- Exit code 137 means SIGKILL conventionally; it is not proof of OOM by itself.

Use kernel/runtime events, cgroup memory.events and Kubernetes termination
details to identify the mechanism before increasing limits.

## 5. cgroups and namespaces

### cgroup v2 controls worth knowing

| Interface | What to inspect |
| --- | --- |
| cpu.max | CPU runtime quota and period |
| cpu.weight | Relative CPU share under contention |
| cpu.stat | Usage and throttling counters |
| memory.current / memory.stat | Charged memory and its categories |
| memory.high / memory.max | Pressure threshold vs hard boundary |
| memory.events | high/max/OOM-related events |
| pids.max / pids.current | Process/thread count boundary |
| io.stat and applicable I/O controls | Device I/O attribution and constraints |
| cpu.pressure / memory.pressure / io.pressure | Time lost to contention/stalls |

Hierarchy matters: an ancestor can constrain a child even when the child's own
file says max. Paths differ by systemd/cgroupfs and runtime. These are v2 names;
do not apply them blindly to cgroup v1.

### Namespace boundaries

- PID: process identifiers and visibility.
- Network: interfaces, routing tables, sockets and related network state.
- Mount: filesystem mount views.
- User: identity mapping and capability context.
- UTS/IPC/cgroup/time: other scoped views and resources.

A namespace does not impose a resource budget; a cgroup does not automatically
hide processes or provide a complete security boundary. Capabilities, seccomp,
LSMs and runtime isolation also matter.

## 6. eBPF: what it is and where it runs

eBPF lets supported programs execute at kernel attachment points with verifier
checks and controlled access through helpers/kfuncs. Maps exchange state and
events with user space.

| Hook/use | Example |
| --- | --- |
| Tracepoints, fentry/fexit, kprobes | Observe syscall, scheduler or kernel-function behavior |
| Uprobes | Observe selected user-space functions |
| XDP | Early receive-path packet handling |
| tc | Ingress/egress packet processing |
| cgroup hooks | Scoped networking/security policy |
| Profiling | Stack sampling and latency/event attribution |

The verifier is not proof that a program is operationally harmless. Programs can
add CPU cost, drop traffic, miss events or expose sensitive data. Kernel version,
BTF/CO-RE support, attachment availability, privileges, lockdown and distribution
policy affect what can run. CO-RE improves portability; it does not eliminate
every kernel/feature compatibility issue.

**Interview distinction:** eBPF is a mechanism. A CNI dataplane, a tracing tool
and a security agent may all use it for very different purposes.

## 7. A practical diagnostic sequence

1. Define useful progress: requests completed, bytes processed, jobs or iterations.
2. Scope: one process/thread, cgroup, worker or whole fleet?
3. Check changes: workload, release, limits, node placement and dependencies.
4. Inspect CPU, memory, I/O and network pressure with the cheapest relevant tools.
5. Form a hypothesis, then collect a bounded profile/trace if justified.
6. Mitigate safely, compare with baseline and document the evidence.

Illustrative read-only Linux commands:

~~~sh
ps -eo pid,ppid,stat,pcpu,pmem,rss,vsz,comm
ps -L -p PID -o pid,tid,stat,pcpu,wchan:32,comm
vmstat 1 5
cat /proc/pressure/cpu
cat /proc/pressure/memory
cat /proc/pressure/io
cat /proc/PID/status
cat /proc/PID/smaps_rollup
~~~

Replace PID and obtain authorized access. Availability/permissions vary. See the
performance deep dive for profiler caveats; attaching a tracer is not an
operationally free observation.

## 8. Questions to practice

1. A container is CPU-throttled but its worker is only 30% busy. Why?

   **Short answer:** A container or ancestor cgroup can exhaust its CPU quota while the
   node still has idle CPUs. Inspect effective quota, throttling counters and CPU
   eligibility rather than node-wide averages.

2. VSZ grows by 20 GiB while RSS barely changes. Is that a leak?

   **Short answer:** Not necessarily: reserved address ranges or untouched/file mappings
   increase virtual size without equivalent resident memory. Check mappings,
   resident/private growth and workload behavior before declaring a leak.

3. RSS stays high after freeing objects. What could explain it?

   **Short answer:** The allocator may retain arenas, fragmentation may prevent release, or
   other anonymous/file-backed mappings may remain resident. Compare allocator/heap data
   with mappings and PSS, not just application object counts.

4. What evidence separates a cgroup OOM from node-pressure eviction?

   **Short answer:** Correlate cgroup memory.events and kernel/runtime OOM records with Pod
   termination details. Kubelet eviction events and node conditions identify a different
   pressure-management mechanism; exit code 137 alone proves neither.

5. How would a mutex spin loop differ from a sleeping lock in a CPU profile?

   **Short answer:** Spinning consumes CPU and appears in on-CPU stacks; a blocked thread
   largely disappears from those samples. Use off-CPU stacks and lock wait/hold
   measurements to find sleeping contention.

6. What do namespaces isolate, and what do cgroups limit?

   **Short answer:** Namespaces separate views such as process IDs, mounts and networks.
   Cgroups account for and control resources such as CPU, memory and I/O; neither alone is
   a complete security boundary.

7. When would you use eBPF rather than logs or a sampling profiler?

   **Short answer:** Use bounded eBPF tracing when a specific kernel/application event,
   timing boundary or cross-layer correlation is missing. Prefer existing logs or sampling
   for simpler questions, and account for privileges, data exposure and overhead.

8. How do you prove a change improved useful throughput, not just utilization?

   **Short answer:** Compare completed correct work and tail latency under the same
   workload, resource budget and SLO. Lower CPU is not an improvement if queues, errors or
   completion time increase.


## References

- [Linux scheduler documentation](https://docs.kernel.org/scheduler/)
- [cgroup v2](https://docs.kernel.org/admin-guide/cgroup-v2.html)
- [Pressure Stall Information](https://docs.kernel.org/accounting/psi.html)
- [Linux memory concepts](https://docs.kernel.org/admin-guide/mm/concepts.html)
- [eBPF documentation](https://docs.kernel.org/bpf/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| BGP | Border Gateway Protocol — exchanges reachability and routing policy between peers. |
| BPF | Berkeley Packet Filter — the original packet-filtering framework and the name retained by modern Linux BPF tooling. |
| BTF | BPF Type Format — type metadata used by Linux tooling and portable BPF programs. |
| CFS | Completely Fair Scheduler — the older Linux fair-scheduling design. |
| CNI | Container Network Interface — a plugin interface for configuring container networking. |
| CO-RE | Compile Once, Run Everywhere — BPF portability using target-kernel type information. |
| CPU | Central Processing Unit — the processor executing instructions. |
| EEVDF | Earliest Eligible Virtual Deadline First — modern Linux fair-scheduling selection logic. |
| FIFO | First In, First Out — process the oldest queued entry first. |
| GiB | Gibibyte — 2^30 bytes; a binary unit. |
| I/O | Input/Output — transfers between a processor/application and devices or external systems. |
| IPC | Inter-Process Communication — communication mechanisms between processes. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| PID | Process Identifier — identifies a process in a PID namespace. |
| PSS | Proportional Set Size — resident memory with shared pages proportionally attributed. |
| RAM | Random-Access Memory — main memory used by running workloads. |
| RR | Round Robin in Linux CPU scheduling; Route Reflector in BGP — the meaning depends on context. |
| RSS | Resident Set Size for memory accounting; Receive Side Scaling for NIC packet distribution. |
| SIGKILL | Kill signal — an uncatchable process-termination signal; its source is not necessarily an OOM killer. |
| SLI | Service Level Indicator — a measured service-quality signal. |
| SLO | Service Level Objective — a target for an SLI over a defined window. |
| SMT | Simultaneous Multithreading — multiple logical CPUs sharing one physical core's resources. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| UTS | UNIX Time-Sharing System — Linux namespace type isolating hostname/domain-name identifiers. |
| VIRT | Virtual memory size — a tool label for a process's mapped/reserved address space. |
| VSZ | Virtual Size — the size of a process's virtual address space. |
| XDP | eXpress Data Path — an early Linux network packet-processing hook. |
| cgroup | Control Group — Linux resource accounting and control for groups of tasks. |
| eBPF | Extended Berkeley Packet Filter — verified programs used for Linux tracing, networking and other hooks. |
