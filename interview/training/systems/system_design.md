# System design for SRE interviews

**Priority: Very high.** Topics: scalable architecture and high availability.

[Training index](../README.md) · [Distributed systems](distributed_systems.md) · [Observability](observability.md)

## 1. Structure the conversation

Do not start by drawing products. Establish:

1. Users and critical journeys; functional requirements and explicit exclusions.
2. Workload: average/peak rate, payload size, read/write mix, skew and growth.
3. Objectives: latency distribution, availability, correctness, RTO/RPO and cost.
4. Failure model: process, host, rack/zone, region and dependency outages.
5. Constraints: compliance, trust, existing platform and operational ownership.

Then propose the simplest design that can meet those requirements, identify the
first bottleneck, and evolve it with evidence.

## 2. Estimate enough to reveal constraints

Illustrative example, not production measurements:

~~~text
10,000 requests/s × 2,000 response bytes = 20 MB/s payload egress
500 writes/s × 1,000 stored bytes × 86,400 s/day = 43.2 GB/day raw writes
~~~

These are decimal units and omit protocol overhead, indexes, replicas, compaction,
backups and growth. State whether peak or average traffic is used. Write-heavy
storage sizing needs retention and write amplification, not just raw data volume.

Estimate concurrency using a stated stable model. With 10,000 completed
requests/s and 100 ms average time in the measured boundary, Little's Law suggests
about 1,000 requests in that boundary on average. It does not predict the p99 or
size an unstable backlog.

## 3. A baseline architecture

~~~text
clients -> edge/LB -> stateless service -> durable state
                              | -> cache
                              | -> bounded work queue -> workers
~~~

For each box, answer who owns it, how it scales, how it fails, what is persisted,
how overload is handled, and how recovery is verified.

Stateless services are easier to replicate, but user/session state must live
somewhere explicit. A queue decouples timing; it does not eliminate work or
guarantee exactly-once side effects.

## 4. Scaling strategies and trade-offs

| Technique | Helps with | New risks |
| --- | --- | --- |
| Horizontal service replicas | Parallel request handling | Coordination, load skew, dependency saturation |
| Cache | Read latency/load | Staleness, invalidation, stampedes and hot keys |
| Read replicas | Read throughput | Lag and read-after-write semantics |
| Partitioning/sharding | Data/work distribution | Hot partitions, rebalancing, cross-shard operations |
| Async processing | Smooth bursts and defer work | Backlog growth, duplicate work and delayed results |
| Batching | Amortize per-operation overhead | Added waiting and larger failure/retry units |
| Admission control | Protect latency and critical work | Explicit rejection and fairness choices |

Scale the actual bottleneck. More frontend replicas can make a saturated database
or retry storm worse.

## 5. High availability is about independent failure domains

- Replicate across the failure domains you intend to tolerate.
- Keep enough surviving capacity to meet the agreed degraded-mode objective.
- Remove shared single points: identity, DNS, secrets, artifact storage, network
  paths, shared configuration and operator access.
- Separate serving-plane resilience from control-plane availability.
- Exercise failure and recovery, including dependencies and bad changes.

Multiplying component availabilities assumes a specific serial dependency model
and independence. Real systems have correlated failures, retries, redundancy and
partial degradation; do not present a simple multiplication as a precise forecast.

For quorum systems, place voters so the tolerated failure leaves a usable quorum.
A stretched cluster with all durable storage or networking in one failure domain
is not independently highly available.

## 6. Data correctness and recovery

Define write acknowledgement, consistency, idempotency and conflict behavior.
Use durable storage for state that cannot be reconstructed.

- RTO: target restoration time.
- RPO: acceptable data-loss interval.
- Replication is not a backup against replicated corruption/deletion.
- A backup is not trustworthy until restore is exercised.
- Failover needs fencing/stale-writer protection where relevant.
- Failback and reconciliation can be harder than failover.

Choose active-passive vs active-active based on these requirements. Active-active
adds conflict and dependency complexity; a prepared hot standby may be sufficient.

## 7. Overload and graceful degradation

Use bounded queues, deadlines and cancellation, retry budgets, jitter and load
shedding. Prioritize critical work and degrade optional features deliberately.

