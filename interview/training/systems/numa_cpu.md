# NUMA, CPU placement and Kubernetes workers

[Training index](../README.md) · [Linux](linux.md) · [Kubernetes](kubernetes.md) · [GPU infrastructure](gpu_infrastructure.md)

## 1. What is NUMA?

**NUMA means Non-Uniform Memory Access.** In a NUMA machine, memory access cost
depends on the relationship between the CPU running a thread and the memory
holding its data. A CPU can access remote memory, but doing so may add latency,
consume interconnect bandwidth and reduce achievable throughput.

A NUMA node is a locality domain, usually containing some CPUs and directly
attached memory. Some systems also expose memory-only nodes. NUMA is a hardware
and operating-system topology—not a Kubernetes namespace, node pool or CPU limit.

| Term | Meaning |
| --- | --- |
| Socket | A physical CPU package installed in the machine |
| Core | An execution core within a package |
| Logical CPU | A schedulable hardware thread; SMT may expose multiple per core |
| NUMA node | A domain of CPU/memory locality exposed to the OS |
| Cache hierarchy | Per-core and shared caches; sharing boundaries need not match NUMA exactly |
| PCIe locality | The CPU/NUMA domain near a NIC, GPU or storage controller's root complex |

**Do not assume one socket equals one NUMA node.** BIOS settings such as AMD NPS
or Intel sub-NUMA clustering can expose multiple domains per socket. Virtual
machines may expose vNUMA that does not faithfully describe physical placement.
Logical CPU numbers also need not be contiguous by socket or core.

## 2. A concrete example

Imagine a worker with two NUMA nodes:

```text
NUMA 0: logical CPUs assigned to domain 0 -- local RAM 0 -- nearby NIC/GPU
                       | inter-socket / fabric link |
NUMA 1: logical CPUs assigned to domain 1 -- local RAM 1 -- other NIC/GPU
```

A thread running on NUMA 0 whose working set lives in RAM 0 can use local memory.
If the thread migrates to NUMA 1, the same pages do not automatically move with it.
They may now be remote. A GPU under the first PCIe root complex may also pay an
extra hop when communicating with the other CPU's memory or a remote NIC.

The exact difference is platform- and workload-dependent. There is no universal
“NUMA is 2× slower” number. Test latency, bandwidth, tail behavior and application
throughput on the actual hardware and software configuration.

## 3. CPU placement and memory placement are separate decisions

### CPU placement

The scheduler chooses where runnable threads execute, subject to affinity and
cpuset restrictions. Pinning can reduce migration and improve cache locality,
but it can also reduce balancing opportunities and create a hot CPU next to an
idle one.

- Affinity restricts allowed CPUs; it does not reserve them exclusively by itself.
- SMT siblings share physical-core resources. Two logical CPUs may not mean two
  independent cores.
- Cache sharing, interrupt handling and background daemons can still interfere
  with an application that has a dedicated CPU set.

### Memory placement

Linux generally allocates anonymous pages when they are first faulted/touched,
subject to the process memory policy, allowed nodes and available memory. Merely
reserving a large virtual address range does not place all physical pages.

- Initialize data from the worker threads that will use it when appropriate.
- A single initialization thread can place a large shared array near one node,
  after which other-node threads repeatedly access remote pages.
- `membind` constrains allocation; `preferred` favors a node but permits fallback;
  `interleave` spreads allocation across selected nodes.
- Interleaving may help shared bandwidth-bound workloads but can hurt locality
  and latency. It is not a universal optimization.
- Automatic NUMA balancing can sample accesses and migrate pages/threads. Its
  benefits and overhead must be evaluated for the workload; do not disable it blindly.

CPU pinning alone is therefore **not proof that application memory is local**.
The allocator, initialization order, page reuse and memory pressure all matter.

## 4. What changes in Kubernetes?

A Kubernetes Node is normally the whole worker machine, not one NUMA node.
The scheduler typically considers aggregate node resources and scheduling rules;
it does not by default solve detailed CPU/memory/device NUMA placement.

