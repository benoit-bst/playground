# System design: a large-scale LLM inference platform

[Training index](../README.md) · [System design](system_design.md) · [GPU infrastructure](gpu_infrastructure.md) · [Advanced networking](advanced_networking.md)

## 1. Clarify the product and constraints first

“Serve an LLM at scale” is incomplete. Ask:

- Interactive chat, completion, embeddings, ranking or offline generation?

  **Answer guide:** Select the actual product class: interactive traffic prioritizes
  response latency, while offline jobs can trade waiting for throughput.
- One model or many versions/adapters? Dense or mixture-of-experts?

  **Answer guide:** Inventory the supported models and versions explicitly; they change
  memory residency, routing, parallelism and rollout capacity.
- Prompt/output-length distributions, concurrent requests and peak arrival rate?

  **Answer guide:** Measure distributions and bursts rather than sizing from mean request
  counts; token lengths determine compute and KV-cache demand.
- Context limits, modalities, tool calls and structured-output constraints?

  **Answer guide:** Define supported limits and execution paths in the API contract;
  account for their memory, validation and external-dependency costs.
- Required streaming, cancellation, tenant fairness and data residency?

  **Answer guide:** Specify client-visible behavior and isolation rules, then enforce them
  in admission, scheduling, routing and state cleanup.
- Accuracy/quality constraints and acceptable quantization/speculative-decoding choices?

  **Answer guide:** Benchmark candidate optimizations against required model quality and
  supported decoding semantics; speed alone is not acceptance.
- Availability, TTFT, per-token latency, total latency and cost objectives?

  **Answer guide:** Negotiate separate workload-specific targets and measure SLO-compliant
  goodput and unit cost; do not invent universal thresholds.

State which workload the design optimizes. A batch throughput service and an
interactive assistant may need different queues, policies and hardware pools.

## 2. Define SLIs that reflect the user experience

| SLI | Meaning | Important caveat |
| --- | --- | --- |
| Availability | Eligible requests producing a valid response | Define overload rejection, invalid prompts and partial streams |
| TTFT | Time to first useful output token | Includes admission/queueing/prefill in the chosen boundary |
| Inter-token latency | Delay between emitted tokens | Streaming/proxy buffering can distort client observations |
| End-to-end latency | Request arrival to final output | Depends strongly on output length |
| Goodput | Work completed while satisfying agreed quality/latency constraints | Higher raw token throughput can still worsen useful service |
| Cost | Cost per eligible request/input token/output token | Separate workload mix, utilization and failure/retry waste |

Measure distributions by bounded model/tier/length buckets. Do not mix every
prompt/output size into one unexplained latency percentile or put user IDs in
metric labels.

## 3. Understand prefill and decode

**Prefill** processes prompt tokens and initializes attention key/value state.
It is often relatively compute-heavy and highly parallelizable, though behavior
depends on model, attention implementation, prompt size and hardware.

**Decode** repeatedly generates the next token using existing context. Small
batches are often limited by memory movement and sequential token dependencies.
Larger batches can improve hardware efficiency, but introduce queueing and memory
pressure. Do not claim that every decode workload is always memory-bound.

The **KV cache** retains attention key/value tensors for active sequences. It
trades recomputation for device memory and grows with active context. Long prompts
and long generations can exhaust capacity even when model weights fit comfortably.

Paged/block-based KV allocation reduces some fragmentation and enables more
flexible scheduling; it does not make cache memory free or eliminate every form
of fragmentation and management overhead.

## 4. A baseline architecture

```text
clients
  -> API gateway: authentication, quotas, validation, streaming
  -> admission + bounded per-tier/tenant queues
  -> model-aware router / request scheduler
  -> serving replicas / GPU groups
       tokenizer + inference engine + KV allocation
  -> incremental streamed responses

control plane: model registry, artifact distribution, rollout, capacity management
telemetry: queue, token latency, engine/GPU/fabric health, quality and cost
```

Keep the serving path independent of optional control-plane dependencies where
possible. A registry outage should not necessarily stop already loaded models
from serving. Tool execution/retrieval are separate dependency and trust boundaries.

## 5. Routing and admission control

Route using model/version, hardware compatibility, capacity and policy. Queue
length alone is weak: one queued 100,000-token prompt differs from a short request.
Consider estimated prompt work, active sequences, KV capacity and decode load.

- Bound input length, requested output length and concurrent work.
- Use quotas/rate limits in suitable units: requests, tokens, concurrency and/or
  reserved capacity—not requests/s alone.
- Separate interactive and batch priorities or provide explicit fairness.
- Support deadlines and prompt cancellation that actually releases engine work/KV state.
- Use backpressure and bounded queues; reject early when deadlines are infeasible.
- Avoid head-of-line blocking behind unusually large prompts.

Prefix-cache affinity can improve reuse but concentrate load. Balance locality
against capacity/fairness rather than pinning every conversation to an overloaded
replica forever.

## 6. Batching and inference-engine policy

