# Interview training — C++ data structures and SRE systems

An English interview curriculum: **34 data-structure/reference pages**, **12
systems deep dives**, a structure-selection guide and an SRE question bank.

## Question and glossary format

Every interview question or checkpoint has a **short answer immediately below it**:
usually 1–3 sentences, focusing on the mechanism and the key caveat. Keep it well
under ten lines; retain deeper explanations separately when useful. When a page uses
acronyms, end it with an **Acronyms** section defining those abbreviations.

## SRE and systems track

Start with [SRE interview questions](sre_interview_questions.md) for model answers,
follow-ups, leadership scenarios and a preparation checklist. Then study these
domain courses. Priorities reflect this preparation plan, not universal hiring rules.

| Priority | Domain | What to master |
| --- | --- | --- |
| Very high | [Linux internals](systems/linux.md) | Scheduling, virtual memory, OOM, cgroups, namespaces and eBPF |
| Very high | [Kubernetes](systems/kubernetes.md) | kubelet, containerd/CRI, CNI, CSI and troubleshooting |
| Very high | [Networking](systems/networking.md) | TCP, DNS, conntrack, eBPF and tail latency |
| Very high | [System design](systems/system_design.md) | Capacity, scalability, availability and recovery |
| High | [Distributed systems](systems/distributed_systems.md) | Consensus, replication, consistency and failure modes |
| High | [Observability](systems/observability.md) | Prometheus, metrics, tracing, profiling and SLOs |
| High | [GPU infrastructure](systems/gpu_infrastructure.md) | NVIDIA drivers, CUDA, Kubernetes scheduling and NCCL |

### Focused deep dives

- [NUMA and CPU topology](systems/numa_cpu.md): placement, memory locality,
  CPU/Topology/Memory Managers and GPU/NIC locality.
- [Linux performance interview drills](systems/linux_performance.md): 100% CPU
  without progress, RSS/VSZ/page cache, OOM selection and mutex contention.
- [BGP for racks, data centers and Kubernetes](systems/bgp_data_centers_kubernetes.md):
  sessions, routing policy, ECMP, route reflectors and pod/service advertisements.
- [Advanced TCP, RDMA and InfiniBand](systems/advanced_networking.md): BDP,
  congestion, verbs, RoCE, fabric behavior and GPU networking.
- [Large-scale LLM inference](systems/llm_inference_platform.md): prefill/decode,
  KV-cache sizing, batching, GPU groups, admission, SLO goodput and recovery.

Read Linux → Kubernetes → networking → distributed systems → observability →
system design. Add NUMA/performance/BGP for platform roles, and GPU/RDMA/LLM
inference for AI-infrastructure roles. For every topic, practice a two-minute
explanation followed by a failure scenario and an evidence-driven diagnosis.

Commands/configurations in systems pages are **illustrative study material**,
not changes executed against any machine or cluster. Check versions, permissions,
overhead and approval before using them in a real environment.

## C++ data-structure track

The reference pages cover standard container families, common non-owning views,
and the custom structures used in the exercises.

## Start here

1. Read [How to choose a structure](choosing_a_structure.md): short explanations,
   a decision table, trade-offs, and interview examples.
2. Learn the common building blocks: vector, hash map, stack, queue, and heap.
3. Study the relevant reference page before implementing an exercise.
4. Explain the invariant and complexity aloud, then test edge cases without
   relying on a memorized container name.

Every reference page includes **use cases, representation, operation complexity,
specifications, pitfalls, and an example**. Practice links lead back to the
[exercise collection](../INDEX.md). A linked legacy exercise is practice material,
not a blanket claim that every implementation is correct or production-ready.

## Suggested learning path

| Stage | Topics | Goal |
| --- | --- | --- |
| 1 — Everyday C++ | array, vector, string, span, string_view | Ownership, indexing and contiguous memory |
| 2 — Membership and ordering | unordered_map/set, map/set and duplicate variants | Exact lookup vs sorted queries |
| 3 — Processing order | stack, queue, deque, heap | LIFO, FIFO, monotonic processing and priority |
| 4 — Nodes and relationships | lists, trees, tries, graphs, Union-Find | Invariants, traversal and connectivity |
| 5 — Design questions | hash table, min stack, ring buffer, randomized set, time map, LRU/LFU | Combine structures to satisfy an API |
| 6 — Dynamic intervals | prefix sums, Fenwick tree, segment tree | Match update/query requirements |

## Structure reference

### Sequences and text

- [Fixed-size array — std::array](structures/array.md) — A contiguous sequence whose size is known at compile time. Choose it when the number of elements is part of the type.
- [Dynamic array — std::vector](structures/vector.md) — The default owning sequence for most interview problems: fast indexing, compact memory, and efficient iteration.
- [Double-ended queue — std::deque](structures/deque.md) — An indexed sequence with efficient insertion and removal at both ends.
- [Doubly linked list — std::list](structures/list.md) — A node-based sequence optimized for insertion, deletion and relinking at already-known positions.
- [Singly linked list — std::forward_list](structures/forward_list.md) — A minimal forward-only linked sequence. Useful for learning pointer manipulation and low-overhead node chains.
- [Owning byte string — std::string](structures/string.md) — Own and modify a sequence of char values. Use it for text when byte-level operations match the problem's character model.