| Layer | Responsibility | What it does not guarantee alone |
| --- | --- | --- |
| Scheduler | Choose a worker satisfying resource/placement constraints | A feasible layout inside one worker's NUMA domains |
| CPU Manager | Assign CPU sets, including eligible exclusive allocations | Local memory, NIC/GPU alignment or freedom from host interference |
| Topology Manager | Combine topology hints and enforce the configured admission policy | Reserve resources itself or make arbitrary applications NUMA-aware |
| Memory Manager | Manage NUMA-aware memory reservations/affinity for supported workloads/policies | Perfect placement of every page or application access pattern |
| Device Manager / device plugins | Allocate devices and optionally provide topology hints | Correct topology if the plugin does not report it |
| Runtime and kernel | Apply cgroups/cpusets and execute the workload | Optimal thread placement without appropriate policy/configuration |

A pod may fit the worker's total resources but not fit the required combination
on one NUMA node. Without a topology-aware scheduler extension, the scheduler can
bind it to a worker where kubelet later rejects it for topology affinity. Repeated
replacement can recur if placement constraints are unchanged.

## 5. CPU Manager: when do containers receive exclusive CPUs?

**Short answer:** With kubelet's static policy, eligible containers in Guaranteed pods
requesting a positive integer CPU count can receive exclusive logical CPUs, subject to
available/reserved capacity and policy options. This does not by itself guarantee whole
physical cores, local memory or complete isolation.

With the kubelet **static CPU Manager policy**, eligible containers can receive
exclusive logical CPUs. The usual interview case is:

- The pod has **Guaranteed QoS**: every container has CPU and memory requests and
  limits, and each request equals its corresponding limit.
- The relevant container requests a positive integer number of CPUs.
- The worker has the policy enabled, an appropriate reserved CPU budget, and
  sufficient eligible CPUs.

Fractional CPU requests normally remain in the shared pool. Kubernetes CPU units
refer to logical CPUs; on an SMT machine, `cpu: "4"` need not mean four physical
cores. Containers in a pod also do not automatically share one exclusive CPU set.

Policy options such as `full-pcpus-only` can require whole physical cores. Options
such as distributing CPUs across NUMA domains pursue different goals from keeping
one workload inside a single domain. Availability, maturity and valid option
combinations vary with the Kubernetes release—check the deployed version.

**Exclusive is not complete isolation.** Interrupts, kernel work, host services
and SMT siblings may still interfere. Review reserved CPUs, interrupt affinity,
housekeeping and supported strict-reservation behavior for the actual release.
CPU limits/CFS bandwidth controls also need inspection; exclusive allocation is
not a blanket guarantee that throttling or interference can never occur.

## 6. Topology Manager policies and scope

| Policy | Admission behavior |
| --- | --- |
| `none` | No topology alignment coordination |
| `best-effort` | Use an aligned hint when possible, but do not reject solely because alignment is unavailable |
| `restricted` | Admit only when providers can satisfy a preferred combined topology hint; that hint may span multiple NUMA nodes |
| `single-numa-node` | Require an acceptable placement within one NUMA node; reject if unavailable |

Scope is also important:

- **container scope:** coordinate resources for each container separately.
- **pod scope:** coordinate at pod scope; useful when multiple containers should
  have a compatible placement rather than independent per-container decisions.

A valid policy name is not proof of end-to-end alignment. Providers must supply
useful hints, resource requests must qualify, and the worker needs sufficient
per-domain capacity. Admission failure is a deliberate trade-off: locality may
improve performance while reducing scheduling flexibility and utilization.

## 7. Memory Manager, huge pages and devices

The Memory Manager **Static** policy provides NUMA-aware memory management for
supported workloads, particularly Guaranteed pods. It requires correct node-level
reservation configuration, including `reservedMemory` consistent with the
relevant kubelet reservations. Check release-specific requirements before enabling it.

- CPU Manager alone does not provide equivalent memory reservations.
- Huge pages are NUMA-distributed resources. Check where the pages were reserved,
  not only the node-wide total. They can reduce TLB pressure, but introduce their
  own allocation/fragmentation and operational constraints.
- Device plugins may report NUMA affinity for GPUs or NIC virtual functions.
  Topology coordination is only as good as those hints and the driver's behavior.
- High-performance network paths such as SR-IOV/RDMA require compatible CPU,
  memory, NIC and device placement; allocating any free GPU plus any free NIC may
  be a poor combination.

