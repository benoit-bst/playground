# BGP sessions: data-center racks and Kubernetes clusters

[Training index](../README.md) · [Networking](networking.md) · [Kubernetes](kubernetes.md)

## 1. What is a BGP session?

BGP is a routing control-plane protocol: peers exchange reachability information
and attributes used to choose routes. The resulting selected routes may be
installed into a forwarding table; the packets themselves are forwarded by the
router/kernel/ASIC, not by the BGP session.

A session runs over TCP, normally with the listener on port 179. Configuration
includes peer addresses, local/remote AS numbers, address families, policies and
optional authentication/timers. Reachable TCP is necessary but not sufficient
for useful route exchange.

- **ASN:** autonomous system number, an identifier used in routing policy/paths.
- **eBGP:** peers in different ASes.
- **iBGP:** peers in the same AS; route propagation rules differ from eBGP.
- **Prefix:** a destination range, for example 10.244.12.0/24.
- **Next hop:** where to send traffic toward that destination.
- **RIB:** routing information/selection state.
- **FIB:** forwarding entries used for actual packet lookup.

An ASN need not represent an entire company. Data centers often assign private
ASNs to racks, switches or workers to make internal policy and scaling practical.
Private ASN ranges include 64512–65534 and 4200000000–4294967294; use an explicit
plan and prevent inappropriate leakage at network boundaries.

## 2. Three different reasons Kubernetes appears in a BGP design

| Plane/use | What is advertised | Who may peer | What it achieves |
| --- | --- | --- | --- |
| Data-center underlay | Loopbacks, point-to-point links or rack/server subnets | Leaf/ToR and spine switches | IP reachability between racks |
| Pod routing | Pod CIDRs or more specific workload routes | CNI agents, routers or route reflectors | Native pod reachability without a particular overlay |
| Service exposure | LoadBalancer VIPs, and sometimes supported other service ranges | Speaker agents/controllers and routers | Reach external service IPs through eligible nodes |

These are related but **not interchangeable**. A CNI may use an overlay with no
pod BGP sessions while a separate component advertises service VIPs. A routed CNI
may advertise pod routes without providing service-IP allocation/advertisement.
BGP alone neither allocates a service address nor chooses an application endpoint.

## 3. Rack connectivity: leaf/spine example

```text
                  spine A, AS 65000       spine B, AS 65000
                      /       \            /       \
                     /         \          /         \
              leaf / ToR 1                leaf / ToR 2
                AS 65101                    AS 65102
                 rack 1                      rack 2
                  |                           |
            worker / rack subnet       worker / rack subnet
```

Each leaf has uplinks to both spines. An illustrative eBGP underlay exchanges
routes over those links. Multiple suitable equal-cost next hops can be installed
for ECMP, depending on platform policy and best-path/multipath configuration.

Design choices include:

- ASN allocation and whether ASNs repeat by rack, switch role or fabric section.
- Numbered vs unnumbered links, IPv4/IPv6 address families and loopback peering.
- Which prefixes each device originates and which it may import/export.
- Aggregation boundaries and whether aggregation hides individual failures.
- Redundant ToRs, host attachment, link capacity and maintenance behavior.

The diagram is not a complete production design. A production dual-ToR rack and
its server failover behavior require an explicit attachment/routing strategy.

### Why use eBGP inside a data center?

It provides a scalable policy-oriented control plane with well-understood failure
behavior and path attributes. ECMP and a regular leaf/spine topology can provide
many paths. It is not automatically better than every IGP; operational familiarity,
convergence, scale and design constraints decide.

## 4. Session lifecycle and what “Established” proves

BGP's state machine includes Idle, Connect, Active, OpenSent, OpenConfirm and
Established. OPEN messages negotiate parameters/capabilities; KEEPALIVEs maintain
the relationship, UPDATEs announce/withdraw routes, and NOTIFICATIONs report errors.

**Active does not mean healthy active forwarding.** It is a session-establishment
state. **Established proves that the BGP protocol session is up**, not that:

- the desired address family is active;
- a prefix passed import/export policy;
- the path is valid or selected as best;
- the next hop is reachable;
- the route is installed in hardware/the kernel;
- the reverse route or application endpoint works.

An operational diagnosis should follow:

```text
session -> received route -> accepted route -> selected route
        -> installed FIB/next hop -> bidirectional packets -> service response
```

