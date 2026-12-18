# GPU infrastructure for SRE interviews

**Priority: High.** Topics: NVIDIA, CUDA, Kubernetes GPU scheduling and NCCL.

[Training index](../README.md) · [NUMA](numa_cpu.md) · [Advanced networking](advanced_networking.md)

## 1. Mental model: compute is only one part of the path

A GPU executes many threads in parallel, but application speed also depends on
data preparation, memory capacity/bandwidth, PCIe/NVLink paths, CPU scheduling,
storage, networking and synchronization between workers.

~~~text
storage -> CPU preprocessing / host RAM -> GPU memory -> kernels
                               GPU <-> GPU collectives
                               GPU <-> NIC <-> remote GPU
~~~

More GPUs do not help if the input pipeline starves them, communication dominates,
the batch does not scale, or the model cannot use the available parallelism.

## 2. NVIDIA and CUDA stack

| Layer | Role | Typical failure |
| --- | --- | --- |
| Hardware/firmware | GPU, interconnects, power/cooling and error reporting | ECC/Xid events, thermals, power limits, hardware faults |
| Kernel driver | Device access and memory/command management | Module mismatch, initialization/device errors |
| User-space CUDA driver/runtime | Interfaces used by CUDA applications | Unsupported driver/runtime compatibility |
| Container integration | Expose approved devices/libraries into containers | Missing nodes/libraries, runtime configuration |
| Framework/libraries | PyTorch/TensorFlow, cuDNN, NCCL and others | Build/ABI/version/configuration mismatch |
| Kubernetes device plugin/operator | Report/allocate resources and optionally manage components | Missing allocatable resources or unhealthy devices |

A CUDA toolkit installed in an image is not a replacement for a compatible host
driver. Use the vendor compatibility matrix, including supported compatibility
modes; do not reduce it to one simplistic version-equality rule.

CUDA launches are often asynchronous relative to the CPU. Measure kernel/device
time with appropriate synchronization/events, not just host enqueue duration.
Overlapping copies and compute may help, but depends on memory type, streams and
hardware support.

## 3. Memory and performance concepts

- GPU memory capacity and bandwidth are different limits.
- Occupancy, achieved throughput and reported “GPU utilization” are different
  measurements. High utilization does not prove efficient kernels.
- Host-to-device transfer can dominate small jobs.
- Pinned host memory can support efficient asynchronous transfers but consumes
  nonpageable resources and needs careful limits.
- A framework may reserve/cache GPU memory; reported allocation/reservation and
  true live tensor requirements are not identical.
- A CUDA out-of-memory error is not automatically a Linux cgroup OOM kill.

Check batch size, precision, kernel efficiency, data-loader stalls, synchronization
and communication overlap before requesting more hardware.

## 4. How Kubernetes schedules GPUs

The NVIDIA device plugin commonly advertises extended resources such as
nvidia.com/gpu. The scheduler accounts for advertised quantities; kubelet/device
allocation supplies devices through the supported runtime path.

~~~yaml
# Illustrative resource block, not a complete deployable pod.
resources:
  limits:
    nvidia.com/gpu: 1
~~~

Standard extended-resource allocation uses integer quantities and does not
generically overcommit them. When only a limit is specified for the extended
resource, Kubernetes can use it as the request; when both are given they must
match. CPU/memory and topology constraints still need explicit design.

The ordinary scheduler does not automatically understand:

- Application-level GPU memory demand or inter-GPU bandwidth needs.
- Which GPU/NIC combination minimizes communication latency.
- Gang scheduling for a distributed job that needs all workers together.
- Runtime fairness between unrelated processes sharing a physical GPU.

Use labels/affinity, taints/tolerations, supported topology-aware scheduling,
queues/batch schedulers and device-plugin features as justified. A pod consuming
a GPU can still be CPU-starved or poorly placed on NUMA memory.

## 5. MIG, time slicing and MPS are different

| Mechanism | What it provides | Important limit |
| --- | --- | --- |
| MIG, on supported GPUs | Hardware partition instances with defined resources/isolation properties | Supported profiles/reconfiguration vary by GPU/driver; not arbitrary fractions |
| Device-plugin time slicing | Advertise shared access according to plugin configuration | Does not create equivalent memory/fault/performance isolation |
| CUDA MPS | Coordinate eligible CUDA processes through a server/runtime mechanism | Sharing semantics and isolation differ from MIG; not a universal scheduler |

MIG resources may be exposed under profile-specific names. Confirm the configured
strategy and actual resource inventory. Never infer physical isolation merely
because the scheduler reports several logical share units.

## 6. NCCL and distributed training

NCCL implements GPU collective communication such as all-reduce, all-gather,
broadcast and reduce-scatter. Frameworks use these to coordinate distributed
training. NCCL chooses among algorithms/transports according to topology,
message size, versions and configuration; it is not simply “always a ring.”

Performance depends on the slowest relevant ranks, message sizes and the actual
path:

- Within a server: PCIe, NVLink/NVSwitch where present, peer-access support.
- Between servers: TCP sockets or supported RDMA transports.
- GPU/NIC locality: PCIe root complex, NUMA placement and available peer paths.
- Fabric: bandwidth, congestion, errors, routing and topology.

GPUDirect RDMA can let supported NIC/GPU stacks transfer data without the ordinary
host-staging path. It requires compatible hardware, drivers and configuration
(such as supported peer-memory or DMA-BUF paths). It is not guaranteed by the mere
presence of RDMA or a GPU.

A blocked collective may mean another rank crashed or never reached it—not only
that the network is broken. Find the first failing rank/event and correlate all
participants' timelines.

## 7. A structured troubleshooting workflow

1. Scope one GPU, worker, job, rack or all jobs; record the exact software stack.
2. Verify device health and advertised/allocated resources.
3. Compare a working node/job with the failing one.
4. Separate input, compute, transfer and collective time.
5. Inspect hardware links/errors and CPU/NUMA placement.
6. Reproduce with an approved bounded test before changing global communication settings.

Illustrative inspection commands where available and authorized:

~~~sh
nvidia-smi
nvidia-smi -L
nvidia-smi topo -m
kubectl describe node WORKER
kubectl describe pod POD -n NAMESPACE
kubectl logs POD -n NAMESPACE -c CONTAINER --tail=200
~~~

GPU telemetry/exporter field support varies by device/driver. Use DCGM or the
supported equivalent for longer-term health/performance metrics. High-frequency
polling/profiling can have cost; do not reset GPUs, change clocks or reconfigure
MIG as a diagnostic shortcut.

## 8. Interview scenarios

**GPUs are allocated but idle.** Check data-loader throughput, CPU/memory/I/O,
application synchronization, failed ranks and whether kernels are launched.

**One rank makes every training step slow.** Compare per-rank compute/input times,
NIC/GPU locality, links/errors and collectives. Global averages hide stragglers.

**The same job is slower after moving nodes.** Compare GPU model/profile, clocks,
thermal/power state, driver/framework versions, CPU allocation, NUMA topology,
PCIe/NVLink connections and network path.

**A job needs eight GPUs but starts only some workers.** Explain gang scheduling,
resource fragmentation, queue policy and cleanup—not just per-pod scheduling.

**GPU memory is full while host memory looks healthy.** Distinguish device memory,
framework caching/leaks and cgroup host-memory accounting.

## 9. Capacity and reliability

Include checkpointing, preemption/restart costs, queue wait, image/data startup,
drain behavior and scarce-device fragmentation. Test recovery of distributed jobs
when one worker disappears. Consider model/data confidentiality in shared devices.

Evaluate useful throughput or cost per completed training step/inference request,
not just hardware utilization. Reserving extra GPUs that wait on input can make
both cost and reliability worse.

## References

- [Kubernetes GPU scheduling](https://kubernetes.io/docs/tasks/manage-gpus/scheduling-gpus/)
- [NVIDIA Kubernetes device plugin](https://github.com/NVIDIA/k8s-device-plugin)
- [NVIDIA MIG documentation](https://docs.nvidia.com/datacenter/tesla/mig-user-guide/)
- [CUDA programming guide](https://docs.nvidia.com/cuda/cuda-c-programming-guide/)
- [NCCL documentation](https://docs.nvidia.com/deeplearning/nccl/user-guide/docs/)
- [GPUDirect RDMA](https://docs.nvidia.com/cuda/gpudirect-rdma/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| ABI | Application Binary Interface — compiled-code calling, layout and linking conventions. |
| CPU | Central Processing Unit — the processor executing instructions. |
| CUDA | Compute Unified Device Architecture — NVIDIA's GPU programming platform. |
| DCGM | Data Center GPU Manager — NVIDIA tooling for GPU health and telemetry. |
| DMA | Direct Memory Access — device memory transfers without CPU copying each byte. |
| DMA-BUF | DMA buffer sharing — a Linux mechanism for sharing buffers between devices/subsystems. |
| ECC | Error-Correcting Code — detects and corrects supported classes of memory/data errors. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| GPUDirect | NVIDIA technologies enabling direct GPU/device data paths; a product-family name, not a separate acronym. |
| I/O | Input/Output — transfers between a processor/application and devices or external systems. |
| MIG | Multi-Instance GPU — supported NVIDIA hardware partitioning into isolated GPU instances. |
| MPS | Multi-Process Service — NVIDIA software allowing processes to share GPU execution resources. |
| NCCL | NVIDIA Collective Communications Library — GPU collective-communication primitives. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| NVIDIA | A GPU vendor and brand name, not a standard acronym to expand. |
| NVLink | NVIDIA's high-bandwidth device interconnect; a product name rather than a standard acronym. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| PCIe | Peripheral Component Interconnect Express — a high-speed device interconnect. |
| RAM | Random-Access Memory — main memory used by running workloads. |
| RDMA | Remote Direct Memory Access — registered-memory communication using an RDMA-capable device/transport. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
| cgroup | Control Group — Linux resource accounting and control for groups of tasks. |
