# Advanced networking: TCP, RDMA and InfiniBand

[Training index](../README.md) · [Networking fundamentals](networking.md) · [GPU infrastructure](gpu_infrastructure.md) · [NUMA](numa_cpu.md)

## 1. Which problem does each technology solve?

| Technology | Main role | Important distinction |
| --- | --- | --- |
| TCP/IP | Reliable ordered byte transport across IP networks | Kernel/network-stack path and implementation choices vary |
| RDMA | Remote memory operations and messaging with low per-message CPU overhead | A programming/transport capability, not one physical fabric |
| InfiniBand | Switched fabric with its own link/network/transport mechanisms | Not just “Ethernet with a different cable” |
| RoCEv2 | RDMA transport carried over UDP/IP on Ethernet | UDP encapsulation does not remove RDMA transport semantics |
| iWARP | RDMA over a TCP-based stack | Has different deployment/congestion characteristics from RoCE |
| GPUDirect RDMA | Supported NIC access to GPU memory without the ordinary CPU-staging path | Requires compatible GPU/NIC/driver/platform support |

Choose from measured latency, throughput, message rate, CPU cost, topology,
congestion behavior, operational capability and application support. RDMA does
not automatically accelerate an application written only to use TCP sockets.

## 2. Advanced TCP performance

### Bandwidth-delay product

A sender needs enough useful data in flight to fill a path:

```text
BDP = bandwidth × round-trip time
100 Gbit/s × 100 microseconds = 10 Mbit ≈ 1.25 MB
```

This is an illustrative decimal calculation, not a recommended socket-buffer
setting. Receive/congestion windows, loss, NIC limits, endpoint CPU, application
pacing and memory copies may each become limiting. One fast NIC does not imply
that one connection or one application can achieve line rate.

### Diagnose the stage

- **Before connect:** resolver latency, pool queueing and local resource limits.
- **During handshake:** drops, SYN backlog, middleboxes and unreachable paths.
- **During transfer:** window limits, retransmissions, congestion, MTU and CPU.
- **While waiting for response:** server queueing, application work or dependencies.

Keep receive flow control separate from congestion control. A zero receive
window points toward receiver-side consumption/buffering behavior; a shrinking
congestion window has different causes.

### Less obvious pitfalls

- Small writes, Nagle and delayed acknowledgements can interact in some request
  patterns. Measure before toggling TCP_NODELAY everywhere.
- Connection churn adds handshake, TLS, TIME_WAIT and port/conntrack pressure.
- Packet loss can stall ordered delivery on a TCP connection; multiplexing many
  streams over that connection does not remove its transport head-of-line behavior.
- NIC offloads change what local packet captures show. Apparent oversized packets
  or checksum errors at a capture point can be offload artifacts.
- RSS/RPS/XPS, interrupt affinity and NUMA placement affect CPU distribution; a
  single hot receive queue may limit performance while the host looks mostly idle.

## 3. What RDMA actually does

RDMA-capable applications register memory and use device queues to exchange
messages or access authorized remote memory regions. Data-path operations can
avoid some conventional kernel mediation and copying after setup. Control/setup
and resource management still involve software and the OS.

| Concept | Meaning |
| --- | --- |
| Memory region (MR) | Registered/pinned or otherwise supported memory range with access permissions/keys |
| Queue pair (QP) | Send/receive work queues and transport state |
| Work request / work queue entry | An operation submitted to the device |
| Completion queue (CQ) | Notifications that selected operations completed |
| SEND/RECV | Two-sided messaging, with a matching receive-side buffer arrangement |
| RDMA READ/WRITE | One-sided access to an authorized remote region |
| Atomic operations | Supported remote atomic primitives with device/transport constraints |

A local completion is not a universal application-level transaction commit or
proof that the remote application processed/persisted the data. Exact visibility,
ordering and persistence requirements depend on the operation, transport and
application protocol.

### Why it can be fast

Lower per-message overhead, reduced CPU involvement in data movement, high message
rates and direct placement into registered memory can help HPC, storage and
GPU collectives.

### Why it is not free

Registration/pinning, queue/completion processing, polling CPU, device-resource
limits, memory lifetime and error recovery become application/stack concerns.
“Zero copy” is path-specific, not a promise of zero CPU work or zero copies in
all implementations.