## 5. Route attributes, selection and propagation

An UPDATE carries prefixes plus attributes such as AS_PATH, NEXT_HOP and ORIGIN.
LOCAL_PREF, MED, communities and implementation-specific policy also influence
selection/propagation.

- AS_PATH supports loop detection and policy; shorter is not the first rule in
  every best-path implementation.
- LOCAL_PREF is commonly used within an AS to choose preferred exits.
- MED can suggest an entry preference, subject to comparison rules/policy.
- Communities carry tags that policy can interpret; they do nothing magical
  without an agreed meaning and configuration.
- The longest matching prefix wins at forwarding time, which is distinct from
  choosing among BGP paths for the same prefix.

There is no universally correct one-line best-path ordering across every vendor
and configuration. Inspect the router's selected/rejected path reasons.

iBGP normally does not advertise an iBGP-learned route to another ordinary iBGP
peer. Full mesh, route reflectors or other supported designs address scale; route
reflectors distribute control-plane routes, not necessarily application packets.

## 6. Pod routing options

### Native routed pods

A worker/CNI can originate its allocated Pod CIDR. The fabric learns which worker
or rack reaches that range. Return routes and policy must also work.

Benefits: no mandatory tunnel overhead for that path, potential direct visibility.
Costs: fabric route scale, route churn, address planning, policy and convergence.

### Overlay pods

VXLAN/Geneve/IP-in-IP or another overlay can carry pod traffic across an IP
underlay. The fabric may only need worker/endpoint reachability. BGP may still be
used elsewhere, including service exposure or an EVPN control plane.

### BGP EVPN is not ordinary unicast pod-route exchange

EVPN uses a multiprotocol BGP address family for overlay reachability information,
including MAC/IP and, in supported designs, IP-prefix routes. A VXLAN EVPN fabric
and a CNI advertising IPv4 unicast pod CIDRs are distinct designs even though
both involve BGP.

## 7. Advertising Kubernetes service IPs

A component such as a supported MetalLB, Cilium or Calico configuration may
advertise service addresses toward the fabric. Exact capabilities depend on the
product/version and chosen mode.

Illustrative flow:

```text
client -> router route for service VIP -> selected worker next hop
       -> node/plugin service dataplane -> ready pod endpoint
```

- VIPs are often advertised as IPv4 /32 or IPv6 /128 host routes, but aggregation
  and supported policies can change that.
- Several workers advertising the VIP can enable ECMP at upstream routers.
- externalTrafficPolicy=Local is commonly paired with advertisement only from
  nodes with eligible local endpoints, preserving source IP and avoiding an extra
  node hop in relevant implementations. Verify the actual speaker/dataplane behavior.
- Cluster mode can use another endpoint-selection/forwarding path. Source-IP and
  extra-hop behavior depend on the implementation.
- Endpoint readiness, withdrawal propagation and existing connections matter
  during rollout/failure. A route may be present while the application is unhealthy.

ECMP usually balances by flow hash, not one HTTP request at a time. A few large
flows may distribute unevenly; changing next hops can reset or remap established
flows. Resilient hashing support and connection handling are platform-specific.

## 8. Rack-level example: define policy before configuration

Assume a worker under leaf AS 65101 peers using worker AS 65201.
The worker owns Pod CIDR 10.244.12.0/24 and may advertise a service address from
an explicitly authorized service pool. These are illustrative private addresses.

| Direction | Intended rule |
| --- | --- |
| Worker -> leaf | Permit only the worker's authorized Pod CIDR and allowed service prefixes |
| Leaf -> fabric | Export only approved internal reachability, tagged as needed |
| Leaf -> worker | Provide only the routes/defaults the worker actually needs |
| Fabric -> external boundary | Prevent accidental internal/pod/service route leaks |

Check next-hop reachability and return routing. Do not copy “redistribute all
connected routes” into a worker/router without strict filtering. A typo that
originates a default route or a broad service supernet can have a large blast radius.

For many workers, compare direct ToR peers, rack aggregation, route reflectors
and implementation-supported peering models. Count sessions, prefixes, churn and
failure domains—not only steady-state route count.

## 9. Convergence, BFD and graceful restart

BGP detects session loss through transport state/timers. BFD can provide faster
forwarding-path failure detection and trigger routing reactions where integrated.