Example: a packet-processing pod requests dedicated CPUs, huge pages and an
SR-IOV virtual function. The objective is a compatible domain for all three—not
merely enough aggregate capacity somewhere on the worker.

## 8. Illustrative configuration—not a rollout recipe

A partial kubelet configuration expressing CPU and topology intent:

```yaml
# Node-admin example only. CPU IDs must be selected from THIS worker's topology.
# Assumption for this example: 0 and 16 are the intended reserved logical CPUs.
cpuManagerPolicy: static
reservedSystemCPUs: "0,16"
topologyManagerPolicy: single-numa-node
topologyManagerScope: pod
```

This intentionally does not show a complete Memory Manager configuration. The
block alone does not guarantee local memory. Changing worker policies can require
draining, kubelet restarts and documented state-file migration/cleanup procedures;
do not edit policy state files on a busy production worker ad hoc.

An eligible resource shape for a single-container Guaranteed pod:

```yaml
apiVersion: v1
kind: Pod
metadata:
  name: numa-example
spec:
  containers:
    - name: workload
      image: YOUR_APPROVED_LATENCY_TEST_IMAGE
      resources:
        requests:
          cpu: "4"
          memory: 8Gi
        limits:
          cpu: "4"
          memory: 8Gi
```

The image is a placeholder, not a deployable recommendation. A four-logical-CPU
request may occupy two SMT-enabled physical cores. Add sidecars carefully: their
resource declarations affect QoS and pod-level topology feasibility.

## 9. Read-only diagnostics

The following are **examples to run only on an authorized Linux worker/process**.
They are not commands that were executed as part of this guide.

### Discover the hardware and permitted placement

```sh
lscpu
lscpu -e=CPU,CORE,SOCKET,NODE,ONLINE
numactl --hardware
cat /sys/devices/system/node/node*/distance
cat /sys/devices/system/cpu/cpu0/topology/thread_siblings_list
```

Check whether BIOS/vNUMA topology matches the machine you think you have. A
reported NUMA distance is a relative topology hint, not a measured nanosecond latency.

### Inspect a process on the host

```sh
# Replace PID with the host PID, not blindly a PID from another namespace.
taskset -pc PID
grep -E 'Cpus_allowed_list|Mems_allowed_list' /proc/PID/status
numastat -p PID
cat /proc/PID/numa_maps
```

`Mems_allowed_list` is an allowed allocation set, not evidence that pages are
balanced/local. `numastat` and `numa_maps` describe allocation distribution; they
do not directly prove the fraction of all memory accesses that were remote.

For cgroup v2, inspect the process's actual cgroup path and its
`cpuset.cpus.effective`, `cpuset.mems.effective`, `cpu.stat`, `memory.events` and
`memory.numa_stat`. Paths differ by runtime/cgroup driver. Empty configured
cpuset files can inherit from parents; inspect effective values.

### Check the Kubernetes view

```sh
kubectl get pod POD -n NAMESPACE -o wide
kubectl describe pod POD -n NAMESPACE
kubectl get node WORKER -o yaml
kubectl get events -n NAMESPACE --sort-by=.metadata.creationTimestamp
```

Confirm QoS/resources, the selected node, admission errors and requested devices.
Use approved node-level access to inspect the effective kubelet configuration and
logs. Do not assume the Pod API exposes the exact host CPU IDs or per-page placement.

## 10. Measuring whether NUMA is the problem

1. Reproduce on a known worker and keep the workload/input/concurrency stable.
2. Record throughput, p50/p95/p99 latency, CPU time, memory bandwidth, throttling
   and relevant device/link utilization.
3. Compare a baseline with explicitly controlled CPU/memory placement in an
   isolated benchmark environment. Change one factor at a time.
4. Check whether slow runs correlate with remote-page placement, cross-socket
   traffic or an overloaded NUMA domain.
5. Re-run under realistic load, startup and failover conditions. A microbenchmark
   win is not automatically an application-level improvement.

Hardware performance counters can help, but NUMA/interconnect counters are
vendor/model-specific. Generic cache-miss counts alone do not measure remote-memory
traffic. Profiling/counter collection may require privileges and can perturb results.

## 11. Common performance mistakes