## 4. InfiniBand architecture

InfiniBand uses host channel adapters (HCAs), switches and fabric management.
A subnet manager discovers/configures the subnet, assigns local identifiers and
programs routing-related state. Designs may include standby managers, but must
avoid conflicting active control of the same subnet.

- **LID:** local subnet identifier; **GID:** broader endpoint identifier.
- **P_Key:** partitioning mechanism, not a replacement for end-to-end security.
- **SL/VL:** service-level and virtual-lane concepts used for traffic handling.
- Link flow control and fabric congestion management are important operational
  features; they do not mean that applications can ignore overload/failure.
- IP over InfiniBand (IPoIB) provides an IP interface, but an IPoIB TCP path is not
  identical to an application's native RDMA verbs path.

Check actual link state, width/speed, topology, errors, routing and subnet-manager
health. InfiniBand and Ethernet ports may coexist on similar-looking hardware;
verify the configured mode instead of inferring it from a connector.

## 5. RoCEv2 on Ethernet

RoCEv2 carries RDMA over UDP/IP and can cross routed networks. Congestion handling
is therefore a fabric and endpoint design problem, not merely an application flag.

- ECN can signal congestion to endpoints; supported schemes such as DCQCN adjust
  sending behavior in relevant deployments.
- PFC can pause selected traffic priorities to reduce loss for those classes, but
  can also propagate congestion, cause head-of-line effects and create deadlock risk.
- Buffering, priority mapping, MTU, ECN/PFC thresholds and telemetry must be
  designed end to end; a mismatch on one link can hurt the entire path.
- Some modern designs operate with loss tolerance/recovery rather than treating
  blanket losslessness as mandatory. Requirements depend on the hardware/stack.

Do not enable PFC globally or copy a tuning recipe without the network team's
validated design. A “lossless” network can still be slow or unavailable.

## 6. GPU communication and NCCL

Distributed training may move data through several paths:

```text
GPU -> host staging -> TCP/network -> host staging -> remote GPU
GPU -> supported GPUDirect RDMA path -> fabric -> remote GPU
```

Within one server, NVLink/NVSwitch or PCIe peer paths may be used. Between servers,
NCCL can choose sockets or supported RDMA transports. The actual choice depends
on discovery, versions, topology, plugins and configuration.

Align GPU, NIC, CPU threads and memory where possible. A remote PCIe/NUMA path
can erase expected gains. One rank with a slow data loader or bad link can stall
collective progress for all ranks.

## 7. Kubernetes considerations

Device plugins can expose GPUs, RDMA devices or SR-IOV virtual functions as
extended resources. Network attachment integration may supply additional pod
interfaces; CNI, device-plugin and runtime roles are related but distinct.

Confirm:

1. Device visibility and permissions inside the pod.
2. Required drivers/libraries and compatible firmware.
3. Correct network attachment/IP/GID configuration for the chosen transport.
4. CPU/memory/device NUMA alignment and resource reservations.
5. Scheduler and topology-manager behavior for the deployed versions.
6. Isolation, access to pinned memory and cleanup after failed jobs.

Do not grant privileged mode/host networking by default just because a benchmark
needs special device access. Use the supported least-privilege integration.

## 8. Troubleshooting workflow

1. Establish whether the job is using TCP, native InfiniBand, RoCE or a fallback.
2. Identify one-node vs multi-node, one pair vs many ranks, and the first failure.
3. Compare working/failing device and software inventories.
4. Check link health, speed/width, MTU, errors, congestion and routing.
5. Check registrations, QP/CQ resources, memory limits and device permissions.
6. Correlate per-rank compute/input/communication times and NUMA topology.
7. Run a bounded approved benchmark only after the passive checks justify it.

Example inspection commands, where installed and authorized:

```sh
ip -s link show
ss -tin
rdma link show
rdma resource show
ibv_devinfo
ibstat
nvidia-smi topo -m
```

Not all commands apply to every fabric or installed tool version. Fabric-wide
queries, packet tracing and traffic-generating benchmarks can be intrusive;
coordinate them. Do not reset ports, reload drivers or alter congestion controls
as an exploratory first step.

## 9. Interview questions

