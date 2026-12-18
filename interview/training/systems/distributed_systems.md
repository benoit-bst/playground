# Distributed systems for SRE interviews

**Priority: High.** Topics: consensus, replication, consistency and failures.

[Training index](../README.md) · [System design](system_design.md) · [Networking](networking.md)

## 1. Start from the failure model

A distributed system coordinates processes across a network where messages can
be delayed, lost, duplicated or reordered. A timeout does not tell you whether
the remote operation failed, succeeded with a lost response, or is still running.

Clarify requirements before naming a database:

- Which data/invariants must remain correct?

  **Answer guide:** Name business rules such as no duplicate charge or no conflicting
  configuration version; choose consistency per operation, not by database slogan.
- Which failures must be tolerated: process, machine, rack, region or partition?

  **Answer guide:** State the required failure scope and duration, then place replicas and
  recovery dependencies across genuinely independent domains.
- Which operations may wait or fail during a partition?

  **Answer guide:** Protect mandatory invariants by blocking/rejecting operations lacking
  authority or quorum; allow stale/conflicting behavior only under an explicit contract.
- What are the acceptable latency, availability and recovery/data-loss targets?

  **Answer guide:** Obtain measurable business targets and trade-offs before selecting
  replication; no universal numeric target is correct without workload requirements.
- Are clocks trustworthy enough for the proposed use?

  **Answer guide:** Use monotonic clocks for local elapsed time and explicit
  synchronization/skew assumptions for distributed timing; prefer protocol epochs/fencing
  over naive wall-clock ownership.

## 2. Replication is not consensus

| Concept | Purpose | Important limitation |
| --- | --- | --- |
| Replication | Keep copies of state/data | Copies may lag or disagree |
| Leader election | Select an authority | Election alone does not stop stale leaders writing |
| Consensus | Agree on an ordered decision/log under a failure model | Needs assumptions/quorum; availability can be lost |
| Backup | Recover an independent historical copy | Restore time and recovery-point lag |
| Sharding | Divide data/work across partitions | Cross-shard operations and rebalancing become harder |

Synchronous replication can reduce some acknowledged-data-loss risks but adds
latency/availability coupling. Asynchronous replication improves decoupling but
can lose recently acknowledged writes on failover. “Three replicas” says little
until placement, acknowledgement rules and failover semantics are specified.

## 3. Consensus and quorum

Raft/Paxos-family protocols are useful mental models for replicated state
machines. A leader typically proposes ordered log entries and commits when the
required quorum agrees, subject to the protocol's safety rules.

- A majority of 3 voters is 2; 5 voters usually tolerate 2 unavailable voters.
- Voters sharing one failure domain may fail together.
- A minority partition normally cannot continue committing safely.
- More voters can increase fault tolerance but also coordination cost.
- Quorum overlap alone is not a complete consensus protocol; terms/epochs,
  log rules, membership changes and recovery matter.
- A three-node cluster stretched across regions may pay inter-region latency
  on the write path. Count the actual acknowledgements needed.

**Safety** means something bad does not happen, such as conflicting committed
history. **Liveness** means useful progress eventually occurs under the required
conditions. A system can preserve safety by becoming unavailable.

## 4. Consistency models

| Model | Intuition | Question to ask |
| --- | --- | --- |
| Linearizable operation | Appears atomic between invocation and response, respecting real-time order | Which API/keys/operations have this guarantee? |
| Sequential consistency | Some global order respects each client's program order | Does it also respect real-time order? Not necessarily |
| Causal consistency | Preserve causally related ordering | What about concurrent independent writes? |
| Eventual consistency | Replicas converge if updates stop and reconciliation succeeds | How are conflicts resolved and convergence verified? |
| Read-your-writes | A client observes its own completed writes | Across sessions/regions/failover too? |

Transaction isolation (for example snapshot isolation or serializability) answers
a related but different set of questions. Do not equate every “strongly consistent”
claim with all operations being linearizable or every transaction being serializable.

CAP concerns behavior **during a partition**: some combinations of availability
and linearizable behavior cannot be simultaneously guaranteed under its model.
It is not “pick any two properties forever.” Explain the affected operations and
failure interval rather than reciting the slogan.

## 5. Delivery, retries and idempotency

At-least-once delivery permits duplicates; at-most-once can lose work. “Exactly
once” is meaningful only within a stated boundary and failure model.

Example: a payment request times out after the server commits.

