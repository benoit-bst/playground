# SRE - interview questions

#interviewlso #sre #interview #training

A practical preparation guide for Senior / Staff SRE interviews. Start with the
user impact and constraints, explain your reasoning, and make trade-offs explicit.
Examples below are illustrative targets and scenarios—not measured production facts.

## How to use this guide

Read the short answer first, then use the optional detail to practice follow-ups.
Use this structure for open-ended problems:

1. **Clarify:** users, critical journeys, workload, failure scope and constraints.
2. **Measure:** define success, establish a baseline and separate facts from hypotheses.
3. **Prioritize:** mitigate user impact before pursuing a complete root-cause explanation.
4. **Compare:** give alternatives, costs, risks and failure modes.
5. **Validate:** state how you would test the proposal and observe recovery.
6. **Prevent:** assign ownership and close the loop with measurable follow-ups.

For coding preparation, use the [C++ data-structure course](README.md)
and its [structure selection guide](choosing_a_structure.md).
The course includes per-structure complexity, specifications, examples and exercises.

## Detailed courses

Use the [full curriculum](README.md) to move from short interview answers to
deep explanations, worked examples and troubleshooting exercises:

- [Linux internals](systems/linux.md) and [Linux performance drills](systems/linux_performance.md).
- [Kubernetes internals](systems/kubernetes.md) and [NUMA / CPU topology](systems/numa_cpu.md).
- [Networking](systems/networking.md), [BGP for racks/DCs/Kubernetes](systems/bgp_data_centers_kubernetes.md),
  and [advanced TCP, RDMA and InfiniBand](systems/advanced_networking.md).
- [Distributed systems](systems/distributed_systems.md) and [observability](systems/observability.md).
- [GPU infrastructure: drivers, CUDA and NCCL](systems/gpu_infrastructure.md).
- [System design](systems/system_design.md) and [large-scale LLM inference](systems/llm_inference_platform.md).

## 1. SLI, SLO, SLA and error budgets

### What is the difference?

**Short answer:** An SLI measures service behavior; an SLO sets its target over a
window. An SLA is a contractual commitment, while the error budget is the bad service
the SLO permits.

| Term | Meaning | Main audience |
| --- | --- | --- |
| SLI — Service Level Indicator | A measured property of the service, ideally reflecting user experience | Engineering and service owners |
| SLO — Service Level Objective | A target for an SLI over a defined window | Product and engineering |
| SLA — Service Level Agreement | A contractual commitment, often with remedies when breached | Customers, business and legal |
| Error budget | The amount of bad service allowed by the SLO | Teams deciding between reliability work and delivery |

**Example:** “At least 99.9% of eligible requests succeed over a rolling 30-day
window.” Define eligible requests, a successful outcome, measurement location,
exclusions, missing data and low-traffic behavior. An HTTP 200 returning incorrect
data is not necessarily a good request.

For a request-based SLO:

```text
SLI = good eligible requests / all eligible requests
allowed bad requests = (1 - SLO target) × eligible requests
burn rate = observed bad-request fraction / allowed bad-request fraction
```

A 99.9% target over 1,000,000 eligible requests permits 1,000 bad requests.
A sustained 1% bad-request rate burns this budget 10 times as fast as allowed.
Do not convert a request-based budget into minutes without stating additional
traffic assumptions. A time-based 99.9% target over 30 days permits 43.2 minutes
of bad service under that separate measurement model.

**Why not target 100%?**

**Short answer:** An absolute target permits no failure budget and is generally
unattainable or prohibitively expensive. Choose a target justified by user needs and
business trade-offs.

**How do you handle partial failures?**

**Short answer:** Measure success at the user-journey or request boundary, segment
meaningful impact and define eligibility explicitly. Do not let a healthy aggregate hide
a broken zone or customer cohort.

**What happens when the budget is exhausted?**

**Short answer:** Follow the agreed error-budget policy: prioritize reliability and
restrict risky changes while allowing justified repairs or exceptions. The response is a
negotiated operating policy, not an automatic universal feature freeze.

**How do you alert on fast and slow budget burn?**