- Faster timers increase control-plane sensitivity/load and may amplify transient issues.
- BFD is not an end-to-end application health check.
- Graceful restart can preserve forwarding state through control-plane restarts,
  but stale routes can blackhole traffic if the forwarding path is actually gone.
- Link failure, speaker crash, CNI failure and application readiness loss have
  different detection paths and convergence times.
- Aggregated prefixes may remain advertised when one underlying worker fails.

Define a failure budget and test the complete sequence: detect -> withdraw ->
recompute -> install -> restore successful requests, including reverse traffic.

## 10. Security and operational guardrails

- Explicit prefix/ASN policies and import/export allowlists.
- Maximum-prefix limits, scoped peering and control-plane protection.
- Supported peer authentication such as TCP MD5/TCP-AO where appropriate.
- TTL/hop protections appropriate to direct vs multihop peers.
- Least-privilege automation, reviewed changes and staged rollout.
- Monitoring for unexpected default routes, prefix growth, leaks and churn.

BGP is not encryption for workload traffic. Internal private-AS routing does not
remove the need for application/network security. Internet mechanisms such as
RPKI have a different role from internal rack-prefix authorization.

## 11. Troubleshooting: session vs route vs dataplane

| Symptom | First hypotheses |
| --- | --- |
| Idle/Active, never Established | Reachability, TCP 179 ACL, peer ASN/address, source address, authentication or TTL/multihop mismatch |
| Established, no useful prefixes | Address family, no local origin, import/export filter, missing eligible endpoint |
| Prefix received, not selected | Policy/attributes, AS loop, better competing path, invalid next hop |
| Selected but not forwarded | FIB programming, next-hop resolution, device capacity or dataplane failure |
| Forward works, response fails | Missing/asymmetric return route, stateful policy/NAT, reverse-path filtering |
| Only large packets fail | MTU/encapsulation/PMTUD, not necessarily BGP |
| Uneven load | ECMP flow hashing, few elephant flows, endpoint eligibility or unequal paths |
| Intermittent blackholes | Stale/graceful-restart routes, churn, partial advertisement/withdrawal or aggregation |

Illustrative **read-only** commands on authorized Linux/FRR systems:

```sh
ip route show
ip route get DESTINATION_IP
ip neigh show
ss -nt
vtysh -c 'show bgp ipv4 unicast summary'
vtysh -c 'show bgp ipv4 unicast PREFIX'
vtysh -c 'show bgp neighbors PEER_IP'
```

Replace placeholders; commands/privileges vary by version. Inspect router and
worker views as well as Kubernetes endpoints/events. Avoid clearing sessions,
flushing routes/conntrack or changing policy to “see if it helps.”

## 12. Interview questions

1. Why can a BGP session be Established while a service remains unreachable?

   **Short answer:** Established confirms a control-plane session, not a working data path.
   Check accepted routes, reachable next hops, installed forwarding entries, return routes,
   policy and the serving endpoint.

2. How do you connect racks with eBGP and preserve multiple paths?

   **Short answer:** Peer leaves with spines using a consistent ASN/policy design and
   enable supported equal-cost BGP multipath. Verify next-hop reachability and forwarding
   installation; redundant sessions alone do not ensure multiple usable paths.

3. What differs between pod-CIDR routing and service VIP advertisement?

   **Short answer:** Pod routes direct traffic to workload address ranges; service
   advertisements attract traffic for a virtual service address. Service forwarding and
   endpoint selection still depend on the actual Kubernetes dataplane.

4. Why does ECMP not guarantee equal requests per worker?

   **Short answer:** ECMP usually hashes flows, not individual requests. Unequal flow
   sizes, persistent connections and HTTP multiplexing can concentrate traffic despite an
   equal number of paths.

5. What can go wrong with graceful restart during a real node failure?

   **Short answer:** Peers may retain stale routes while the failed node cannot forward,
   prolonging a blackhole. Use it only with validated restart behavior, bounded timers and
   appropriate failure detection.

6. How do prefix filtering and staged rollout limit a route leak's blast radius?

   **Short answer:** Filters restrict which prefixes and attributes may cross each session.
   Canary peers/racks, route-diff checks and rollback limits prevent a bad policy from
   spreading everywhere at once.

