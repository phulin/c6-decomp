# Linux XP2 call graph and simulation coverage

## Current implementation estimate

The [runtime audit](runtime_effects.md) exposed three victory collections
referenced by requirement arguments. Including them expands the stock walk
from 38,450 to **38,487 addresses**, including 14,877 with records. Of 291
selected candidates, 283 are closures. Folding them leaves **eight distinct
pending functions** in both the stock and broader walks. The project has
20,456 implemented addresses and no partial records.

The [function records](functions/README.md) identify tests and supplied
dependencies. A completed caller may still rely on a host callback. For
example, the deal tables use host localization and city archives can
report their registrations to an external synchronization service.

Run `python3 tools/graph_scope.py` to refresh the counts in
`target/graph/scope.json` under `implementation`. In `implementation.tsv`,
select a mode (`stock` or `broader`), filter `owner_status` to `pending`,
and deduplicate `owner_rva`. The table retains the original address and
role so each folded callback can be reviewed alongside its owner.
The [additional address table](scaffold_outside.tsv) supplies known
parents. Other closures fold only when the entire enclosing signature
matches one address. A match alone does not verify callback behavior.

The pending count only covers functions selected by the role screen. It
cannot establish gameplay parity. The fixture matches 873 registered
classes and leaves out some ordinary civilization DLC. For example, the
supplied XML exposed Maya capital distance and Bermuda Triangle teleportation
outside both estimates. The role screen also omits tuner initialization and
espionage confirmation text while following their outgoing calls.

The walk keeps edges through `std` and `eastl` functions, but excludes their
implementations from the pending count.

These are planning estimates for external player choices and supplied
catalog inputs. The walk filters 33,439 entries and leaves 106,516
unvisited. The [unvisited breakdown](unvisited.md) identifies 115 larger
behavior or access functions outside both estimates with at least one
non-excluded caller. Neither group is proof of irrelevance. Library templates
can share an implementation, while a single indirect call can hide
gameplay behavior. The number of indexed addresses is not a measure
of gameplay fidelity.

## Lua entry points

Run `python3 -B tools/lua_scope.py` after generating the graph. It follows
the stock edge types, adds references from binding functions to native
methods passed as pointers, and retains the same exclusion boundaries.
The local files `lua_entries.tsv`, `lua_mentions.tsv` and `lua_review.tsv`
record roots, script locations and example paths under `target/graph`.

The scan finds 1,313 named GameCore Lua interface methods including XP1
and XP2. Of those, 1,302 have registration references. The 68 original
bindings add no screened candidates beyond the stock walk. Matching
names in the 13 selected scripts expands that to 145 roots and three
candidates. Across 110 non-UI scripts, 451 roots give 15 candidates.
Starting from all named methods gives 102 candidates, including interfaces
used by editors and UI. Seven roots stop at an exclusion boundary.

Colon calls such as `GetX()` can match several receiver classes and
dynamic lookups can escape the lexical scan. Four scenario paths with
specific call sites appear in [the trigger list](runtime_triggers.tsv).
None of these counts establishes which scenario callbacks actually run.