Capacity planning should include peak demand, maintenance/failure reserve,
autoscaling delays, warm-up, recovery traffic and fragmentation. Headroom is not
a fixed magic percentage for every resource.

Describe the user-visible fallback: stale cache, read-only mode, deferred work or
explicit errors. Some correctness constraints must not be “degraded away.”

## 8. Operability and safe delivery

Every design should include:

- User-centered SLIs/SLOs and an error-budget response policy.
- Metrics/logs/traces/profiles and a recent-change timeline.
- Actionable alerts, runbooks, ownership and an incident communication path.
- Progressive deployments and controlled feature flags.
- Compatible schema changes, tested rollback/recovery and bounded automation.
- Least privilege, secret rotation, auditability and abuse protection.
- Cost/unit-economics and capacity reviews.

If nobody can diagnose, upgrade or restore a design safely, it is incomplete.

## 9. Worked interview sketch: regional API

**Assumptions:** read-heavy API, global users, modest writes, an explicitly
negotiated SLO, and a business-approved RTO/RPO.

1. Stateless replicas in multiple zones behind health-aware load balancing.
2. A durable primary data system with the required consistency/replication.
3. A bounded cache with explicit freshness and stampede protection.
4. A separate bounded queue for noninteractive work with idempotent workers.
5. A second-region recovery design selected from RTO/RPO, with tested capacity,
   credentials, artifacts, backups and traffic steering.
6. SLO instrumentation and controlled rollout/failure experiments.

**Trade-off to defend:** whether to pay for synchronous cross-region writes or
accept a documented asynchronous recovery-point risk. There is no universal
correct answer without business and correctness requirements.

## 10. Interview prompts

- Design a highly available configuration service with historical reads.

  **Short answer:** Use stateless frontends over a quorum-backed, versioned store, with
  bounded caches and explicit stale-read rules. Size history retention, protect writes
  with authorization, and test quorum loss and restore.
- Design a job queue that survives worker crashes and prevents duplicate effects.

  **Short answer:** Persist jobs, lease work and redeliver after lease expiry; assume
  delivery can repeat. Make effects idempotent through durable deduplication or an atomic
  transaction, and bound retries with a dead-letter policy.
- Design a Kubernetes platform serving multiple trust domains.

  **Short answer:** Use separate clusters when tenant trust or compliance requires strong
  isolation; apply least privilege, policy and quotas within each boundary. Stage fleet
  changes so one bad deployment cannot disable every cluster.
- Design a multi-region API and show the behavior during a network partition.

  **Short answer:** Choose write ownership and replication from consistency, latency and
  RTO/RPO needs. During partition, explain which side may write, how stale owners are
  fenced and what happens to clients and unreplicated data.
- Design a GPU batch platform with fair sharing, gang scheduling and checkpoints.

  **Short answer:** Use a quota-aware fair queue, topology-aware gang admission and
  durable checkpoints so partially admitted jobs do not waste GPUs. Define
  preemption/restart rules, reserve recovery capacity and measure completed useful work.

For every answer, name one bottleneck, one correlated failure, one dangerous
operator action and one test that could falsify your reliability claim.

## References

- [Google SRE book](https://sre.google/sre-book/table-of-contents/)
- [Google SRE workbook](https://sre.google/workbook/table-of-contents/)
- [Google SRE — addressing cascading failures](https://sre.google/sre-book/addressing-cascading-failures/)
- [AWS Builders' Library — timeouts, retries and backoff](https://aws.amazon.com/builders-library/timeouts-retries-and-backoff-with-jitter/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| AWS | Amazon Web Services — a cloud infrastructure provider. |
| DNS | Domain Name System — resolves names and other records through a distributed namespace. |
| GB | Gigabyte — 10^9 bytes; a decimal unit. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| LB | Load Balancer — distributes incoming traffic across backends. |
| MB | Megabyte — 10^6 bytes; a decimal unit. |
| RPO | Recovery Point Objective — acceptable data-loss interval. |
| RTO | Recovery Time Objective in disaster recovery; Retransmission Timeout in TCP. |
| SLI | Service Level Indicator — a measured service-quality signal. |
| SLO | Service Level Objective — a target for an SLI over a defined window. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
| p99 | 99th percentile — the value at or below which approximately 99% of observations fall. |