**Short answer:** Use multi-window burn-rate conditions to catch severe ongoing failures
quickly and sustained smaller failures more slowly. Set thresholds from the SLO window,
traffic and response policy, and handle missing/low-volume data.

### Which SLIs would you choose for a Kubernetes platform?

**Short answer:** Measure user journeys: successful/timely API calls, scheduling,
supported rollouts, service connectivity and DNS. Define eligibility and measurement
boundaries; CPU usage alone is a diagnostic signal, not a user-facing SLI.

Choose a small number of user journeys, not every available infrastructure metric.

| Journey | Candidate SLI | Important boundary |
| --- | --- | --- |
| Call the Kubernetes API | Fraction of eligible calls succeeding within a latency threshold | Measure from relevant clients; classify expected rejections explicitly |
| Schedule a workload | Fraction of eligible pods scheduled within a threshold | Start from a defined pod event; distinguish invalid/unsatisfiable workloads from platform failures |
| Deploy an application | Fraction of eligible rollouts reaching readiness within a threshold | Distinguish application/image failures from platform failures; define supported configurations |
| Reach another service | Fraction of synthetic/real requests succeeding within a threshold | Cover relevant network paths and zones, not one healthy probe |
| Resolve service names | Fraction of DNS queries returning correct answers within a threshold | Define client vantage points and valid negative answers |
| Observe the service | Fraction of telemetry batches accepted; freshness of expected samples | Separate no traffic, missing instrumentation and ingestion failure |

CPU usage, etcd size, queue depth and CoreDNS internals are useful diagnostic or
capacity signals, but are not automatically user-facing SLIs. Track control-plane
and running-workload availability separately: an API outage does not necessarily
stop existing pods from serving traffic.

## 2. Introducing SLOs across a company

### How would you lead this change as a Staff SRE?

**Short answer:** Start with an owned, business-critical pilot and reliable
measurements, then agree on realistic targets and error-budget actions. Review outcomes
with product/engineering and expand using templates and coaching rather than imposing
identical targets everywhere.

> “I would first understand how the organization currently trades reliability
> against feature delivery. An SLO program is a decision-making mechanism, not
> primarily a dashboard project.”

1. Pick a business-critical pilot with an engaged product/engineering owner.
2. Identify one or two critical journeys and use available data to establish a baseline.
3. Validate measurement quality before negotiating realistic targets with stakeholders.
4. Agree on ownership, escalation, exceptions and an error-budget policy.
5. Replace noisy symptom-free pages such as “CPU > 80%” with actionable user-impact
   or budget-burn pages where appropriate; retain predictive resource signals when useful.
6. Run a monthly review of budget consumption, incidents and investment decisions.
7. Publish the outcome and expand gradually, providing templates and coaching.

**Clarification:** a PodDisruptionBudget is a Kubernetes mechanism limiting certain
voluntary pod disruptions; it is not an SLO error budget.

**Success measures:** fewer unactionable pages, faster decisions, fewer recurring
incidents, and evidence that budget consumption changes priorities. “We consumed
85% of the budget” is useful only when the team knows what action follows.

**Avoid:** imposing 99.99% everywhere, hiding missing data, or judging success by
the number of dashboards created.

## 3. One Kubernetes cluster or several?

**Short answer:** Use one cluster for simpler operations and resource pooling when
isolation requirements allow it. Split clusters for meaningful trust, failure or
lifecycle boundaries, and account for fleet complexity and correlated dependencies.

Start with failure domains, trust boundaries, operating capacity and cost—not
“multi-cluster is always safer.”

| One cluster | Multiple clusters |
| --- | --- |
| Better resource pooling and fewer control planes to operate | Smaller cluster-level blast radius and independent maintenance |
| Simpler discovery, networking and deployment | Stronger separation of trust/compliance boundaries |
| Shared control-plane, quota and upgrade risks | More fleet, identity, network and configuration complexity |
| Namespaces/RBAC/quotas/policies provide useful logical boundaries | Additional headroom and duplicated platform components cost money |

