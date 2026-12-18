# Observability for SRE interviews

**Priority: High.** Topics: Prometheus, metrics, tracing and profiling.

[Training index](../README.md) · [Linux performance](linux_performance.md) · [System design](system_design.md)

## 1. Start with a question, not a dashboard

Observability should help determine whether users are affected, where time/errors
originate, and which hypothesis fits the evidence. Telemetry presence is not proof
of measurement quality or a complete view.

| Signal | Best suited for | Limitations |
| --- | --- | --- |
| Metrics | Trends, rates, aggregates, alerting | Limited per-event context; label cardinality costs |
| Logs | Detailed events and local context | Volume, privacy, sampling and missing correlation |
| Traces | Request paths and time across boundaries | Sampling, instrumentation gaps and async propagation |
| Profiles | Where CPU/wait/allocation cost accumulates | Sampling bias, permissions, symbol and overhead issues |
| Events/changes | Deployment/configuration timeline | Correlation does not prove causation |

Correlate with stable service/instance identifiers, timestamps and trace/span IDs.
Do not place unbounded request IDs into metric labels.

## 2. Metrics: choose the right type

- **Counter:** cumulative events; use rate/increase over a sensible window.
  Counters can reset when processes restart.
- **Gauge:** current value, such as queue depth or temperature; taking a rate is
  only meaningful if the change itself answers your question.
- **Histogram:** distribution bucket counts plus count/sum; enables aggregation
  and approximate quantiles with appropriate bucket handling.
- **Summary:** client-computed quantiles in common implementations cannot simply
  be aggregated across instances. Its count/sum remain useful separately.

A p99 is not an average, and the average of instance p99s is not a fleet p99.
Averages can hide a slow tail or one overloaded shard.

For user-facing services, begin with traffic, errors, latency and saturation.
Use USE-style utilization/saturation/errors for resources, and connect diagnostics
to user journeys/SLOs rather than paging on every resource threshold.

## 3. Prometheus architecture and query model

Prometheus commonly scrapes targets into labeled time series and evaluates rules.
Exporters expose system/component data. Service discovery selects targets;
relabeling affects which targets/labels are kept.

Understand:

- Scrape interval vs rule evaluation interval vs query step.
- Instant vectors vs range vectors.
- Counter resets and why rate is computed per series before aggregation.
- Recording rules for repeated expensive queries.
- Missing/stale series vs measured zero.
- Remote write/backends, retention and HA replica deduplication.
- Alert rules vs notification routing/grouping/silencing.

Query examples below use **illustrative metric names/labels**, not discovered
production schemas. Confirm semantics and eligibility before adapting them.

~~~promql
# Request throughput; compute rate before summing counter series.
sum(rate(http_requests_total[5m]))

# Illustrative 5xx fraction; requires traffic and an agreed eligibility model.
sum(rate(http_requests_total{status=~"5.."}[5m]))
/
sum(rate(http_requests_total[5m]))

# Classic histogram p99 across instances; preserve le when summing buckets.
histogram_quantile(
  0.99,
  sum by (le) (rate(http_request_duration_seconds_bucket[5m]))
)
~~~

The histogram example assumes compatible classic bucket boundaries and units.
Native histograms have different query/storage considerations. Very sparse traffic,
bucket resolution and short windows affect quantile usefulness. Define how you
handle a zero denominator and missing success/error series; do not silently make
missing telemetry mean “healthy.”

## 4. Cardinality and storage cost

A series is identified by its complete label set. Approximate a potential
Cartesian product before adding dimensions.

Example: 100 services × 20 methods × 10 status classes × 50 instances could
already produce up to 1,000,000 combinations, before histogram buckets.
Actual combinations depend on the workload.

Avoid user IDs, full URLs, session IDs or exception text as labels. Prefer bounded
route templates/status groups. Consider scrape volume, active series, churn,
retention, query load and remote-write backlog—not only disk capacity.

## 5. Tracing

A trace contains related spans with start/end timing, attributes and parent/link
relationships. Propagate context across HTTP/RPC, queues and asynchronous work.