**Continuous/in-flight batching** admits and removes sequences as they progress,
instead of waiting for a fixed batch's longest sequence to complete.

Choose limits for active sequences, batched tokens, prompt chunks and memory.
Chunked prefill can interleave long prompts with decode work, reducing some
interference at the cost of scheduling complexity and workload-dependent effects.

Tune to measured TTFT and inter-token latency, not merely maximum tokens/s.
Long output sequences, prompt bursts and mixed context sizes can change the best
configuration. Speculative decoding may improve latency when draft acceptance
and hardware/workload economics are favorable; it adds model/state complexity
and is not a guaranteed speedup.

## 7. Worked GPU-memory example

The following is an **illustrative dense-model estimate**, not a hardware sizing
promise. Assume:

```text
8 billion parameters, 2 bytes/parameter             -> about 16 GB raw weights
32 transformer layers
8 key/value heads per layer (grouped-query attention)
head dimension 128
2 bytes per KV element
```

Approximate KV bytes per token, across the model before sharding/replication effects:

```text
2 (K and V) × 32 layers × 8 KV heads × 128 × 2 bytes
= 131,072 bytes/token = 128 KiB/token

8,192 active context tokens -> 1 GiB KV cache per sequence
32 such sequences          -> 32 GiB KV cache
```

Raw weights plus this KV estimate already use about 16 decimal GB + 32 GiB.
Runtime workspaces, activations, allocator reserve, attention implementation,
CUDA graphs, communication buffers and safety margin require more memory.

Important qualifications:

- KV heads, not necessarily query heads, determine this estimate.
- Tensor/pipeline parallelism changes placement, replication and available memory.
- Quantization can affect weights and KV differently, with quality/kernel trade-offs.
- Mixture-of-experts changes parameter/compute relationships; “active parameters”
  alone do not describe all resident weights and communication.
- Actual memory and feasible concurrency must be measured on the chosen engine.

## 8. Capacity and throughput example

Suppose 100 accepted requests/s each generate 200 output tokens on average:

```text
output demand = 20,000 output tokens/s
```

If a measured serving replica sustains 2,500 output tokens/s **under the required
TTFT/inter-token SLO and representative input mix**, eight replicas cover only
the arithmetic average. This does not yet include prefill load, burstiness,
failover, maintenance, fragmentation or startup time.

Benchmark the joint input/output distribution and concurrency. Capacity needs
both compute and memory feasibility. One aggregate “tokens/s/GPU” number cannot
reliably size every context length, model and latency tier.

## 9. Parallelism and network topology

| Strategy | Purpose | Trade-off |
| --- | --- | --- |
| Replicate independent model instances | Scale request throughput/failure isolation | Each replica needs model/state capacity |
| Tensor parallelism | Split layer computation across GPUs | Frequent communication; fast local interconnect often important |
| Pipeline parallelism | Split layers/stages | Bubbles, scheduling and cross-stage traffic |
| Expert parallelism | Distribute MoE experts | All-to-all/skew and network pressure |

Prefer topology-aware groups: connected GPUs within an appropriate NVLink/PCIe
or fabric domain, with compatible CPU/NUMA/NIC placement. Cross-node groups can
expand capacity but also increase latency, coordination and the failure blast
radius of one replica.

NCCL may participate in collectives, but the serving engine determines the actual
communication pattern. Validate with the selected model/engine; do not assume a
training benchmark predicts inference behavior.

## 10. Caching, model distribution and cold starts

- Prefix caching reuses compatible prompt state; key it by model/version and all
  relevant execution/configuration details.
- Response caching needs stricter semantic/privacy rules, including tenant and
  authorization context. Similar text does not guarantee interchangeable responses.
- Shared caches can create cross-tenant information/timing risks; define isolation.
- Distribute large model artifacts efficiently and verify integrity/provenance.
- Stage loading, warm-up and graph compilation before marking a replica ready.
- Keep sufficient warm capacity; a pod created now may not be ready to serve for
  a significant time.

Readiness should reflect the loaded expected model and ability to admit work,
not merely an HTTP listener. Avoid synchronized reloads across the fleet.

## 11. Autoscaling and Kubernetes

Scale using estimated queued work, active/KV occupancy, token demand, latency and
available ready capacity. GPU utilization alone is insufficient and can be high
while SLO goodput is poor.

Use a hierarchy:

1. Short-term engine admission/batching and overload control.
2. Replica scaling within warm capacity.
3. GPU-worker provisioning and model distribution for longer-term demand.

GPU scheduling must consider device/profile, CPU/memory, topology, priority and
whole multi-GPU groups. Standard per-pod scheduling does not automatically solve
gang scheduling or tensor-parallel locality. Separate latency-sensitive and
preemptible batch pools where useful, with explicit capacity/eviction policy.

## 12. Failure handling and streaming semantics

A replica failure can lose its in-memory KV state. Options include restarting a
request from retained prompt/history or using engine-supported state transfer,
with explicit cost/compatibility/privacy trade-offs.