Within a cluster, discuss namespaces, least-privilege RBAC, ResourceQuota,
LimitRange, Pod Security controls, taints/tolerations and enforced NetworkPolicies.
A namespace is not by itself a strong security boundary. Taints guide scheduling;
they do not replace authorization or network isolation.

Use separate clusters when justified by untrusted tenants, regulatory constraints,
regional failure isolation, incompatible platform lifecycles or practical scale
limits. Multiple clusters in the same failure domain do not automatically provide
regional resilience.

**Follow-up:** How do you prevent a bad shared GitOps change from breaking every
cluster? Use progressive rollout, scoped credentials, canaries and independent recovery paths.

## 4. How would you size a Kubernetes cluster?

**Short answer:** Estimate peak multidimensional demand, subtract system overhead and
reserve capacity for the chosen failures and maintenance. Include placement/storage/IP
constraints and control-plane load, then validate with load and failure tests.

1. **Characterize demand:** steady/peak workload, growth, burstiness, latency needs,
   CPU, memory, disk/network I/O, GPUs and stateful constraints.
2. **Distinguish requests from usage:** scheduling uses requests; observed usage
   helps tune them. CPU is compressible; memory exhaustion can kill processes.
3. **Budget usable capacity:** account for system reservations, DaemonSets,
   allocatable resources, fragmentation, pod density and IP/storage limits.
4. **Plan failure headroom:** enough capacity to absorb the chosen node/zone
   failure and maintenance scenario while respecting topology constraints.
5. **Choose node pools:** instance shape, architecture, special hardware, taints,
   tolerations and affinity. Include autoscaler startup delay and maximum limits.
6. **Check control-plane scale:** API/watch volume, object count/churn, scheduler
   throughput, controller queues, etcd size and disk latency.
7. **Validate and operate:** load tests, failure tests, staged upgrades and cost reviews.

Illustrative planning model:

```text
usable capacity >= peak scheduled demand + failure/maintenance reserve
```

This is multidimensional: spare CPU cannot substitute for missing memory or an
unavailable zone-specific volume. “Add 20%” is not a capacity model unless its
failure and demand assumptions are explained.

Monitor API latency/errors (for example `apiserver_request_duration_seconds`),
etcd backend size and quota, WAL fsync/backend commit latency, request queues and
controller/scheduler delays. Compaction and defragmentation have different roles;
plan supported maintenance rather than improvising during an outage.

**Upgrade follow-up:** compatibility and deprecated APIs, backups with tested
restores, a canary cluster/node pool, workload disruption limits, staged rollout
and a documented recovery plan. Do not assume every control-plane upgrade can be
safely downgraded.

## 5. Which signals suggest trouble over the next seven days?

**Short answer:** Look for shrinking failover headroom, time-to-limit trends,
resource/telemetry saturation, expiring certificates and failed backups. Combine history
with upcoming changes and turn uncertain forecasts into owned actions rather than
promising an outage prediction.

> “I would not promise to predict an outage. I would look for trends showing that
> the platform is approaching a limit or accumulating operational risk.”

| Signal | Reason to investigate |
| --- | --- |
| Requested CPU/memory vs allocatable, by failure domain | Shrinking scheduling/failover headroom |
| Pending/unschedulable pods and autoscaler maximums | Capacity or placement constraints already affecting users |
| etcd backend size/quota, object churn and disk latency | Growing control-plane risk |
| API latency/errors, inflight requests, throttling and work queues | Saturation or a runaway client/controller |
| Persistent-volume growth, inodes and ephemeral storage | Approaching exhaustion rather than merely high utilization |
| IP address, connection-tracking and load-balancer capacity | Network scaling limits |
| Prometheus active series/cardinality and ingestion/retention headroom | Telemetry may degrade before the platform does |
| Certificate expiration, unsupported versions and backup failures | Time-bound or accumulating operational risks |
| Error-budget burn and recurring incidents | Reliability risk already visible in user outcomes |

Use several days/weeks of history, seasonality and known upcoming events.
Estimate time-to-limit where a trend is meaningful, give uncertainty, and turn
forecasts into owned actions. A short linear trend is not a guaranteed seven-day
prediction.

