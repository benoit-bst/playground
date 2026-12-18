# Networking for SRE interviews

**Priority: Very high.** Topics: TCP, DNS, conntrack, eBPF and latency.

[Training index](../README.md) · [Advanced TCP, RDMA and InfiniBand](advanced_networking.md) · [BGP](bgp_data_centers_kubernetes.md)

## 1. Follow one request

~~~text
application resolver -> DNS answer -> route/neighbor lookup
 -> TCP connection -> TLS -> proxy/load balancer -> service endpoint
 -> application/dependencies -> response
~~~

First state the vantage point. A successful test from your laptop does not prove
that a pod, node, region or particular client path works. Identify the source,
destination, protocol/port, time range and failing fraction.

## 2. TCP: reliability is not a latency guarantee

TCP provides an ordered reliable byte stream, not message boundaries. It uses
sequence numbers, acknowledgements, retransmissions, flow control and congestion
control.

| Mechanism | What it controls |
| --- | --- |
| Receive window | How much the receiver is prepared to buffer |
| Congestion window | How much data the sender puts in flight under congestion control |
| Retransmission | Recovery when bytes/acknowledgements are considered lost |
| Slow start / congestion control | Adaptation to the network path and congestion signals |
| Keepalive | Optional detection of some idle broken-peer conditions; not an application deadline |
| TIME_WAIT | Protection around recently closed connection identity and delayed segments |

Goodput depends on RTT, loss, allowed in-flight bytes, endpoint CPU and application
behavior. Receiver flow-control limits are not the same as network congestion.

Questions worth answering precisely:

- Does the application reuse connections, or pay DNS/TCP/TLS setup repeatedly?
- Are timeouts connect, read, request-total or idle deadlines?
- Is delay before bytes are sent, on the wire, or while the server is queued?
- Could packet loss produce head-of-line blocking for multiple HTTP/2 streams
  sharing one TCP connection?
- Are retransmissions caused by congestion, physical errors, reordering or a
  measurement artifact? Retransmissions alone do not prove the cause.

## 3. DNS

A resolver may check local policy/cache, recursive resolvers and authoritative
servers. Caches and TTLs affect both performance and failure recovery.

- Separate NXDOMAIN, SERVFAIL, timeout and a valid negative answer.
- Search domains and ndots can generate several queries for one apparent lookup.
- Negative responses can be cached too.
- DNS answers do not prove that the destination is reachable or healthy.
- A TTL is not a guaranteed global traffic-cutover timer; resolver/application
  caching and existing connections can prolong use of an old destination.

In Kubernetes, inspect the pod's resolver configuration, CoreDNS/service path,
upstream resolution and policy. A healthy CoreDNS process is not proof that every
client or upstream path works.

## 4. Conntrack and NAT

Connection tracking records flow state used by netfilter features such as
stateful policy and NAT. A packet may require state lookup/allocation before it
reaches the application.

| Failure | Possible symptom | Evidence |
| --- | --- | --- |
| Table exhaustion | New connections fail while existing ones survive | Count vs maximum, insertion/drop events |
| Excessive churn | CPU/lock pressure and latency | Flow rate, timeouts, dataplane profiles |
| Stale/unexpected NAT state | Wrong or intermittent flow behavior | Tuple mapping, timeouts and path asymmetry |
| Ephemeral-port exhaustion | Outbound connects fail or stall | Source-port usage, socket states, connect errors |

Conntrack table capacity is not the same thing as listen backlog, file-descriptor
limits or ephemeral-port capacity. A cluster's exact use of netfilter conntrack
depends on its dataplane; an eBPF implementation may use different or additional
state maps.

Do not flush conntrack as a diagnostic shortcut: that is a disruptive state change.

## 5. Routing, MTU and packet paths

- Longest-prefix match selects the most-specific matching route.
- Neighbor discovery/ARP maps a next-hop IP to a local-link address.
- Overlays add headers and reduce usable payload size unless the underlay MTU
  compensates. Check the entire path, not only the pod interface.
- Path MTU discovery relies on relevant feedback. Blocking necessary ICMP can
  create “small requests work, large transfers hang” failures.
- ECMP normally hashes flows across next hops; one flow need not use aggregate
  link bandwidth.
- Asymmetric paths can interact badly with stateful devices or reverse-path
  filtering, depending on configuration.

BGP distributes reachability; it does not forward the packets itself. See the
[dedicated data-center BGP page](bgp_data_centers_kubernetes.md).

## 6. eBPF in networking

Programs at XDP, tc, socket or cgroup hooks can implement filtering, load balancing,
observability and policy. Maps hold flow/service/backend state.

Ask which hook is involved, whether traffic can bypass the observed point, and
whether dropped events or map pressure distort the measurement. eBPF is not
automatically faster for every workload and does not remove routing, MTU,
queueing, hardware or operational constraints.

A CNI's eBPF mode may replace particular kube-proxy functions without replacing
every Linux networking subsystem or all connection tracking.

## 7. Latency: measure stages, not just total time

1. Scope affected clients, endpoints, regions, nodes and payload sizes.
2. Separate resolver, connection, TLS, server queue and dependency time.
3. Compare successful/slow/error paths, and changes around the onset.
4. Check endpoint saturation before blaming the physical network.
5. Correlate transport counters with switch/NIC errors and application traces.
6. Validate a bounded hypothesis and confirm useful throughput/latency recovery.

Use percentiles and distributions; do not average p99s across instances. Packet
capture timestamps, sampling, proxy spans and application clocks have limitations.
One fast ping does not prove that a TCP application path is healthy.

## 8. Example inspection commands

For authorized Linux environments; substitute real names/addresses. These examples
are not evidence from an existing incident.

~~~sh
ip address show
ip route show
ip route get DESTINATION_IP
ip -s link show
ss -s
ss -tin
dig example.org
~~~

Where installed/authorized:

~~~sh
sysctl net.netfilter.nf_conntrack_count
sysctl net.netfilter.nf_conntrack_max
~~~

A DNS lookup sends a query; curl sends application traffic. Packet capture,
conntrack dumps and eBPF attachment may be privileged, costly or sensitive.
Scope duration, filters and data handling before using them.

## 9. Interview drills

- New connections fail while established sessions work: compare conntrack,
  backlog, ports, file descriptors, DNS and handshake loss.
- One worker is slow: compare NIC queues, drops, MTU, routes, CPU/softirq load and
  dataplane state with a healthy peer.
- Only large responses fail: investigate MTU/PMTUD and middleware limits.
- A p99 regression follows connection-pool changes: check queueing, new handshakes
  and pool limits before claiming a routing problem.
- A BGP session is Established but traffic fails: distinguish learned, selected,
  installed and actually forwarded routes.

## References

- [TCP specification — RFC 9293](https://www.rfc-editor.org/rfc/rfc9293)
- [Linux networking documentation](https://docs.kernel.org/networking/)
- [Linux nf_conntrack sysctls](https://docs.kernel.org/networking/nf_conntrack-sysctl.html)
- [DNS concepts — RFC 1034](https://www.rfc-editor.org/rfc/rfc1034)
- [eBPF documentation](https://docs.kernel.org/bpf/)