A client that already received tokens cannot transparently pretend that a retry
never happened. Define request IDs, stream sequence semantics, partial-response
errors, deduplication and user-visible retry behavior. Tool calls with side effects
need independent idempotency/protection.

Drain replicas by stopping new admissions, then waiting/canceling according to a
bounded policy. Test GPU errors, OOM, worker loss, network partitions, model loading
failure and one slow member of a multi-GPU replica.

## 13. Security and model governance

- Tenant authentication/authorization, per-tier quotas and abuse controls.
- Sensitive prompt/output handling, retention and residency constraints.
- Untrusted model artifacts/custom code and supply-chain verification.
- Prompt injection/tool execution boundaries and restricted downstream credentials.
- Model/version registry, evaluation gates and controlled rollout.
- Clear ownership of safety/quality policy; infrastructure health is not model correctness.

Do not log full prompts/responses by default. Redact or sample only under an
approved data-handling policy.

## 14. Observability and validation plan

Track arrival/admission/rejection, bounded queue age, prompt/output tokens,
TTFT/inter-token/total latency, active sequences, KV allocation/eviction, engine
errors and cancellations. Correlate with GPU memory/compute, CPU/input pipeline,
network/collectives and model-loading health.

Load tests should include realistic length distributions, prompt bursts, long
outputs, cache misses, multiple tenants and failure/drain events. Report SLO
goodput and cost, not only peak benchmark throughput.

Roll out model/engine changes progressively and compare quality plus performance.
A faster quantized model that violates correctness/quality requirements is not a
successful optimization.

## 15. A concise interview walkthrough

1. Clarify workloads, model sizes, length distributions, SLOs and quality/privacy.
2. Explain prefill/decode and estimate weights plus KV memory.
3. Draw gateway, admission, router, engines and the model-control plane.
4. Explain batching, fairness, topology and parallelism choices.
5. Size using measured SLO goodput and failure/burst headroom.
6. Cover streaming retries, draining, cold starts and recovery.
7. Finish with telemetry, security, rollout and cost trade-offs.

### Follow-ups

**Why not batch everything?**

**Short answer:** Waiting to form larger batches can violate latency targets and let
long requests delay short ones. Bound batch waiting, tokens and concurrency against
measured time-to-first-token and inter-token latency.

**Why not scale on utilization alone?**

**Short answer:** Busy GPUs can coexist with growing queues, memory pressure or poor
user latency. Scale using admitted demand, queue age and SLO-compliant goodput,
accounting for startup time and capacity limits.

**When would prefill/decode disaggregation help?**

**Short answer:** It can help when their compute/memory profiles justify separate
resource pools and scheduling. Include KV-cache transfer volume, network
latency/bandwidth, synchronization and failure complexity in the benefit calculation.

**How do you protect short interactive requests from long prompts?**

**Short answer:** Separate service classes, bound prompt/token budgets and use fair
admission plus chunked prefill where supported. Verify that priority and batching
policies preserve interactive latency without starving other work.

**What happens after the client disconnects?**

**Short answer:** Propagate cancellation, stop queued/running work when safe and release
KV-cache and request state. Resume or replay only under a defined protocol; a partial
stream is not automatically safe to retry.

## References

- [vLLM documentation](https://docs.vllm.ai/)
- [PagedAttention paper](https://arxiv.org/abs/2309.06180)
- [NVIDIA TensorRT-LLM](https://nvidia.github.io/TensorRT-LLM/)
- [NVIDIA NCCL documentation](https://docs.nvidia.com/deeplearning/nccl/user-guide/docs/)
- [Kubernetes GPU scheduling](https://kubernetes.io/docs/tasks/manage-gpus/scheduling-gpus/)

These technologies are examples, not mandatory product choices. Validate feature
support, licensing, model compatibility and measurements for the chosen versions.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| CPU | Central Processing Unit — the processor executing instructions. |
| CUDA | Compute Unified Device Architecture — NVIDIA's GPU programming platform. |
| GB | Gigabyte — 10^9 bytes; a decimal unit. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| GiB | Gibibyte — 2^30 bytes; a binary unit. |
| HTTP | Hypertext Transfer Protocol — an application-layer request/response protocol. |
| KV | Key/Value — in LLM attention, the cached key and value tensors. |
| LLM | Large Language Model — a model trained to process and generate language/token sequences. |
| NCCL | NVIDIA Collective Communications Library — GPU collective-communication primitives. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| NVIDIA | A GPU vendor and brand name, not a standard acronym to expand. |
| NVLink | NVIDIA's high-bandwidth device interconnect; a product name rather than a standard acronym. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| PCIe | Peripheral Component Interconnect Express — a high-speed device interconnect. |
| SLI | Service Level Indicator — a measured service-quality signal. |
| SLO | Service Level Objective — a target for an SLI over a defined window. |
| TTFT | Time To First Token — delay from request arrival to the first generated token at a defined boundary. |