## 6. Intermittent or tail latency

### “The service is randomly slow. How do you investigate?”

**Short answer:** Scope the affected requests and compare their latency, errors and
throughput with a healthy baseline. Correlate changes, separate queueing from service
time with traces/profiles, and test one hypothesis while mitigating user impact.

> “I would first establish the affected user journey, time range and blast
> radius, then compare slow requests against a healthy baseline.”

1. **Confirm impact:** latency percentiles, error rate and throughput by endpoint,
   region, tenant, instance and response class. Avoid averaging percentiles across instances.
2. **Mitigate if necessary:** rollback a correlated change, shift traffic safely,
   reduce overload or disable an expensive feature; validate rather than guess.
3. **Correlate the timeline:** deployments, configuration, autoscaling, node events,
   maintenance, traffic shape and dependency changes.
4. **Locate time spent:** queueing vs CPU vs network vs downstream waiting. Compare
   slow/fast traces and profiles; use logs for request-specific context.
5. **Test a hypothesis:** one controlled experiment at a time, with an explicit
   expected observation and an easy way to stop.

Example: p50 = 50 ms, p95 = 70 ms and p99 = 2 s indicates a slow tail; it does not
identify the cause or mean that exactly 1% of users always wait two seconds.

Check:

- CPU saturation/throttling, run queues, memory pressure and GC pauses.
- Thread pools, connection pools, locks, work queues and admission control.
- Cache misses, cold starts, skew/hot keys and expensive payloads.
- DNS lookup delay, conntrack exhaustion, packet loss/retransmits and saturated load balancers.
- Database queries/locks, Redis, Kafka and other API dependencies.
- Connection establishment, TLS and connection reuse.

A service healthy at 100 requests/s but slow at 150 may be crossing a nonlinear
saturation point. Retries can amplify the queue: use bounded retries, deadlines,
backoff with jitter and load shedding where appropriate.

**How do you investigate with incomplete tracing?**

**Short answer:** Correlate request IDs, boundary metrics, logs, profiles and controlled
synthetic requests. State blind spots and add narrowly scoped instrumentation to
distinguish the leading hypotheses.

**What if only one zone is affected?**

**Short answer:** Compare zone-specific traffic, capacity, instances, dependencies and
network paths against healthy zones. Shift traffic only if receiving zones have verified
headroom and the move will not spread overload.

**How do you distinguish a slow dependency from client-side queueing?**

**Short answer:** Measure connection-pool/worker wait separately from request
send-to-response time. Compare client and server boundary timings; a long client
duration alone does not prove a slow dependency.

## 7. Regional failure and disaster recovery

> “Regional recovery is designed and exercised before the incident, not invented
> while the region is already down.”

- **RTO — Recovery Time Objective:** target time to restore the required service.
- **RPO — Recovery Point Objective:** acceptable data loss measured in time.

Choose architecture from these requirements and the business impact:

| Design | Benefit | Main trade-off |
| --- | --- | --- |
| Backup/restore | Lower steady-state cost | Restore time and potentially larger data loss |
| Warm/hot active-passive | Operationally simpler traffic ownership | Standby cost, capacity readiness, detection/promotion time |
| Active-active | Potentially faster traffic continuity and regional serving | Conflict resolution, consistency, capacity and split-brain complexity |

Active-passive is not inherently slow: a prepared hot standby may fail over
quickly. Active-active is not automatically safer if both regions depend on one
identity service, control plane, network backbone or replicated bad change.

Discuss replication lag, data consistency, quorum/fencing, failover health checks,
DNS/traffic-steering delay, surviving-region headroom and client reconnection.
Include provisioning, artifacts, secrets, identity and the path used by operators
to execute recovery. Replication is not a backup against corruption or deletion.

Exercise failover **and failback**, restore backups in tests, and measure achieved
RTO/RPO. Automating an unsafe promotion can turn a partial outage into data loss.

## 8. Incident response and reducing MTTR

Define the clock before quoting a metric. MTTR may mean recovery, repair or
resolution; organizations use it differently.

```text
mean time to recovery = sum(time from defined incident start to service recovery)
                        / number of incidents
```