- Separate queueing, application execution and dependency spans.
- A missing span may indicate instrumentation/sampling gaps, not zero work.
- Parent duration is not the sum of child durations when children overlap.
- Clock differences and inconsistent instrumentation can distort interpretation.
- Head sampling makes an early decision; tail sampling can retain slow/error
  traces after observing more context, at additional buffering/operational cost.
- Sampling policy can bias which requests are visible. Do not infer the whole
  population's error rate from a selectively retained trace set.

## 6. Profiling

| Profile | Question |
| --- | --- |
| On-CPU | Which stacks consume CPU cycles/time? |
| Off-CPU / wait | Where do threads block or remain descheduled? |
| Allocation | Which code allocates, and at what rate? |
| Heap/live objects | What remains allocated/retained? |
| Lock contention | Which locks/stacks accumulate waiting? |

A CPU flame graph's width reflects sampled stack cost, not chronological time.
A thread blocked on a mutex can be absent from an on-CPU profile. Use matching
symbols/build IDs and understand optimized/inlined frames and unwinding quality.

Capture bounded profiles with authorization. Instrumentation can perturb timing,
create sensitive output and require kernel/runtime privileges.

## 7. SLOs and alert design

Define a user-centered SLI, target, window and eligibility/missing-data semantics.

~~~text
error budget fraction = 1 - target
burn rate = measured bad-event fraction / error budget fraction
~~~

For a 99.9% target, a 1% bad-event fraction burns at 10×. Multi-window burn alerts
combine fast detection with confirmation and longer-term budget protection.
Thresholds must reflect the objective, evaluation windows, traffic and response
policy; copying numbers blindly can produce ineffective alerts.

Good pages are actionable, owned and linked to impact, dashboards and a runbook.
Use tickets for slower risks that do not require waking someone. Group/deduplicate
notifications, test routing, and review false positives and missed incidents.

## 8. Is the service broken or is telemetry broken?

**Short answer:** Compare independent user/synthetic evidence with telemetry freshness,
ingestion and schema changes. An empty chart means unknown until you distinguish no
traffic from missing or broken measurement.

1. Check direct user/synthetic evidence and independent signals.
2. Confirm targets, ingestion timestamps and label/schema changes.
3. Inspect scrape/agent health, queue/backlog, dropped samples and backend limits.
4. Compare regions/instances and telemetry paths.
5. Declare visibility loss explicitly; never turn an empty chart into a healthy assertion.

Keep an independent way to detect failure of the main observability pipeline.

## 9. Interview drills

- A latency alert fires but average latency is stable: inspect distributions,
  route mix, instance skew and the exact histogram query.
- Prometheus memory grows rapidly: active series/cardinality/churn, scrape changes
  and query/ingestion behavior before simply increasing retention.
- Traces look healthy during an outage: sampling, context propagation and missing
  instrumentation may exclude the affected path.
- CPU is high but work stalls: compare on-CPU profile, useful progress and thread/lock state.
- Alerts are noisy: connect pages to impact and an explicit response, not merely
  longer notification delays.

## References

- [Prometheus metric types](https://prometheus.io/docs/concepts/metric_types/)
- [Prometheus histograms and summaries](https://prometheus.io/docs/practices/histograms/)
- [Prometheus querying](https://prometheus.io/docs/prometheus/latest/querying/basics/)
- [OpenTelemetry concepts](https://opentelemetry.io/docs/concepts/)
- [Google SRE workbook — SLO alerting](https://sre.google/workbook/alerting-on-slos/)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| CPU | Central Processing Unit — the processor executing instructions. |
| HA | High Availability — keeping service usable despite specified failures. |
| HTTP | Hypertext Transfer Protocol — an application-layer request/response protocol. |
| RPC | Remote Procedure Call — invoking an operation across a process/network boundary. |
| SLI | Service Level Indicator — a measured service-quality signal. |
| SLO | Service Level Objective — a target for an SLI over a defined window. |
| SRE | Site Reliability Engineering — engineering service reliability and sustainable operations. |
| p99 | 99th percentile — the value at or below which approximately 99% of observations fall. |
