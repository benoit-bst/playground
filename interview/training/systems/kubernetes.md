# Kubernetes internals and troubleshooting

**Priority: Very high.** Topics: kubelet, containerd/CRI, CNI, CSI and diagnosis.

[Training index](../README.md) · [Linux](linux.md) · [NUMA](numa_cpu.md) · [BGP](bgp_data_centers_kubernetes.md)

## 1. From desired state to running process

Kubernetes is a reconciliation system. API objects describe intent; controllers,
the scheduler and node agents continuously work toward it. A successful API write
does not mean that a workload is already healthy.

~~~text
client -> API server -> persisted state / watch events
                 controllers create/update workload objects
                 scheduler selects a worker for an unbound Pod
                 kubelet reconciles that Pod on its worker
                 CRI runtime creates sandbox/containers
                 networking/storage integrations prepare connectivity and volumes
~~~

This is a conceptual flow, not one synchronous transaction or an exact ordering
of every asynchronous step.

## 2. Component responsibilities

| Component | Responsibility | Useful failure questions |
| --- | --- | --- |
| API server | Authn/authz, admission, validation and API access | Errors? latency? webhooks? client throttling? |
| etcd | Consistent control-plane state storage | Disk latency? quorum? backend size/quota? |
| Controllers | Reconcile replicas, endpoints, nodes and other resources | Work queues? permissions? stalled reconciliation? |
| Scheduler | Choose a feasible worker and score candidates | Requests, affinity, taints, topology and storage constraints? |
| kubelet | Reconcile local pods, report status, invoke runtime and probes | Runtime reachable? node pressure? admission/probe failures? |
| CRI implementation | Sandbox/container lifecycle and runtime operations | Image, sandbox, task and shim errors? |
| CNI integration | Pod network setup, IP allocation and dataplane integration | IPAM, routing, policy, MTU and agent health? |
| CSI integration | Provision/attach/stage/publish volumes as supported | Topology, attachment, mount, permissions and backend health? |

Existing workloads may continue serving during a control-plane outage, while
new scheduling, replacement, scaling and configuration updates degrade.

## 3. kubelet and containerd

The kubelet talks to a CRI-compatible runtime. containerd commonly provides the
CRI implementation and delegates low-level container execution to a runtime
such as runc through shims. CRI-O and other arrangements also exist.

Know the distinctions:

- An image is stored content; a container definition is not necessarily a running task.
- A pod sandbox normally supplies shared pod-level network context.
- A runtime shim helps supervise tasks independently of the main daemon process;
  exact restart behavior depends on runtime/version/configuration.
- Kubelet health, runtime health and application health are separate.
- Restart policy is not a guarantee of application recovery.

Do not equate Kubernetes with Docker Engine. Modern kubelet uses CRI; the old
in-tree dockershim path is not the current default architecture.

## 4. Networking: CNI and Services

A CNI plugin is commonly invoked through the runtime/networking integration to
configure pod interfaces, addresses and connectivity. Additional node agents may
program routes, encapsulation, policy and eBPF state.

A Service is a stable abstraction over selected endpoints. The dataplane may use
kube-proxy in a supported mode or a plugin-provided replacement; not every cluster
uses iptables, IPVS or the same packet path.

Investigate the layers separately:

1. Pod address/interface and route.
2. EndpointSlice membership and readiness.
3. Service VIP/load-balancing rules.
4. NetworkPolicy and implementation-specific policy.
5. Node-to-node transport: routed, overlay or other.
6. DNS and external load-balancer/BGP integration.

CNI support for routing does not automatically mean it advertises LoadBalancer
service IPs. BGP control planes and data-plane forwarding are different concerns.

## 5. Storage: CSI and lifecycle boundaries

Typical persistent storage flow: PVC requests capacity -> provisioner selects or
creates a PV -> scheduler/volume binding considers topology -> attachment if
required -> node stage/publish/mount -> application access.

- Not every driver uses every CSI operation or requires attachment.
- Access modes express supported mounting semantics, not database-level consistency.
- A zone-bound volume can prevent scheduling in another zone despite spare CPU.
- Volume permission, filesystem, backend latency and application locking failures
  can look similar from the application's perspective.
- A snapshot/replica is not automatically an independently restorable backup.
- Understand reclaim policy and retention before deleting PVC/PV objects.

## 6. Requests, limits, QoS and placement

Scheduling mainly reasons about **requests**, not average observed usage.
CPU limits can throttle; memory limits can trigger cgroup OOM. Overcommit decisions
must match workload behavior and failure headroom.

Guaranteed QoS requires matching CPU/memory requests and limits for every
container. It improves some resource-management eligibility, but is not immunity
to eviction or failure. Eviction decisions also depend on priority and actual
usage relative to requests.

Taints/tolerations, affinity, topology spread, quotas, IP availability and storage
can all block placement. A PodDisruptionBudget constrains certain voluntary
evictions; it is not protection from hardware loss or a substitute for replicas.

For exclusive CPU sets, topology hints and memory locality, see [NUMA](numa_cpu.md).

## 7. A read-only troubleshooting workflow

**Start with the exact namespace, pod and time range.** Commands below inspect
state; do not jump to deletes, restarts or configuration changes.

~~~sh
kubectl get pod POD -n NAMESPACE -o wide
kubectl describe pod POD -n NAMESPACE
kubectl logs POD -n NAMESPACE -c CONTAINER --tail=200
kubectl logs POD -n NAMESPACE -c CONTAINER --previous --tail=200
kubectl get events -n NAMESPACE --sort-by=.metadata.creationTimestamp
kubectl get endpointslices -n NAMESPACE
kubectl describe node WORKER
~~~