Report distributions and severity/context as well as a mean; one long incident
can dominate it. Track time to detect, engage, mitigate and fully resolve separately.

| Phase | Improvement |
| --- | --- |
| Detection | User-impact/SLO alerts, reliable telemetry, actionable pages and one shared incident view |
| Diagnosis | Runbooks, recent-change timeline, correlated metrics/logs/traces and clear ownership |
| Decision | Incident commander, explicit hypotheses and authority to mitigate |
| Remediation | Tested rollback, feature flags, safe automation, traffic controls and spare capacity |
| Communication | Regular stakeholder updates, explicit impact and next update time |
| Learning | Blameless review, contributing factors and prioritized actions with owners |

Avoid deploying multiple speculative fixes simultaneously or waiting for a full
root cause before mitigating. Preserve a timeline and useful evidence without
letting investigation block urgent user-impact reduction.

**Describe an incident where your first hypothesis was wrong. What changed your mind?**

**Answer outline:** Use a real example: name the contradictory observation, how you
changed the hypothesis and mitigation, and the measured outcome. Finish with one lasting
improvement; do not invent an incident or metrics.

## 9. Kubernetes troubleshooting drills

| Symptom | First checks and likely branches |
| --- | --- |
| Pod Pending | Events; requests vs allocatable; affinity/taints; topology; volume binding; quota and pod/IP limits |
| CrashLoopBackOff | Current/previous container logs; exit code; command/config; dependency access; startup probes |
| OOMKilled | Container/node memory pressure; limits; working-set growth; heap/off-heap; workload changes |
| Service unreachable | Selector/endpoints; readiness; ports; DNS; NetworkPolicy; service dataplane; CNI and routing |
| Node NotReady | Node conditions/events; kubelet/runtime; disk/memory pressure; network and control-plane reachability |
| Rollout stuck | Replica status; readiness; image pulls; scheduling; quota; maxSurge/maxUnavailable; application health |
| API slow | Client/request mix; throttling; inflight queues; admission webhooks; etcd latency and object churn |

Begin read-only, scope every query, and compare healthy vs unhealthy instances.
Do not restart everything as a diagnostic method. Treat deletions, failovers,
configuration edits and invasive debugging as changes requiring appropriate approval.

**Probe follow-up:** readiness controls traffic eligibility, liveness can restart
a container, and startup probes protect slow startup from premature checks.
Misconfigured probes can create an outage rather than detect one.

## 10. Linux and networking fundamentals

Be ready to explain a request end to end:

```text
DNS -> routing -> TCP handshake -> TLS -> load balancer/proxy -> application
    -> dependency -> response
```

- **CPU:** distinguish utilization, saturation, load average, throttling and I/O wait.
- **Memory:** explain RSS, page cache, reclaim, limits and OOM behavior; unused memory
  alone is not the goal.
- **Disk:** distinguish capacity/inodes from IOPS, throughput, queueing and latency.
- **Connections:** file descriptors, ephemeral ports, conntrack, timeouts and keepalive.
- **TCP vs UDP:** delivery/ordering/congestion behavior; do not reduce it to “fast vs reliable.”
- **DNS:** caching, TTLs, negative caching, search domains and client resolver behavior.
- **TLS:** certificate validity/chain, hostname validation, termination points and renewal.

Useful tools to discuss—not blindly run in production—include ps/top, vmstat,
iostat, ss, dig, curl, traceroute and packet capture. State what observation each
would provide, its limitations, and its operational/privacy cost.

## 11. Distributed systems and safe change

Practice concise answers to:

- How do deadlines, retries, exponential backoff and jitter interact with overload?

  **Short answer:** A deadline bounds total work; retry budgets limit amplification, while
  backoff and jitter spread attempts. Retries must fit the remaining deadline and be safe
  for the operation.
- What makes an operation idempotent, and where does its deduplication state live?

  **Short answer:** Repeating the same logical operation must not repeat its effect.
  Persist a scoped request key/outcome at the effect's transactional boundary, with an
  explicit retention and failure policy.