**Is RDMA the same as InfiniBand?** No. RDMA is a capability/API/transport family;
InfiniBand is one fabric providing it. RoCE and iWARP provide other paths.

**Why can RDMA be slower than TCP for one workload?** Setup/registration cost,
small jobs, polling/synchronization, bad topology, congestion or an application
that cannot exploit the path can dominate.

**Does RoCE over UDP mean unreliable application data?** No. UDP encapsulation
and the RDMA transport's reliability/ordering semantics are different layers;
state the transport mode and supported recovery behavior.

**Why is one NCCL rank hanging?** Check whether a peer failed or never entered
the collective before blaming the network. Correlate ranks and the first event.

## References

- [Linux RDMA documentation](https://docs.kernel.org/infiniband/)
- [rdma-core](https://github.com/linux-rdma/rdma-core)
- [NCCL documentation](https://docs.nvidia.com/deeplearning/nccl/user-guide/docs/)
- [NVIDIA GPUDirect RDMA](https://docs.nvidia.com/cuda/gpudirect-rdma/)
- [TCP — RFC 9293](https://www.rfc-editor.org/rfc/rfc9293)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| CNI | Container Network Interface — a plugin interface for configuring container networking. |
| CPU | Central Processing Unit — the processor executing instructions. |
| CQ | Completion Queue — records completion events for RDMA work requests. |
| DCQCN | Data Center Quantized Congestion Notification — a congestion-control approach used with RoCE. |
| ECN | Explicit Congestion Notification — congestion signaling using packet markings. |
| GID | Global Identifier — an InfiniBand/RDMA addressing identifier. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| GPUDirect | NVIDIA technologies enabling direct GPU/device data paths; a product-family name, not a separate acronym. |
| HPC | High-Performance Computing — compute-intensive parallel/scientific workloads. |
| I/O | Input/Output — transfers between a processor/application and devices or external systems. |
| IP | Internet Protocol — addressing and routing packets across networks. |
| IPoIB | IP over InfiniBand — carries IP traffic on an InfiniBand fabric. |
| LID | Local Identifier — an InfiniBand subnet-local address. |
| MR | Memory Region — registered memory usable by an RDMA device. |
| MTU | Maximum Transmission Unit — the largest packet size supported on a link/path without the relevant fragmentation. |
| NCCL | NVIDIA Collective Communications Library — GPU collective-communication primitives. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| NVIDIA | A GPU vendor and brand name, not a standard acronym to expand. |
| NVLink | NVIDIA's high-bandwidth device interconnect; a product name rather than a standard acronym. |
| OS | Operating System — manages hardware resources and execution. |
| PCIe | Peripheral Component Interconnect Express — a high-speed device interconnect. |
| PFC | Priority Flow Control — link-level pause behavior for selected traffic priorities. |
| QP | Queue Pair — paired RDMA send/receive queues and associated transport state. |
| RDMA | Remote Direct Memory Access — registered-memory communication using an RDMA-capable device/transport. |
| RFC | Request for Comments — a numbered publication series including Internet standards. |
| RPS | Requests Per Second — request arrival or completion rate at a specified boundary. |
| RSS | Resident Set Size for memory accounting; Receive Side Scaling for NIC packet distribution. |
| RoCE | RDMA over Converged Ethernet — RDMA transport over an Ethernet network. |
| SL | Service Level — an InfiniBand traffic-classification field. |
| SR-IOV | Single Root I/O Virtualization — exposes virtual PCIe device functions to isolated consumers. |
| SYN | Synchronize — TCP flag used to establish sequence-number state during connection setup. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
| TCP_NODELAY | TCP socket option disabling Nagle's algorithm; an option name, not a separate acronym. |
| TIME_WAIT | TCP state retaining recently closed connection identity to handle delayed segments; not an acronym. |
| TLS | Transport Layer Security — authenticated and encrypted transport sessions. |
| UDP | User Datagram Protocol — a datagram transport without TCP's built-in reliable ordered stream. |
| VL | Virtual Lane — an InfiniBand logical link-level traffic channel. |
| XPS | Transmit Packet Steering — selects CPU-to-transmit-queue mappings on Linux. |
| iWARP | Internet Wide-Area RDMA Protocol — RDMA protocols built over TCP. |
