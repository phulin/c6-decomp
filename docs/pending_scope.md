# Which pending XP2 functions belong in the simulator?

At `d6e0a1553`, **361** pending addresses have an identified simulation role,
**1,830** have an excluded role and **13,600** still need a decision.
The unresolved group includes both likely tiers. The 2,902 addresses in
`in` and `likely-in` together are a useful review queue. They do not measure
the number of missing mechanics.

| Ledger | Implemented | Pending | In | Likely in | Open | Likely out | Out |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `af7d92ed0` | 72,735 | 15,883 | 363 | 2,602 | 7,219 | 3,869 | 1,830 |
| `d6e0a1553` | 72,827 | 15,791 | 361 | 2,541 | 7,190 | 3,869 | 1,830 |

Holding these role decisions fixed, assigning every remaining uncertainty
either way gives **361–13,961** for the second ledger and **363–14,053** for
the first. These are conditional accounting bounds. The evidence cannot
supply statistical confidence intervals. A missed shared effect could
change an exclusion. A selected branch can still be unreachable for
particular actors or rules.

Each start address appears once. The [whole-image ledger](classification.md)
supplies the population, including partials. Its other statuses remain
untouched. In particular this analysis cannot repair NPC routines already
excluded by the older whole-image policy rules. An included role can be
covered by an existing equivalent, a callback or a shared template.
An excluded endpoint can still invoke required work. Preserve state, order,
RNG, action legality and blockers wherever they occur.

## Settled decisions

`tools/pending_settle.py` gives every pending address a final `in` or `out`
decision. It keeps the `in` and `out` decisions above and settles the likely
and open tiers from whole-image reachability. On the ledger with SHA-256
`e2ec236ff39ec088ea4dabc481c35901e1606f7af9b5929843d266cc6ea1c027` (10,419
pending), **2,620** addresses are in and **7,799** are out.

| Decision | Rule | Addresses |
| --- | --- | ---: |
| in | reachable from gameplay | 963 |
| in | reached from NPC roots by call, virtual or vtable edge | 665 |
| in | sampled or checked execution (`likely-in` with runtime evidence) | 495 |
| in | AI effect analyzer whose type the XP2 rules use | 295 |
| in | presentation or host boundary called from gameplay | 135 |
| in | `in` above | 39 |
| in | AI helper called directly by game code | 17 |
| in | AI archive routine or save-load factory | 11 |
| out | reached only from UI, scripts or the host | 4,973 |
| out | `out` above | 1,723 |
| out | unreachable from gameplay, NPC roots and their static objects | 520 |
| out | major-civilization AI, or registered without an NPC call path | 359 |
| out | logging or debug output | 161 |
| out | AI effect analyzer whose type the XP2 rules do not use | 63 |

The edges are direct calls and jumps, `std::function` callbacks, live virtual
targets (selection `active`, `configured`, `command` or `registered`), taken
function addresses, vtables referenced from code, and static objects that code
loads through the GOT or RIP-relative addresses, together with the vtables and
function pointers stored in them. Type-compatible virtual candidates are not
followed. The static-object edges matter: AI analyzers, for example, are
prototype objects in `.data`, which `GameEffectAnalyzer::GameEffectAnalyzer()`
(`0x20e4650`) registers by type hash, and no code ever references their
vtables.

Two closures decide the result. The core closure starts at implemented
functions outside UI and AI families. It records the AI and UI functions it
reaches without expanding them. The NPC closure starts at the roots in
`target/graph/npc_roots.tsv`. For AI code it follows only calls, virtual
targets, vtables and lambdas subscribed as callbacks. A named evaluator stored
by address or as a `std::function` during registration (for example
`DiplomaticActionEvaluators::Initialize` or `CongressSupport::Initialize`) does
not count as execution. Major-civilization decisions stay external, so AI code
reached only that way is out. The rules fixture (`gameplay.sqlite` in
`c6-re/artifacts/linux-rules/mod-activation-xp2-constructor-final-1`) uses 274
of the 302 analyzer types. The rest are scenario property effects, Heroes and
three requirement types.

The `path` column shows up to six hops back toward a root.

Known limits:

* A static path does not prove that a runtime branch executes. Actor guards
  inside reached functions are not modeled. For example,
  `VictoryStrategy::StartStrategy` is reached from
  `GrandStrategic::DoTurnActivate`, which NPCs run.
* UI functions called directly from gameplay are kept as call boundaries. Many
  of them can be no-op stubs.
* Lua bindings are out because gameplay scripts will be translated to C++. The
  natives those scripts call are already implemented.
* Analyzer use follows the stock rules fixture. Game modes and scenarios that
  add effect types change the result.

~~~sh
python3 -B tools/pending_scope.py
python3 -B tools/pending_settle.py
awk -F '\t' 'NR==1 || $2=="in"' target/graph/pending_settled.tsv
~~~

## Reproduce

Use the main research checkout with the complete [graph](graph.md),
[inventory](inventory.md), [NPC](npc.md), [sampling](sampling.md) and
[runtime](runtime_effects.md) tables, matching assets and sibling
`c6-re` from [HANDOFF](../HANDOFF.md). A build slot may contain only a
subset of the graph. From the full checkout, use the slot's ledger as
`--ledger` if needed. With a fresh address audit the default is local.

~~~sh
python3 -B tools/pending_scope.py
awk -F '\t' 'NR==1 || $2=="in"' target/graph/pending_scope.tsv
~~~

The script accepts `--output` and `--research`. It reads the immutable XP2
fixture and existing analysis tables. Only the generated TSV is written.
The ledger SHA-256 values for the two rows above, in order, are
`dff0723f187ce634b8e869b40848a86e01d0b910b79b4e7d81a7f15e9a21c3a3` and
`1a4af5afcb72ec37e6399a5498ab53c035d94b0473f5260c5326ebfdf076bb5c`.