- How do queues provide backpressure, and what happens when consumers stay slower?

  **Short answer:** A bounded queue exposes overload so producers can slow, reject or shed
  work. If arrivals remain faster than completions, latency and backlog grow until
  admission or capacity changes.
- How do replication, consensus and quorum differ? What guarantees are needed?

  **Short answer:** Replication copies state, consensus agrees on decisions, and a quorum
  is a participating subset used by a protocol. Required consistency, durability and
  failure assumptions determine which combination is sufficient.
- During a network partition, which operations may block or become unavailable to
  preserve the chosen consistency model? Avoid “CAP means always pick two.”

  **Short answer:** A linearizable quorum service rejects or blocks operations without a
  suitable quorum. Other designs may serve stale reads or accept conflicting writes only
  if their explicit consistency and reconciliation contracts allow it.
- How do you prevent a thundering herd, cache stampede or hot partition?

  **Short answer:** Use request coalescing, jittered expiration/retries, bounded
  concurrency and carefully designed partition keys. Shard or replicate hot work where
  correctness allows, and verify that protection does not merely move the bottleneck.
- How do canaries, progressive delivery and automated rollback limit blast radius?

  **Short answer:** Expose a small independent cohort first and advance only when
  user-impact and correctness gates pass. Keep rollback compatible and test that shared
  dependencies cannot bypass the intended isolation.
- How do you roll back code when a database migration is not backward-compatible?

  **Short answer:** You may not be able to roll back safely without data repair or a
  forward fix. Prefer expand/contract migrations and mixed-version compatibility, with
  tested backups and a recovery plan before destructive changes.

Good answers discuss failure behavior, observability and recovery—not just a
normal-operation architecture diagram. A rollback is safe only when state and
schema compatibility support it.

## 12. Automation, toil, security and cost

### What would you automate first?

**Short answer:** Prioritize frequent, risky, repetitive work with measurable
operational cost; fix the root cause of recurring toil when possible. Add idempotency,
scoped permissions, dry runs, auditability and a safe escape hatch.

Identify repetitive, manual, automatable work without enduring value. Measure
frequency, effort, risk and interruption cost. Fix the source of recurring toil
when possible rather than scripting a broken process forever.

Design automation with idempotency, dry-run support, scoped permissions, audit
logs, timeouts, failure handling, rate limits and a human escape hatch. Compare
engineering/maintenance cost with expected benefit.

### How do reliability and security interact?

**Short answer:** Least privilege, rotation and patching reduce outage risks, but
recovery must also survive identity or secret-service failures. Test approved
break-glass paths rather than weakening controls during incidents.

Discuss least privilege, short-lived credentials, secret rotation, patching,
network boundaries and audited break-glass access. Recovery must still work when
a primary identity or secret-management dependency fails; test the approved path.
Do not weaken security controls merely to make troubleshooting easier.

### How would you reduce cost without damaging reliability?

**Short answer:** Remove waste and right-size against measured demand and user
objectives, preserving failure headroom. Assess unit cost, recovery risk and
interruption tolerance before changing hardware, retention or capacity type.

Use workload demand and user objectives: right-size requests, remove waste,
choose appropriate hardware/storage and review retention/cardinality. Preserve
failure headroom and evaluate interruption tolerance before using preemptible
capacity. Track unit economics, not only the monthly infrastructure bill.

## 13. Staff-level communication and leadership

Prepare concrete stories for:

- Influencing a team without direct authority.
- Choosing between a feature deadline and reliability investment.
- Resolving disagreement about risk or an architecture decision.
- Owning a failed change and improving the surrounding system.
- Developing another engineer's incident-response or design skills.

Use **Situation → Task → Action → Result → Learning**. Make your own contribution
clear, credit others, and provide genuine measurements when available. Do not
invent numbers; explain what you would measure next if evidence is missing.

## 14. Coding and data-structure preparation

Use the [C++ course](README.md) as the reference rather than
memorizing isolated solutions. Prioritize:

1. Array/vector, strings and borrowed views: indexing, lifetime and bounds.
2. Hash maps/sets vs ordered maps/sets: expected lookup vs ordered guarantees.
3. Stack, queue, deque and heap: processing order and appropriate invariants.
4. Linked lists, trees, tries and graphs: traversal, ownership and cycle handling.
5. Cache design: hash map + list for LRU; know why saved deque iterators are unsafe.
6. Interval structures and Union-Find: recognize when the extra structure is justified.

SRE-flavored prompts: top-k noisy clients, a bounded work queue, a versioned
configuration store, cache eviction, dependency-cycle detection and streaming
latency aggregation. Clarify exact vs approximate answers and memory limits.

## Final preparation checklist

- [ ] Explain SLI/SLO/SLA and compute a request-based error budget.
- [ ] Propose Kubernetes SLIs tied to user journeys with clear eligibility rules.
- [ ] Defend one-cluster vs multi-cluster trade-offs and operational boundaries.
- [ ] Size capacity against demand, failures and control-plane limits.
- [ ] Investigate tail latency with a hypothesis-driven sequence.
- [ ] Design and test recovery against explicit RTO/RPO requirements.
- [ ] Describe a real incident, mitigation, communication and follow-up outcome.
- [ ] Discuss safe change, distributed-system failure modes and security boundaries.
- [ ] Justify data-structure choices and their actual complexity guarantees.
- [ ] Prepare questions about the team's on-call load, ownership, SLO policy,
      recurring toil, incident culture and current reliability investments.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| BGP | Border Gateway Protocol — exchanges reachability and routing policy between peers. |
| CAP | Consistency, Availability, Partition tolerance — a theorem about guarantees during network partitions. |
| CNI | Container Network Interface — a plugin interface for configuring container networking. |
| CPU | Central Processing Unit — the processor executing instructions. |
| CUDA | Compute Unified Device Architecture — NVIDIA's GPU programming platform. |
| CoreDNS | A DNS-server project commonly used for Kubernetes service discovery; a product name, not a separate acronym. |
| DNS | Domain Name System — resolves names and other records through a distributed namespace. |
| GC | Garbage Collection — automatic reclamation of unused managed memory. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| HTTP | Hypertext Transfer Protocol — an application-layer request/response protocol. |
| I/O | Input/Output — transfers between a processor/application and devices or external systems. |
| IOPS | Input/Output Operations Per Second — storage operation rate. |
| IP | Internet Protocol — addressing and routing packets across networks. |
| IPv4 | Internet Protocol version 4 — the IP version with 32-bit addresses. |
| LLM | Large Language Model — a model trained to process and generate language/token sequences. |
| LRU | Least Recently Used — evicts the entry unused for the longest time. |
| MTTR | Mean Time To Recovery/Repair/Resolution — define the exact incident clock before comparing this metric. |
| NCCL | NVIDIA Collective Communications Library — GPU collective-communication primitives. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| NVIDIA | A GPU vendor and brand name, not a standard acronym to expand. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| RBAC | Role-Based Access Control — permissions assigned through roles and bindings. |
| RDMA | Remote Direct Memory Access — registered-memory communication using an RDMA-capable device/transport. |
| RPO | Recovery Point Objective — acceptable data-loss interval. |
| RSS | Resident Set Size for memory accounting; Receive Side Scaling for NIC packet distribution. |
| RTO | Recovery Time Objective in disaster recovery; Retransmission Timeout in TCP. |
| SLA | Service Level Agreement — a contractual service commitment. |
| SLI | Service Level Indicator — a measured service-quality signal. |
| SLO | Service Level Objective — a target for an SLI over a defined window. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
| TLS | Transport Layer Security — authenticated and encrypted transport sessions. |
| TTL | Time To Live — a cache lifetime in DNS or a hop-limit field in IPv4, depending on context. |
| UDP | User Datagram Protocol — a datagram transport without TCP's built-in reliable ordered stream. |
| WAL | Write-Ahead Log — records changes durably before applying them to main storage. |
| p50 | 50th percentile — the median of the measured distribution. |
| p95 | 95th percentile — the value at or below which approximately 95% of observations fall. |
| p99 | 99th percentile — the value at or below which approximately 99% of observations fall. |