7. What changes if the CNI uses VXLAN rather than native routed pods?

   **Short answer:** The underlay may route only node addresses while the overlay carries
   pod traffic. Check tunnel endpoints, encapsulation overhead and MTU, plus any separate
   service-route advertisements.


A strong answer names the advertisement owner, allowed prefixes, next-hop and
return path, failure detection, route scale and the actual packet-forwarding layer.

## References

- [BGP-4 — RFC 4271](https://www.rfc-editor.org/rfc/rfc4271)
- [Default eBGP route policy — RFC 8212](https://www.rfc-editor.org/rfc/rfc8212)
- [FRR BGP documentation](https://docs.frrouting.org/en/latest/bgp.html)
- [MetalLB BGP mode](https://metallb.io/concepts/bgp/)
- [Cilium BGP control plane](https://docs.cilium.io/en/stable/network/bgp-control-plane/)
- [Calico BGP networking](https://docs.tigera.io/calico/latest/networking/configuring/bgp)

## Acronyms

| Acronym | Meaning |
| --- | --- |
| ACL | Access Control List — rules permitting or denying access. |
| AS | Autonomous System — a routing domain operated under one routing policy. |
| ASIC | Application-Specific Integrated Circuit — hardware specialized for a particular task. |
| ASN | Autonomous System Number — identifies a routing domain in BGP. |
| AS_PATH | Autonomous System Path — BGP attribute listing the autonomous systems a route traverses. |
| BFD | Bidirectional Forwarding Detection — rapid detection of forwarding-path failures. |
| BGP | Border Gateway Protocol — exchanges reachability and routing policy between peers. |
| BGP-4 | Border Gateway Protocol version 4 — the current core BGP protocol version. |
| CIDR | Classless Inter-Domain Routing — prefix-length notation and aggregation for IP networks. |
| CNI | Container Network Interface — a plugin interface for configuring container networking. |
| DNS | Domain Name System — resolves names and other records through a distributed namespace. |
| ECMP | Equal-Cost Multi-Path — forwarding over multiple eligible equal-cost paths. |
| EVPN | Ethernet VPN — a BGP-based control plane for virtual Ethernet/IP reachability. |
| FIB | Forwarding Information Base — entries actually used for packet-forwarding decisions. |
| FRR | FRRouting — an open-source routing-protocol software suite. |
| HTTP | Hypertext Transfer Protocol — an application-layer request/response protocol. |
| IGP | Interior Gateway Protocol — routing within an autonomous system. |
| IP | Internet Protocol — addressing and routing packets across networks. |
| IPv4 | Internet Protocol version 4 — the IP version with 32-bit addresses. |
| IPv6 | Internet Protocol version 6 — the IP version with 128-bit addresses. |
| LAN | Local Area Network — a network spanning a limited local area. |
| LOCAL_PREF | Local Preference — a BGP attribute influencing preferred outbound routes within an autonomous system. |
| MAC | Media Access Control — link-layer addressing and access functions. |
| MD5 | Message-Digest Algorithm 5 — a legacy digest, not a secure modern authentication primitive. |
| MED | Multi-Exit Discriminator — a BGP attribute suggesting a preferred entry path to a neighbor. |
| MTU | Maximum Transmission Unit — the largest packet size supported on a link/path without the relevant fragmentation. |
| NAT | Network Address Translation — rewrites network addresses and often transport ports. |
| NEXT_HOP | Next Hop — a BGP route attribute identifying where traffic should be forwarded. |
| PMTUD | Path MTU Discovery — determines a usable packet size along a network path. |
| RFC | Request for Comments — a numbered publication series including Internet standards. |
| RIB | Routing Information Base — routing information held by a routing process. |
| RPKI | Resource Public Key Infrastructure — supports verification of Internet routing-resource authorization. |
| TCP | Transmission Control Protocol — a reliable, ordered byte-stream transport. |
| TCP-AO | TCP Authentication Option — authenticates TCP segments with stronger key-management support than legacy TCP MD5. |
| TTL | Time To Live — a cache lifetime in DNS or a hop-limit field in IPv4, depending on context. |
| VIP | Virtual IP — an address representing a service or movable endpoint rather than one fixed interface. |
| VXLAN | Virtual Extensible LAN — an overlay encapsulation carrying layer-two frames over an IP network. |
| eBGP | External BGP — peering between different autonomous systems. |
| iBGP | Internal BGP — peering within one autonomous system. |