For a separate estimate of adding autonomous minor players and barbarians,
see [NPC policy scope](npc.md#optional-policy-scope).

## Auditing indirect calls

Run `python3 tools/dispatch_audit.py` after `graph_scope.py`. The audit checks
each predicted edge against the originating instruction, receiver, vtable
address point, byte offset and slot target. This catches inconsistent tables.
It cannot detect a receiver missing from all the input tables.

* In `target/graph/dispatch_sites.tsv`, filter to `stock=1`. Of 8,686 sites,
  1,945 retain one distinct target and 815 retain several. Review the nine
  sites that lost every candidate to a scope boundary. The other 5,917 have no static virtual candidate.
  Separate callbacks, switch jumps and external calls before estimating
  how many of those require more gameplay code.
* In `dispatch_samples.tsv`, the two perf recordings give 513 distinct
  stock site/child pairs. Of those, 195 match retained targets and 25
  could pass through direct tail jumps. Another 280 have no predicted
  candidate and 13 show a different child. All 13 children have records.
  These stacks also inform reachability, so they are not a holdout set.
  Perf can omit intermediate frames.
* Start with `different-child` rows with matching `same_slot_owners`.
  At `0x2c1c7e3` in GetLocationLayer, both Map::GetInstance at
  `0x2c1c7d1` and Cache::Map::GetInstance at `0x2c1c7d8` reach the vptr
  load at `0x2c1c7dd`. The backward scan saw only the latter. The live
  Map and XP2 Map both have the sampled GetUnits at slot `0xc0`.
  The graph now uses the shared Map::IInstance at this join. Matching
  a displacement alone does not justify adding an edge.

For stronger evidence, propagate receiver sets across control-flow joins
and resolve secondary address points and adjusting thunks before comparing
targets. Check callback registrations separately. Collect independent
traces of actual indirect branches during setup, human commands, turn
changes, DLC effects and save/load. Record caller site and target as
module-relative addresses, plus the concrete vptr for virtual calls.
Review every unpredicted target before including or excluding it. Keep
unexercised sites visible and compare state and RNG after each command
to catch differences even when the targets agree.

## Original graph analysis

At the `db5fd18` function index, budget **about 3,000 unindexed native
addresses** for stock simulation with external player choices and supplied
catalog inputs. The role screen finds **742 runtime and 2,294 data** candidates.
Of these 3,036 entries, 2,126 have direct calls or jumps from reached,
documented routines. Many correspond to field reads, shared code or behavior
already expressed inline. The number of genuinely missing mechanics is smaller
and cannot be read directly from native symbols.

## Reproduce and inspect

From the project root use Python 3.11+, GNU binutils, g++, llvm-config-18
and LLVM 18 development libraries. Use the [pinned inputs](inventory.md)
and regenerate the inventory first if absent. The optional annotation step
there reproduces prior evidence tags. All generated evidence stays local.

```sh
python3 tools/inventory.py
python3 tools/graph.py
python3 tools/graph_scope.py
cd target/graph
awk -F '\t' '$3=="behavior" {print $1,$4,$12}' review.tsv
awk -F '\t' '$3==1 && $2=="definition" {print $1,$8}' coverage.tsv
awk -F '\t' '$2=="0x2661513"' virtual.tsv
```

Rerun just graph_scope.py after editing [function records](functions/).
`scope.tsv` lists each RVA once, including disconnected code. Follow
`parent`, `site` and `via` for a shortest path. `reach` names the first
traversal that reached the node, which may differ from the shortest path.
`records.tsv` preserves all links and limitations. Partial wins on duplicate
addresses. `review.tsv` collects selected absent entries and all partials.
`coverage.tsv` applies a role to every non-excluded absent address. Its
`walk` column selects the main estimate. `record_roots` includes the main
walk, whereas `extra_slots` shows additions only.

## Whole image

* `symbols.tsv` records 180,151 symbols at 178,442 entries, including seven
  size-less CRT entries with inferred extents and 243 thunks. `direct.tsv`
  has 480,052 internal calls and 39,211 inter-entry jumps (possible tail
  calls), plus 93,253 calls and 19,666 jumps to imports. `plt.tsv` keeps
  stub and relocation identity. Every direct site resolves locally or to
  an import. Thunks keep their own entries and branches.
* `bases.tsv`, `points.tsv` and `slots.tsv` decode Itanium RTTI, including
  construction tables and empty address points. There are 8,411 tables,
  8,512 address points (101 with nonzero subobject offset) and 74,805
  internal function slots. Match the receiver's base offset and byte slot
  on a compatible ordinary table. Skip virtual inheritance paths requiring
  runtime offsets. 1,079 sites have a secondary address point candidate.
* `indirect.tsv` retains all 36,959 indirect calls and jumps including
  possible switch tables. `types.tsv` and `virtual.tsv` give receiver and
  per-site evidence. A 24-instruction backward scan looks for a vptr and a
  unique DWARF register location or return type. It stops at explicit
  branches but can cross incoming joins and miss aliases or register writes.
  These and the four pinned site interpretations yield **candidates** at
  5,320 sites (23,495 site/target pairs). All 527 prior dispatch rows are
  checked by site, class and target. The other 31,639 sites have no such
  internal candidate.
* `references.tsv` and `pointers.tsv` retain code references and relocated
  function pointers separately. Only recognized registration patterns enter
  the walk. `callbacks.tsv` includes factories, signal and delegate patterns
  and references near slot creation. `members.tsv` adds 33 virtual member
  registration rows using the encoded offset and zero this-adjustment.
  Registration implies possible availability. Proximity alone can mislead.
* `registrations.tsv` and virtual selection tags preserve inactive choices.
  The walk favors XP2 overrides, omits caches, checks 63 active unit operation
  classes, matches unit commands by normalized name and uses registration
  evidence for city, player and message handlers. Both base and derived
  handlers can survive. Three unmatched commands and one unmatched rule
  are listed in `summary.json`. `boosts.tsv` maps the 64 initialization
  cases in [research_init.cpp](../src/research_init.cpp) to 74 listener
  sites, 52 with fixture definitions.
* `observed.tsv` pairs adjacent XP2 stack frames at indirect calls using
  the saved return address minus one. Of 633 distinct pairs, 212 match a
  static virtual candidate. Tail calls can expose deeper descendants.
  Sampling covers only two workloads.

## Reachability and uncertainty at `db5fd18`

Use the [inventory](../tools/inventory.py) roots except snapshots, script
bindings and selected slots on 870 configured rule classes. Apply
[scenario filters](../tools/graph_scope.py) for built-in policy, optional
modes, excluded families, output and unused rules. Keep turn blockers,
notifications and stateful RNG paths. This is a name-based approximation.
The cumulative traversals in `scope.json` show the effect of dispatch.

| Evidence added | Reached | Documented | Priority gaps reached |
|---|---:|---:|---:|
| Direct calls and jumps | 27,307 | 8,004 | 0 |
| Previously checked slots | 30,682 | 9,436 | 0 |
| Additional typed dispatch | 34,366 | 10,433 | 1 |
| Registration candidates | 37,606 | 11,838 | 28 |
| Sampled descendants | 38,450 | 11,998 | 28 |

The old 10,205-entry worklist has 180 absent addresses, including 94
policy and 53 excluded-family entries. The new walk reaches 26,452 absent
addresses. The role screen separates 19,755 shared or template bodies,
1,307 closure helpers, 1,012 plumbing entries and other residuals from
the estimate. These buckets can hide logic. `sensitivity.json` gives all
counts and alternative scenarios.

* Runtime includes **118** selected entries detailed below, 184 effect
  adapters, 175 game accessors, 156 larger constructors, 39 other listener
  bodies, 25 weighted helpers, 25 notification and 20 other bodies.
  Keeping the 118 and screening the remaining non-constructors over 16
  bytes gives **377** entries to review for substantive work. Expect on
  the order of hundreds of reviews. Size alone cannot establish equivalence.
* Data includes 1,142 definition members, 361 globals, 213 identifiers,
  503 collection specializations and related helpers, and 75 configuration
  entries. 1,022 definition members and 356 globals are at most 16 bytes.
  Leave 352 repository wrappers, 398 iterators and 51 labels separate.
  Native loading would add 227 absent BuildDefinition entries for types
  used here.
* Of 16,357 implemented and 42 partial RVAs, 14 partials are reached.
  Outside the walk, 504 records hit filters and 3,897 lack paths, including
  partial project milestones at `0x29e69a0` and `0x29ead00`. Seeding every
  allowed record adds 148 runtime and 201 data candidates (24 more logic
  reviews), including paths through streams.
* 5,917 reached indirect sites lack a static internal candidate. Of these
  469 look like host or library types, 1,661 more occur in recorded callers,
  369 in other named callers and 3,418 in shared or template code. Separately
  seeding even unseen slots on compatible gameplay classes after method and
  builder exclusions adds 419 runtime (230 constructors) and 11 data entries,
  including 65 more logic reviews. These stress tests overlap and give no
  completeness guarantee.

## Selected gaps at `db5fd18`

Start with **28** likely behavior gaps. Eighteen boost checks and a themed
building count accompany 22 absent live listener bodies. For example,
`0x2661513` dispatches to initialization at `0x283eb90`, which references
`0x2848e00` at `0x283f143`. That listener calls `0x2842ed0` to check a
coastal city. Seven modifier event bodies attach to player initialization,
game start, great person activation, alliances and plot annexation through
`0x23de2b0`. Empty GreatWorkModifiers and ComplimentModifiers filter three
other listeners. Canal direction at `0x2bd5f10` is a candidate at
`0x2a3cd50`. Archaeology home loss at `0x2c120f0` is registered from
`0x2c11f70` and can call the recorded unit manager through slot `0x70`.

The 118 also include four subscription entries and 64 conditional entries
for territory generation (37), city naming RNG (17) and agenda state or
RNG (10). Keep 24 likely equivalents separate. The quest switch bodies in
[quests.cpp](../src/quests.cpp) cover related branches for 23 specialized
entries, and `0x29efc10` forwards to recorded `0x2de5c40`. Verify each
against current C++ before adding an implementation record.