- Pinning threads after a single-threaded initialization placed all pages elsewhere.
- Assuming “one socket” means “one NUMA node.”
- Spreading threads across sockets for more CPUs while ignoring a shared hot working set.
- Packing all threads into one domain even though the workload needs aggregate memory bandwidth.
- Selecting a GPU and NIC without checking PCIe/NUMA distance and supported data paths.
- Treating CPU requests, CPU limits, affinity and exclusivity as interchangeable.
- Enabling strict single-node placement on fragmented workers and being surprised by admission failures.
- Tuning locality while the actual bottleneck is a lock, network dependency, CPU quota or storage.

## 12. Interview questions and answer checkpoints

**Why can a pod using only half the worker's CPUs still be slow?**
Check the specific CPUs, SMT siblings, per-domain pressure, memory placement,
quotas, devices and queueing. Worker-wide utilization can hide a local bottleneck.

**What happens if a pod needs more memory than one NUMA node can provide?**
A strict single-domain policy may reject the placement even if the whole worker
has enough free memory. Reconsider resource shape, worker size and locality policy;
do not promise strict locality and cross-domain capacity simultaneously.

**Would you enable single-NUMA-node everywhere?**
No. Reserve/tune suitable pools for latency-sensitive or device-local workloads;
benchmark benefits against fragmentation, utilization, capacity and operational cost.

**Does CPU affinity guarantee local memory?**
No. CPU eligibility, first touch, memory policy and actual access patterns are
separate. Verify the complete path rather than inferring it from a CPU mask.

## References

- [Linux NUMA memory policy](https://docs.kernel.org/admin-guide/mm/numa_memory_policy.html)
- [Linux cpusets](https://docs.kernel.org/admin-guide/cgroup-v2.html#cpuset)
- [Kubernetes CPU management policies](https://kubernetes.io/docs/tasks/administer-cluster/cpu-management-policies/)
- [Kubernetes Topology Manager](https://kubernetes.io/docs/tasks/administer-cluster/topology-manager/)
- [Kubernetes Memory Manager](https://kubernetes.io/docs/tasks/administer-cluster/memory-manager/)
- [Kubernetes pod QoS](https://kubernetes.io/docs/concepts/workloads/pods/pod-qos/)

These are upstream references, not claims about the configuration of any existing
cluster. Confirm behavior and feature maturity against the deployed Kubernetes,
kernel, runtime, device-plugin and hardware versions.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| AMD | Advanced Micro Devices — a processor and accelerator vendor. |
| API | Application Programming Interface — the contract exposed to callers. |
| BIOS | Basic Input/Output System — platform firmware; modern systems commonly use UEFI instead. |
| CFS | Completely Fair Scheduler — the older Linux fair-scheduling design. |
| CPU | Central Processing Unit — the processor executing instructions. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| I/O | Input/Output — transfers between a processor/application and devices or external systems. |
| NIC | Network Interface Card — the network adapter. |
| NPS | NUMA Nodes Per Socket — an AMD platform topology configuration. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| OS | Operating System — manages hardware resources and execution. |
| PCIe | Peripheral Component Interconnect Express — a high-speed device interconnect. |
| QoS | Quality of Service — resource/service classification; in Kubernetes, includes Pod resource classes. |
| RAM | Random-Access Memory — main memory used by running workloads. |
| RDMA | Remote Direct Memory Access — registered-memory communication using an RDMA-capable device/transport. |
| SMT | Simultaneous Multithreading — multiple logical CPUs sharing one physical core's resources. |
| SR-IOV | Single Root I/O Virtualization — exposes virtual PCIe device functions to isolated consumers. |
| TLB | Translation Lookaside Buffer — caches virtual-to-physical address translations. |
| UEFI | Unified Extensible Firmware Interface — modern platform firmware and boot interfaces. |
| cgroup | Control Group — Linux resource accounting and control for groups of tasks. |
| p50 | 50th percentile — the median of the measured distribution. |
| p95 | 95th percentile — the value at or below which approximately 95% of observations fall. |
| p99 | 99th percentile — the value at or below which approximately 99% of observations fall. |
| vNUMA | Virtual NUMA — NUMA topology exposed to a virtual machine. |