Logs can contain sensitive data. Events have limited retention and do not replace
a historical incident timeline. An API request that succeeds now does not prove
it succeeded throughout the incident.

| Symptom | Evidence and branches |
| --- | --- |
| Pending | Scheduler events, requests, constraints, quota, volume topology and IP/pod capacity |
| ImagePullBackOff | Image/reference, registry reachability, credentials, rate limits and architecture |
| CrashLoopBackOff | Previous logs, exit reason, config, dependencies and startup/liveness behavior |
| Running but not Ready | Probe definition and result, readiness gates, actual serving path |
| OOMKilled | Container limit/current usage/history, memory.events and node/kernel evidence |
| Service has no traffic | Selector, EndpointSlices, readiness, service/dataplane, network policy and routes |
| Volume stuck | PVC/PV status, attachment state, CSI logs/events, topology and backend |
| Node NotReady | Conditions, kubelet/runtime, pressure, storage, networking and API connectivity |

## 8. Probes and graceful lifecycle

- **Startup probe:** delays liveness/readiness execution until startup succeeds.
- **Readiness probe:** controls readiness/traffic eligibility; does not itself restart a container.
- **Liveness probe:** can restart an unhealthy container; checking a failing shared
  dependency too aggressively can restart an entire healthy application tier.

Discuss termination grace period, endpoint propagation, in-flight work, preStop
behavior and idempotent retry handling. Traffic may not stop instantaneously at
every proxy when readiness changes.

## 9. Reliability and operational design

Use multiple replicas across relevant failure domains, sufficient spare capacity,
progressive rollout and tested rollback. Control-plane HA needs independent
failure domains and usable etcd quorum, not merely three processes on one host.

Plan upgrades for API/CRD/webhook compatibility, runtime/CNI/CSI support and backup
restore. A bad fleet-wide configuration can defeat otherwise independent clusters.

## 10. Interview scenarios

1. Why can kubelet reject topology admission after the scheduler binds a Guaranteed pod?

   **Short answer:** Aggregate node resources may fit while no allowed NUMA placement
   satisfies CPU, memory and device requirements. Check effective topology policy and
   per-domain availability; Guaranteed QoS alone does not ensure admission.

2. Why does one Service time out only from one worker, even though DNS works?

   **Short answer:** DNS proves name resolution, not packet delivery. Compare that worker's
   routes, service forwarding, endpoints, policy, conntrack and MTU with a healthy peer.

3. Why can a volume block replacement in another zone?

   **Short answer:** The volume's topology or access/attachment constraints may prevent
   mounting on that node. Check binding, node affinity and attach/mount events; recover
   using supported placement or data migration, not forced attachment.

4. Why can API latency spike while existing applications still serve traffic?

   **Short answer:** The control plane manages state, while already configured workloads
   can keep serving on their existing dataplane. Check API clients, admission, queues and
   etcd separately from application availability.

5. How do you diagnose a rollout that never completes?

   **Short answer:** Inspect Deployment/ReplicaSet/Pod status and events, then follow the
   first blocked stage: scheduling, pulling, startup or readiness. Check capacity and
   rollout limits before changing probes or restarting components.

## References

- [Kubernetes components](https://kubernetes.io/docs/concepts/overview/components/)
- [Container Runtime Interface](https://kubernetes.io/docs/concepts/architecture/cri/)
- [Network plugins](https://kubernetes.io/docs/concepts/extend-kubernetes/compute-storage-net/network-plugins/)
- [Persistent volumes](https://kubernetes.io/docs/concepts/storage/persistent-volumes/)
- [Debug running pods](https://kubernetes.io/docs/tasks/debug/debug-application/debug-running-pod/)
- [Node-pressure eviction](https://kubernetes.io/docs/concepts/scheduling-eviction/node-pressure-eviction/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| BGP | Border Gateway Protocol — exchanges reachability and routing policy between peers. |
| CNI | Container Network Interface — a plugin interface for configuring container networking. |
| CPU | Central Processing Unit — the processor executing instructions. |
| CRD | Custom Resource Definition — adds a resource type to the Kubernetes API. |
| CRI | Container Runtime Interface — kubelet's interface to a container runtime. |
| CRI-O | A container runtime implementing the Kubernetes Container Runtime Interface; the name is not a separate protocol acronym. |
| CSI | Container Storage Interface — a standard interface for container storage integration. |
| DNS | Domain Name System — resolves names and other records through a distributed namespace. |
| HA | High Availability — keeping service usable despite specified failures. |
| IP | Internet Protocol — addressing and routing packets across networks. |
| IPAM | IP Address Management — allocation and tracking of network addresses. |
| IPVS | IP Virtual Server — Linux layer-four load-balancing functionality. |
| MTU | Maximum Transmission Unit — the largest packet size supported on a link/path without the relevant fragmentation. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| PV | Persistent Volume — a Kubernetes storage resource. |
| PVC | Persistent Volume Claim — a Kubernetes request for persistent storage. |
| QoS | Quality of Service — resource/service classification; in Kubernetes, includes Pod resource classes. |
| VIP | Virtual IP — an address representing a service or movable endpoint rather than one fixed interface. |
| cgroup | Control Group — Linux resource accounting and control for groups of tasks. |
| eBPF | Extended Berkeley Packet Filter — verified programs used for Linux tracing, networking and other hooks. |