Filter `scope` for `in`, `out` or `unresolved`. The `tier` column subdivides
the last group into `likely-in`, `likely-out` and `unresolved` (open).
`reason` gives the first applicable decision. `reach` and `screen` retain
the historical stock graph's labels. A blank evidence field means no
witness from that source. Most columns show one example per RVA. Look up
all witnesses in the corresponding graph tables before editing a body.
`edges` counts incoming direct sites, including jumps. The notation
`source@site` gives a source RVA and instruction. A slot witness includes
its concrete address point and byte offset. `open_indirect` marks an outgoing
site lacking a virtual candidate, which may also be a switch or import.

## Evidence behind the decisions

All counts below use the second ledger. Evidence columns overlap.

* **NPCs and decisions.** Barbarian, city-state and Free Cities trees and
  captured callers cover 38 distinct pending roots. The instruction at
  `0x294cc12` loads the string at `0x2f3511d` for the hash at `0x294cc19`.
  The fixture maps Free Cities Raid to Free Cities Assault. Matching its
  nodes to registrations in `0x26b4600` gives 13 pending methods, including
  three additional roots at `0x26f4ae0`, `0x26f9550` and `0x26f9ba0`.
  The retaliation caller at `0x294e8d7` and setup at `0x294cca1` and
  `0x294ccc2` establish shared military operation work. Keep 20 saved
  listener boundaries from owners 62 and 63 and six additional phase
  members from `0x201dde0`. Saved inputs establish registration only.
  The two startup paths through `0x2b30cd0` include clan conversion at
  `0x2637ca1`. Together with global setup the selected sites in
  `ai_setup` identify 56 shared initialization calls.
* **Actor guards.** Four CultureAi choices for votes, bids, resolution
  options and policy slots return immediately for a nonmajor owner.
  See `0x202d291`, `0x202dec1`, `0x202e571` and `0x2030100` and the
  corresponding exit addresses in `reason`. Keep shared listeners and
  rule enforcement. For comparison, Religious::DoTurn writes at
  `0x2173f22` before the major check at `0x2173f42`.
* **Actions and callbacks.** The checked inventory gives 13 pending slots.
  Five cover gameplay execution. Eight naming and cosmetic slots still
  need blocker, state and RNG inspection. Preserve both suppressed and
  selected candidates across receivers. For example `0x2da9df0` is
  inactive at `0x2da2305`, which cannot settle other entry paths.
  Of two exact pending probe targets, `0x28c6a40` has a city-knowledge
  lead and `0x29b1f60` still needs gossip effect review. Perf samples
  and stack paths can include UI, diagnostics and skipped frames.
* **Rules.** A concrete class observed in dispatch plus registration and
  a typed factory → shared allocation → constructor chain identifies 45
  constructor roles. At `0x2451030`, for example, use `construction`
  with the culture victory catalog row. Another 519 have that factory
  path and an attachment in the merged fixture. Check conditions and
  activation. The attachment query follows modifier tables, nested
  modifiers, requirement sets and collection arguments. Raw XML is a
  separate lead subject to updates, deletions and load order.
* **Scripts and output.** 24 pending registered bindings occur in
  selected gameplay scripts. The wider scan preserves gameplay and UI
  locations separately. A leading colon marks an unknown Lua receiver.
  UI usage alone cannot exclude dynamic gameplay consumers. The excluded
  roles comprise 695 formatting and presentation endpoints, 574 editor
  operations, 554 other editor, achievement, summary and text endpoints,
  three retired promise entries and the four guarded choices. Editor
  setup and scenario I/O with possible gameplay relevance remain open.
* **Save/load.** Walk only serialization calls from the [Game stream](game_stream.md)
  writer and reader, including generic wrappers. Keep 77 GameCore writer
  roles and 76 paired reader roles for framing, including AI and summary
  records. The other 142 stream candidates need version and support checks.
  A path cannot prove execution of every branch. Do not implement migrations.
* **Aliases and closures.** Of 571 starts with multiple symbols, only
  `0x23358c0` has distinct demangled names, with multiple object destructor
  owners. Inspect the defining callable before treating a return type as
  library ownership. Of 1,095 closure-marked rows, 851 have an exact,
  unique enclosing signature. Neither a matched owner nor an implemented
  caller proves callback coverage.

## Where to narrow the remaining uncertainty

| Family | Unresolved including likely tiers | Open without a lean | Next check |
| --- | ---: | ---: | --- |
| GameCore AI | 3,715 | 2,998 | Trace actor guards and actual analyzer registrations from shared initialization |
| Cache | 2,887 | 299 | Separate 206 registered send/receive callbacks from UI accessors and order normalization |
| Exports | 929 | 76 | Check canonical versus cached branches and observable host effects |
| Effects | 810 | 272 | Resolve active factory and inherited slots for remaining catalog types |
| Game | 707 | 559 | Trace the 358 gossip entries through observers and persistence |
| Lua | 538 | 345 | Identify receivers, dynamic registrations and scenario activation |
| Serialization | 382 | 272 | Bind remaining archive methods to current save sections |
| Reporting | 288 | 288 | Trace synchronous consumers and turn blocking |

By primary reason, 2,385 open entries need NPC actor or shared policy
resolution, 1,438 need a live path from an incoming witness and 460 need
a matched closure's actual use. Another 228 have no direct, reference,
pointer, callback or slot witness under that screen. Start cache work
with `c6-re/docs/native-arena-cache-whitelist.md` and
`c6-re/docs/linux-reporting-provider.md`. The original reporting path can
run YieldMonitor synchronously, and the cache request path can affect
unready ordering. A blanket exclusion would lose those distinctions.