1. Retry with a stable idempotency key.
2. Atomically associate that key with the result within the protected state boundary.
3. Return the prior result on a duplicate.
4. Define retention, concurrent duplicate behavior and downstream side effects.

A message broker's delivery guarantee does not automatically make an external
email or bank transfer exactly once. Outbox/inbox patterns and reconciliation
can bridge boundaries, but require explicit designs.

Use total deadlines, bounded retries, exponential backoff and jitter. Retrying
every layer can multiply load during an outage.

## 6. Failure detection and split brain

Timeouts are suspicions, not proof of death. A slow leader can resume after a new
one is elected. Use fencing tokens/epochs so storage or downstream systems reject
stale authority, rather than relying solely on a lock-holder's intention.

Leases depend on timing and implementation assumptions. Wall-clock jumps and
unsynchronized clocks make naive timestamp-based ownership unsafe. Use monotonic
clocks for local durations and understand distributed lease guarantees.

Health checks should reflect the operation being protected. A live TCP port does
not prove a leader can commit writes or a replica can serve sufficiently fresh data.

## 7. Queues, overload and partial failure

- Bounded queues expose overload; unbounded queues often turn it into memory
  exhaustion and extreme latency.
- Backpressure must reach a component able to reduce production.
- Circuit breakers, admission control, load shedding and bulkheads can limit
  amplification, but introduce their own tuning and recovery behavior.
- Partition skew/hot keys can saturate one shard while averages look healthy.
- Rebalancing and recovery traffic consume capacity too.

Little's Law, L = λW, relates average in-system work, effective arrival throughput
and average time under an appropriate stable measurement model. It does not
magically size an unstable queue where arrivals exceed service capacity forever.

## 8. Scenario: regional write failover

Clarify RTO/RPO and write invariants. Compare:

- Single writable region with asynchronous replicas: simpler ownership, possible
  replication-lag loss and explicit promotion/fencing.
- Synchronous multi-region quorum: stronger acknowledgement semantics, but
  latency and quorum availability trade-offs.
- Multi-writer design: local writes can improve availability, but conflict
  resolution and invariants must survive concurrent updates.

Test loss of network connectivity, not only clean process shutdown. Exercise
failback, stale-client behavior, credential dependencies and backup restoration.

## 9. Questions to practice

1. Why can a timed-out write still be committed?

   **Short answer:** A timeout means the caller stopped waiting, not that the server
   aborted. Query operation status or retry with a durable idempotency key rather than
   assuming failure.

2. Can a minority of an etcd cluster accept safe writes?

   **Short answer:** Not in a healthy Raft quorum configuration: committing new writes
   requires a majority of voting members. Losing that majority trades write availability
   for consistency.

3. What is the difference between replication and an independently restorable backup?

   **Short answer:** Replication copies live state and may propagate corruption or
   deletion. A tested, retained backup provides an independently recoverable historical
   state.

4. How do you prevent a stale leader from corrupting state?

   **Short answer:** Use increasing fencing tokens that the storage system validates on
   every protected write. A lease alone is insufficient if an expired owner can still issue
   accepted writes.

5. What does eventual convergence require beyond waiting?

   **Short answer:** Updates must eventually reach replicas, and conflicts need a
   deterministic reconciliation rule. Permanent partitions, lost updates or incompatible
   conflict handling can prevent convergence.

6. Where is an idempotency guarantee stored, and what happens when that store fails?

   **Short answer:** Persist the operation key and outcome atomically with the effect, or
   use an equivalent transactional boundary. If that state is unavailable, fail safely or
   explicitly weaken the guarantee rather than silently duplicating effects.

7. How do you distinguish queueing from service time and avoid retry storms?

   **Short answer:** Measure enqueue/start/finish boundaries and compare arrival rate with
   completion capacity. Bound queues, enforce deadlines and retry budgets, add jitter, and
   shed excess load.


## References

- [Raft paper](https://raft.github.io/raft.pdf)
- [etcd guarantees](https://etcd.io/docs/v3.5/learning/api_guarantees/)
- [Distributed Systems for Fun and Profit](https://book.mixu.net/distsys/)
- [Google SRE book — handling overload](https://sre.google/sre-book/handling-overload/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| CAP | Consistency, Availability, Partition tolerance — a theorem about guarantees during network partitions. |
| RPO | Recovery Point Objective — acceptable data-loss interval. |
| RTO | Recovery Time Objective in disaster recovery; Retransmission Timeout in TCP. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
