# XP2 callback worklist

[Open the ranked function list](runtime_worklist.tsv). Each row is one
native address without an implemented record. Start with the eight stock
functions. The rest are candidates from related classes, data files and
direct calls. A method can already have equivalent logic in a caller.

| Priority | Filter on tier | Functions | Evidence to check |
|---|---|---:|---|
| 1 | stock | 8 | Six observed victory methods and two roster callbacks |
| 2 | dlc | 72 | Ordinary DLC XML and supporting code |
| 3 | expansion1 | 21 | Check whether XP2 still selects the earlier rule |
| 4 | mode | 68 | Requires a mode-specific fixture |
| 5 | scenario | 24 | Check scenario and ruleset before scheduling |

## Suggested batches

Filter on both tier and area. For each function, inspect its listing with
`python3 tools/xp2.py RVA`, check its existing source and test locations,
then follow the [handoff](../HANDOFF.md). Check registration and live state
with the relevant fixture before treating an effect as connected.

| Area | Rows | First comparison to make |
|---|---:|---|
| stock / victory | 8 | Enumerate members of multi-player and opposing teams before and after elimination. Check victory invalidation. |
| dlc / portugal | 4 | Compare João III's trade capacity before first contact, after repeated contact and after removal. |
| dlc / byzantium_gaul | 7 | Compare Biosphère science by terrain feature. Check Gaul's city-adjacent district rejection. |
| dlc / kublaikhan_vietnam | 11 | Compare allowed district features, woods unlock and Thành tourism. Begin with the direct culture setter. |
| dlc / catherinedemedici | 8 | Check project culture and tourism with zero, one and multiple surplus luxuries. |
| dlc / great_people | 29 | Split by class. Check envoy and suzerainty changes, unit grants, city transfer, wonder purchase and era eligibility. |
| dlc / nubia_amanitore | 6 | Cross the district threshold through population, city and district changes. Check listener invalidation. |
| dlc / grancolombia_maya | 4 | Change Lahore suzerainty and check Maya identity. The meteor unit grant shares a class with Hanno under great_people. |
| dlc / vikingslandmarks | 3 | Cross the Industrial Era requirement and check the change notification. |

## How to read the evidence

* `observed` and `stock-callback` refer to the [runtime findings](runtime_effects.md).
  Entry and dispatch counters can describe the same invocation. Never add them.
  Zero means no hit in the available probes, which varied by run.
* `slot+xml` marks a matching dispatch slot and XML use. Of 33 original
  DLC candidates, 32 entered the queue. The graph's existing excluded-family
  filter kept `0x23d06c0` in the review table.
* `xml-class` includes class-local methods such as initialization, removal
  and event handlers. The generator also reads requirement types and
  collection arguments directly, so it can catch unsampled classes.
* `direct-callee` identifies a missing named gameplay mutation one call
  from a candidate. Its related addresses are callers. Other rows list
  selected callees. The helper's rule and example come from its caller.
* The origin and example are one representative reference per address.
  Tier order favors ordinary DLC over expansion-only, mode and scenario
  files. XML alone cannot establish a live attachment. The scan omits
  SQL, Update elements, load order, closures, presentation and AI policy.
  Short methods and constant returns are included when part of the contract.

## Regenerate

After the [graph and trace analysis](runtime_effects.md), run
`python3 -B tools/runtime_worklist.py` from the repository root. It reads
current implementation records and checks each remaining address against
both scaffold markers. Refresh the graph and trace analysis when changing
scope or adding captures. The generator also writes
[the review table](../target/graph/runtime_review.tsv) locally. It accounts
for unselected sibling addresses and observed methods outside the queue,
including the AI city query and gossip callback. The counts here describe
the initial queue. The TSV is authoritative as implementations land.