### Borrowed views

- [Borrowed contiguous sequence — std::span](structures/span.md) — Pass a contiguous sequence together with its length without copying it. Available since C++20.
- [Borrowed text — std::string_view](structures/string_view.md) — A non-owning, read-only view over characters. It avoids copying when passing or slicing existing text.

### Adapters and compact flags

- [LIFO adapter — std::stack](structures/stack.md) — Expose only last-in, first-out operations when older elements should be processed after newer ones.
- [FIFO adapter — std::queue](structures/queue.md) — Process elements in arrival order: first in, first out.
- [Binary heap / std::priority_queue](structures/priority_queue.md) — Repeatedly retrieve the next smallest or largest value without keeping all elements fully sorted.
- [Fixed-size bit collection — std::bitset](structures/bitset.md) — Represent a compile-time-sized collection of Boolean flags compactly and combine many flags with bitwise operations.

### Ordered associative containers

- [Ordered unique keys — std::set](structures/set.md) — Maintain unique keys in sorted order with logarithmic lookup and updates.
- [Ordered duplicate keys — std::multiset](structures/multiset.md) — A sorted collection that retains repeated values. Useful when every occurrence matters.
- [Ordered key/value dictionary — std::map](structures/map.md) — Associate unique keys with values while keeping keys sorted.
- [Ordered keys with multiple values — std::multimap](structures/multimap.md) — Keep multiple key/value records for the same key, ordered by key.

### Unordered associative containers

- [Hash-based unique keys — std::unordered_set](structures/unordered_set.md) — Fast expected-time membership checks when sorted order is unnecessary.
- [Hash-based duplicate keys — std::unordered_multiset](structures/unordered_multiset.md) — An unordered collection that stores each repeated occurrence separately.
- [Hash-based dictionary — std::unordered_map](structures/unordered_map.md) — The usual choice for frequency tables and exact key-to-value lookup without ordering.
- [Hash-based keys with multiple values — std::unordered_multimap](structures/unordered_multimap.md) — Associate multiple independent values with each key, without sorted-key ordering.

### Trees, relationships and connectivity

- [Binary tree](structures/binary_tree.md) — A hierarchical structure with at most two children per node. A binary tree is not automatically a binary search tree or a balanced tree.
- [Binary search tree and balanced trees](structures/binary_search_tree.md) — An ordered binary tree: left-subtree keys precede the node, and right-subtree keys follow it under a defined duplicate policy.
- [Prefix tree — trie](structures/trie.md) — Index strings by prefixes instead of hashing or comparing whole keys.
- [Graphs: adjacency list, matrix and edge list](structures/graph.md) — Represent arbitrary relationships, including cycles, directed edges, weights and disconnected components.
- [Disjoint-set union — Union-Find](structures/disjoint_set.md) — Maintain a partition of elements into disjoint connected components as new connections arrive.

### Implementation and augmented containers

- [Implementing a hash table](structures/hash_table.md) — Understand what happens underneath unordered_map: buckets, collisions, load factor and rehashing.
- [Stack with constant-time minimum](structures/min_stack.md) — Extend LIFO behavior with get_min() without scanning the stack.
- [Circular queue — ring buffer](structures/circular_queue.md) — A FIFO queue with fixed storage and an explicit full-buffer policy.
- [Randomized set](structures/randomized_set.md) — Combine unique membership updates with uniform random selection of a current member.
- [Time-based key/value store](structures/time_map.md) — Look up the latest value for a key at or before a specified timestamp.

### Interval queries and caches

- [Fenwick tree — Binary Indexed Tree](structures/fenwick_tree.md) — Support point additions and prefix/range sums using a compact array of partial sums.
- [Segment tree](structures/segment_tree.md) — Maintain associative summaries of intervals under updates. The linked implementation supports sums and point assignment.
- [Least-recently-used cache — LRU](structures/lru_cache.md) — A bounded key/value store that evicts the entry not accessed for the longest time.
- [Least-frequently-used cache — LFU](structures/lfu_cache.md) — Evict the least frequently accessed item, using an explicit tie-breaking rule when several frequencies match.

## Reading complexity tables

- Unless a page defines another meaning, **n** is the number of stored elements.
- Scalar element operations are assumed constant-time. Long string hashing,
  comparison, copying, allocation and output costs may add work.
- **Expected**, **amortized**, and **worst-case** are different guarantees; the
  [choice guide](choosing_a_structure.md#5-explain-the-cost-honestly) explains them.
- No container here becomes thread-safe just because individual operations are
  fast. Shared mutation needs an appropriate synchronization design.

## Running examples

The course targets **C++20**. Standard-library reference snippets are complete
programs with standard headers. Copy one into a temporary file and run:

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic /tmp/example.cc -o /tmp/example
/tmp/example
```

On macOS, use `g++-15` for the linked exercises if `g++` resolves to Apple Clang.
Most exercise files use the GCC-only `bits/stdc++.h` convenience header; the
standalone STL course snippets do not require it.

Pages labeled **API example** contain usage fragments of a linked exercise's
class/function. Each exercise already has its own `main()`; compile/run the
exercise using its source header. To try the fragment, replace that demo main
in a **temporary copy**, not in the original exercise. Do not link all exercise
files together: they intentionally define independent programs.

The LFU page uses a policy trace rather than pretending the existing scan-based
legacy exercise is an optimized constant-time LFU cache. Its limitations are
documented explicitly.

## Checking this course

From the repository root:

```sh
CXX=g++-15 python3 interview/tests/test_training.py
```

This checks local Markdown destinations and the exercise index, then strictly
compiles/runs **24 standalone C++ examples and 9 exercise API fragments**.
It does not execute systems commands or require network access. External
references and version-specific platform behavior still require human review.

## Practice routine

For each structure, answer:

1. What invariant makes the advertised operation efficient?

   **Short answer:** State the maintained property, such as a heap's parent ordering or a
   map-to-list correspondence; use the page's specific checkpoint.

2. Which operation is expensive, and is the bound worst-case, amortized or expected?

   **Short answer:** Name the costly operation and the assumption: for example, vector
   reallocation is O(n) while append is amortized O(1).

3. Who owns the elements, and what invalidates references or views?

   **Short answer:** Identify the owning container and its mutation rules; borrowed views
   must not outlive or outlast valid storage.

4. What happens for empty input, duplicates, missing keys and invalid indices?

   **Short answer:** Follow the documented contract, distinguishing valid empty results
   from errors and never assuming unchecked access is safe.

5. When would a simpler structure be better?

   **Short answer:** Prefer a vector, sorted batch or direct scan when the workload does
   not need the extra structure's update/query guarantees.


Then implement a small version, test it against an STL/brute-force oracle, and
explain one real use case and one counterexample.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| AI | Artificial Intelligence — systems performing tasks such as prediction or generation. |
| API | Application Programming Interface — the contract exposed to callers. |
| BDP | Bandwidth-Delay Product — bandwidth multiplied by round-trip time; estimates required in-flight data. |
| BGP | Border Gateway Protocol — exchanges reachability and routing policy between peers. |
| CNI | Container Network Interface — a plugin interface for configuring container networking. |
| CPU | Central Processing Unit — the processor executing instructions. |
| CRI | Container Runtime Interface — kubelet's interface to a container runtime. |
| CSI | Container Storage Interface — a standard interface for container storage integration. |
| CUDA | Compute Unified Device Architecture — NVIDIA's GPU programming platform. |
| DNS | Domain Name System — resolves names and other records through a distributed namespace. |
| ECMP | Equal-Cost Multi-Path — forwarding over multiple eligible equal-cost paths. |
| FIFO | First In, First Out — process the oldest queued entry first. |
| GCC | GNU Compiler Collection — the compiler suite that provides GNU g++. |
| GNU | GNU's Not Unix — the recursive name of a free-software project. |
| GPU | Graphics Processing Unit — a processor suited to highly parallel computation. |
| KV | Key/Value — in LLM attention, the cached key and value tensors. |
| LFU | Least Frequently Used — eviction policy preferring the lowest access count. |
| LIFO | Last In, First Out — process the newest stacked entry first. |
| LLM | Large Language Model — a model trained to process and generate language/token sequences. |
| LRU | Least Recently Used — evicts the entry unused for the longest time. |
| NCCL | NVIDIA Collective Communications Library — GPU collective-communication primitives. |
| NIC | Network Interface Card — the network adapter. |
| NUMA | Non-Uniform Memory Access — memory latency/bandwidth depends on processor-to-memory locality. |
| NVIDIA | A GPU vendor and brand name, not a standard acronym to expand. |
| OOM | Out Of Memory — memory allocation cannot be satisfied under the applicable constraints. |
| RDMA | Remote Direct Memory Access — registered-memory communication using an RDMA-capable device/transport. |
| RSS | Resident Set Size for memory accounting; Receive Side Scaling for NIC packet distribution. |
| RoCE | RDMA over Converged Ethernet — RDMA transport over an Ethernet network. |
| SLI | Service Level Indicator — a measured service-quality signal. |
| SLO | Service Level Objective — a target for an SLI over a defined window. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| STL | Standard Template Library — commonly used shorthand for C++ standard containers, algorithms and iterators. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
| VSZ | Virtual Size — the size of a process's virtual address space. |
| cgroup | Control Group — Linux resource accounting and control for groups of tasks. |
| eBPF | Extended Berkeley Packet Filter — verified programs used for Linux tracing, networking and other hooks. |
