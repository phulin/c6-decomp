# Movement costs and movement points

[Movement effects](movement_effects.md) update unit and player movement, sight,
terrain restrictions, portal links and adjacent yield grants.

`GameCore/Rules/Movement/Instance.hpp` declares the cost rules for a directed
step. `GameCore/Formation/Movement.hpp` declares formation searches and
`Simulation/Movement/Player.hpp` holds one owner's movement state.
[Move To execution](skip_turn.md) uses the resulting path, formation
budget and movement accounting. Placement rules can use layered occupancy,
terrain and player state. Combat resolution, plot entry effects and turn
sequencing remain external.

## Evidence

I inspected the supplied Linux XP2 ELF for Steam build 15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The following entry addresses are relative to that module. The local research
notes on movement costs, unit movement state and expenditure helped locate
the corresponding methods. All fixed-point movement amounts use signed 32-bit
Q8. A whole point is 256. Whole-point conversions, sums and differences wrap
to 32 bits. Comparisons use signed values.

| Original entry or family | RVA | Observed behavior |
|---|---|---|
| MovementCost values, defaults and parameterized initialization | `2945cc0`, `2945d40` | Both constructors initialize a single query and its four cost fields. Only the soft maximum starts nonzero at 8,388,607 whole points. |
| GetFinalCost, ChangeRegularCost, UpdateHardMinimumCost, UpdateSoftMaximumCost, ChangeToPlotExitCost, GetToPlotExitCost | `2945de0`, `2945e70`, `2945e80`, `2945eb0`, `2945ee0`, `2945ef0` | Cap regular cost, apply the minimum, then replace nonpositive results with one whole point. Keep the destination exit addition separate. |
| MovementCostNoZOC, MovementCost and its mutable values overload | `2948430`, `29484e0`, `2949170` | The first bypasses minimum selection. A slowed step uses positive remaining points or the maximum as the minimum. Other steps use the input exit amount, including when flag bit 11 suppresses zone of control. |
| ApplyMovementRules | `2949850` | Run the nine phases below in order. |
| City, terrain, feature, improvement | `2bed5a0`, `2bed5f0`, `2bed680`, `2bed700` | A city caps cost. Ignoring terrain still adds one when its definition exists. Ignoring a feature skips its change. Improvement change always applies when defined. |
| AlongRoute, CrossingRiver, IsRiverCrossing, IsBridgeBetweenPlots | `2bed760`, `2bed890`, `2bed3b0`, `2bed460` | Water or a city at either endpoint excludes a river crossing. A crossing requires two intact bridged routes for a route discount. River cost can still accrue under that cap. |
| Float assignment | `1fceb70` | A strictly greater destination route cost wins. Otherwise use the source. Convert the floor and low eight bits of the scaled fractional part separately using Linux binary32 arithmetic. |
| CrossingPortal, IsAdjacentPlotCoord | `2bed8f0`, `26b1030` | Search six neighbors of the destination using the existing wrapped grid geometry. A portal adds cost only for a connected nonadjacent pair. |
| Embarking, Disembarking | `2bed9f0`, `2bedbb0` | A water endpoint with city attributes valid for the formation domain needs no embarkation. Both district lookups test completion on the source. A destination district replaces the source free-embark flag. Even a free transition adds any remaining points above base to the exit cost. |
| Unit terrain and feature ignores | `2c27cc0`, `2c27d00` | Use definition indices. The terrain bound comes from the invalid-terrain vector, then the ignore-terrain vector supplies the value. |
| Formation GetIgnoreCost without an index | `293d420` | Read the separate member terrain-cost flag at `293e9e0`. Missing members are skipped. Any ignoring escort suffices, otherwise all found members must ignore. The reviewed nine phases use the indexed queries. |
| Formation terrain, feature, river and shore ignores | `293d4d0`, `293d590`, `293d830`, `293d6d0` | All found units must ignore the cost unless an ignoring escort confers it. |

The XP2 symbols and `c6-re/docs/linux-movement-cost.md` identify both entries
as `Values` constructors. The default has null identities, zero moves and a
query selector. Use `step.CostValues(exit_q8, selector)` for the mutable
cost call and individual rule phases. It borrows the formation and both
plots, converts whole base moves to Q8, and copies maximum, remaining and
exit moves in Q8. Keep the same step alive and its resolved facts stable
while applying rules. The exit input and destination exit addition are
independent.

The caller supplies resolved definition values, city and district facts, source
river direction result, portal connectivity and formation embark ability.
`Placement` can compute the zone-of-control input below. Missing optionals
mean absent definitions or entities. Unresolved queries must be resolved before
calling. The float profile assumes ordinary masked Linux x86-64 floating-point
exceptions, round-to-nearest and subnormal support.

## Accounting

`Simulation::Movement::Player` owns unit and formation maps keyed by stable IDs. The reporter
is synchronous. It receives local IDs and event values, and can change state
during delivery. A subscriber failure interrupts the operation after the writes
already completed. The supported scope keeps ownership, IDs, referenced objects
and traversed member lists stable except for the direct refresh case below.
A unit's current formation link can change.

| Original entry or family | RVA | Observed behavior |
|---|---|---|
| Plot GetMovementCost, Unit GetBaseMoves and GetMaxMoves | `2bc9510`, `2c27990`, `2c27180` | Compute whole points using domain and embarked rules, extra and diplomatic movement, and starting plot bonuses. A city directly returns its configured plot cost. Missing terrain returns INT_MAX on other plots. |
| Unit GetMovesRemaining, CanMove and HasMoved | `213cc90`, `2c27930`, `2c27b50` | Test raw points against zero or strictly below maximum. |
| GetMaxNumAttacks, HasAttacked, MovementDisabledThisTurn and GetMovementMovesRemaining | `2c27140`, `2c27970`, `2c27780`, `2c27740` | A zero base attack count becomes one before bonuses. An attack disables available movement unless the move-after-attacking count is positive. Stock COMBAT_MAX_NUM_ATTACKS is one in Base globalparameters.xml. |
| Formation GetBaseMoves, GetMaxMoves, GetMovesRemaining and CanMove | `293d130`, `293d160`, `213d320`, `293d100` | Base always passes -1 to the member reduction, even when called with a specific domain. Formation remaining points are cached. |
| Unit GetFormationMovesRemaining and GetFormationMaxMoves | `2c277a0`, `2c277d0` | An absent formation returns minus one in the corresponding units. |
| GetFormationsMoves specializations | `293e7f0`, `293e8d0`, `293eb30` | Take the larger of the minimum member value initialized to 9,001 points and best escort initialized to zero. |
| UpdateAttributes, SyncMovesRemaining | `293c830`, `293d400` | Recompute group attributes and usable movement. HasMoved stays set until explicitly cleared. A changed balance reports the group amount for each member. |
| ChangeMovesRemaining on unit and formation | `2c277f0`, `293cf50` | Add then clamp below zero. Each occurrence of a member receives the original delta and updates healing eligibility. Check exhaustion after synchronous unit reporting, then refresh its current formation. |
| SetHasMoved, SetHasMovedIntoZOC | `293d2c0`, `293cef0` | Clear member attention even on equal moved flags. ZOC assignment always emits a report. |
| FinishMoves on unit and formation | `2c27d40`, `293d350` | A unit needs nonzero movement and a formation. Finish sends both reports and refreshes the formation captured before delivery. |
| Manager RestoreMovement on unit and formation, Formation RestoreMovement | `26af6c0`, `26af7d0`, `293d190` | Restore members before resetting group flags. Unit healing eligibility reads the current owner level, activity and nonreligious health flag. A group's exact Q8 difference controls reporting while its integer part controls assignment. |
| Player IsBarbarian, SetEligibleToHeal, SetNeedsAttention | `2b31590`, `26b0c90`, `293e9c0` | The configuration level determines barbarian status. Healing and attention writes are direct. |

This component accepts resolved inputs for diplomacy, the current plot, owner
bonuses, combat strength, abilities and applicable definitions. Supply the
correct active rules and refreshed modifier inputs at each call. Unit-only
and formation-level queries operate on resolved IDs. The native attribute
refresh assumes all members resolve. Operations requiring it reject incomplete
lists before refresh. Pure member reductions and SetHasMoved skip missing
members. ID recycling, archive dirty tracking, gameplay subscribers and storage
in the game driver's snapshots are still open.

The direct checks also cover stored attacks (0x26b0d90), healing eligibility
(0x2bf5590) and the cached formation embark flag (0x2beefd0). Unit domain
at 0x1fe4f10 is independent of embarkation. Unit IsEmbarked at 0x2c12ca0
returns false during intercept even with the stored flag set. This applies
to placement, base and maximum movement, path initialization and formation
refresh. The domain reduction at 0x293e7f0 forwards the requested domain
to every resolved member. Its GetBaseMoves caller passes -1.

I checked the pinned XP2 refresh against the local
`c6-re/docs/linux-formation-upkeep.md` and `linux-unit-restore-movement.md`
notes. SyncMovesRemaining jumps to UpdateAttributes. Each report in the
final loop rereads the current balance and member end. The direct test
appends a valid member without reallocating during that loop. Keep member
lists stable in the surrounding movement operations. The native aggregation
dereferences every member lookup and requires complete member data.

## Path validation and movement preview

The starting points were `c6-re/docs/linux-formation-path-callbacks.md` and
`c6-re/docs/linux-pathfinder-search.md`. I checked the XP2 instruction branches
against the targets in `target/inventory/edges.tsv`. The formation path setup
at `0x2945f40` installs PathValid at `0x2946169`. See the
[function records](functions/path_valid.tsv) for corresponding direct tests.

| Linux XP2 function | RVA | Reconstructed behavior |
|---|---|---|
| MoveOptionsToPlacementValidateOptions | `0x29455b0` | Map request bits 2, 4, 5 and 13 to bits 3, 0, 1 and 7. |
| PathDest | `0x2946400` | Compare both coordinates without wrapping. |
| PathDestValid | `0x2946440` | Accept absent formation or a nonvisible target under flag 0x4000. Otherwise placement must return exactly one. |
| IsValidLocation (formation) | `0x2c43140` | Visit members in order, skipping missing units and retaining duplicates. Return the first status other than one unchanged. Empty and all-missing formations succeed. |
| PathHeuristic | `0x2948fc0` | Multiply wrapped distance by 1000 for negative edge cost, otherwise the smaller of its integer part and 1000. |
| PathNodeInitializeCache | `0x2949230` | Initialize once. Subtract one friendly at the formation location before truncating to 16 bits. Resolve enemies and feature restrictions only when visible. Only the first movement rule counts. With no rule, either matching axis exempts a dangerous feature. |
| CalculateMovementPoints | `0x2945790` | Memoize the last pair by node identity. Start on turn one. At renewal use actual source water when slowed. Otherwise use destination water if either end is revealed, else remembered source water. A revealed edge adds the parent's exit after movement rules. Hidden travel uses that exit alone or one whole point if zero. |
| PathAdd | `0x2945c40` | Except for event five, calculate and copy remaining points, turn and exit. Parent linking belongs to search. |
| PathValid | `0x2946a80` | Initialize the cache and calculate the preview even for the start node and rejected steps. Check destination and turn stops, including stops forced by enemy obstruction. A full friendly destination can set abort. Continue through shore, attack, territory, bribe, influence and border checks in that order. |

An overspent edge clears both remaining points and exit. If still on the
parent turn, advance a turn and retain cost, except when leaving the formation
origin under request flag 0x100. In that exception or after renewal, clip to
positive available points, falling back to one point if both amounts are
nonpositive. This request bit is independent of the node's reveal bit.

For direct PathSearch callback tests, supply canonical
on-map node coordinates, stable node addresses and an acyclic chain of populated
ancestors. The proposed parent can differ from the child's existing link.
PathQueries supplies stable world facts for the selected formation and layer.
Placement uses the given options, null optional arguments and an unlimited
bound. Shore queries assume the native true argument. The renewal and ordinary
ZOC queries correspond to `0x2949060` and `0x2949740` with the formation's
final destination exception. The occupant callback groups read-only city,
district and visible enemy facts. The feature callback returns the first
movement rule if present. Missing reached callbacks throw.

The formation placement traversal follows `c6-re/docs/linux-shore-placement.md`
and the XP2 call at `0x29464d5`. Supply the owner's unit map and bind
`PathQueries::placement` to `Formation::IsValidLocation` for that formation.
`Placement::Validator()` supplies the unit overload at `0x2c424c0`. Each call receives a
fresh filter copy and the same output pointer. Earlier writes survive rejection.

Direct tests check the path functions against static evidence, including
state after rejection, memo reuse, hidden movement, wrapped attack adjacency
and independent influence queries. The functions make no direct RNG draws.

## Zone of control

The Linux notes `linux-movement-cost.md` and `linux-movement-cost-native-review.md`
identify the direct and cached queries and the requested destination argument.
The XP2 call sites at `0x2945a20`, `0x29491a0` and `0x294880a` distinguish
renewal, ordinary movement and the current-plot check. Bind a stable
`PathSearch` through `Placement::BindPath(search)`, or bind both preview and
orders with `MoveServices::BindPlacement`. The overload taking only
`PathQueries` leaves zone-of-control callbacks to its caller.

* Direct `IsSlowedByZOC` at `0x2949740` first checks immunity. It uses the
  formation's current domain, the first resolved member's religion and
  the first member ID's layer at the formation location. That location
  can differ from the proposed edge's source. Supply `unit_layer` for a
  live container lookup or keep the resolved `Placement::layer` current.
  The renewal overload at `0x2949060` uses the owner, domain, religion,
  layer and immunity saved by `PathInitialize`. Both read the formation's
  current friendly count at the step without subtracting the mover.
  Keep `Placement::plot_unit_limit` consistent with the global limit used
  for the operation and search. Both checks compare it as unsigned.
* `IsInEnemyZOC` at `0x2becf40` runs the improvement visitor at `0x2beebe0`
  on the center and radius-one neighbors. An intact enemy improvement
  controls immediately when its definition has a positive integer property
  at `0x7d27db83` for the center or `0x8634aa0f` for a neighbor. Supply the
  improvement owner separately from plot ownership.
* Scan six directions in order. A defensible district on an enemy-owned
  plot controls before river or visibility checks. Otherwise the neighbor's
  river mask in the opposite direction blocks units unless it is a city.
  Skip missing, own, dead, delayed-death and different-domain units.
  Layer 3 requires another religion and skips war and exertion checks.
  Other layers require war and an unembarked unit with the exertion flag.
  Visibility includes the hidden layer and definition's owner-only check.
* A qualifying district or visible unit on the requested destination
  cancels even earlier unit or district control if the step has room.
  A full step disables that exception. The current-plot query after
  placement supplies no exception.

Supply `dead`, `delayed_death` and `zoc` from unit health, operations and
the stored exertion flag. Occupancy supplies ordered, resolved pointers for
the requested layer. Missing IDs use null, so their owner lookup is skipped.
Keep map coordinates canonical and all read-only views stable. The direct
and queued tests use synthetic inputs. The archived cost capture supplies
the result and cannot verify the spatial calculation. These checks draw
no gameplay randomness.

## Unit placement, stacking and shores

`GameCore::Rules::Players::Shared::Instance` binds one map, formation, owner unit map and movement
layer. Use `BindPath` on a finder's queries or
[`MoveServices::BindPlacement`](skip_turn.md) to install the same rules
for both search and execution. These bindings borrow the rules object.
Keep the referenced objects alive and rebind for a different formation or
layer. Keep each plot's location, owner, terrain, city domain mask, city
owner and resolved district consistent with the map. Supply the ordered
occupants at a location and layer, with null pointers for missing units.
A unit's coordinates alone do not determine membership. The caller
maintains the list when placement removes and adds units.

The evidence starts with the local c6-re notes `linux-unit-placement.md`,
`linux-shore-placement.md`, `linux-shore-defender.md`,
`linux-shore-unit-decision.md`, `linux-placement-blocked-entry.md`,
`linux-placement-foreign-entry.md`, `linux-placement-unit-embark.md` and
`linux-adjacent-shore-legality.md`. I checked the pinned Linux module and
inventory call edges, including the general options beyond shore flags
1 and 129. The [function records](functions/units.tsv) map entries to tests.

* `Unit::GetInvalidTerrains` at `0x2c27ba0` returns a separate list of set
  terrain indices, from lowest to highest. Placement reads individual
  bits of that same mask. `Validate` and `ValidateRange` at `0x2c42d50`
  and `0x2c42d60` simply return placement result 1, even for a null unit.
  See the [overstacking scan](unit_lifetime.md#overstacking-scan).
* Unit placement at `0x2c424c0` accumulates impassability, invalid terrain,
  domain and spy restrictions. A naval unit can use a land city with a
  matching domain mask or option 0x80. Land units on water need individual
  embark capability or a matching city domain. The city mask uses the
  runtime domain enum and the lookup table at `0x2f6b180`.
* Only a still-valid foreign destination checks its owner's unit-type
  block. The defender query at `0x2c426a7` and a supplied custom filter
  still run after earlier rejection. Option 8 changes defender flags from
  0x108 to 0x109, restricting that query to enemies. Option 1 allows a
  defender, except when both units are embarked. The filter returns true
  to reject. Success writes the plot coordinate when requested.
* A remaining foreign check excludes spies and traders. At peace, options
  1 and 2 together bypass the border and district checks. Otherwise test
  foreign entry, the mover's directed open-border count, alliances and the
  destination owner's enforcement. Even with permission, positive Q8
  district defense rejects. At war a defensible district rejects stronger
  ranged or bombard attacks, option 0x40 and combat units without option
  1. Entering this branch also reaches the barbarian clan and bribe tests
  after a district or border rejection.
* Option 0x10 permits alternate lookup on failure. Option 0x20 forces
  lookup without testing the primary plot. Both pass range 10 for INT_MAX
  and skip the origin. A found alternate returns 2 only when it can write
  an output coordinate. Unit placement and bound movement share the search
  at `0x2c42d70`. Each delta gets a fresh filter copy and a legality check
  with option 0x40 before testing the owner's exploration and layer occupancy.
  Same-area distance beats triple distance across areas, with earlier ties
  retained. Naval searches starting on land use the closest water's area
  when available. Native plot results borrow the map's persistent plot views.
  Standalone grants use resolved terrain, reveal and area queries where the
  map or visibility manager is absent. Detached movement supplies its own
  alternate search.
* The formation count at `0x2c433f0` takes the maximum across live members.
  The unit count at `0x2c432a0` includes duplicate occupants and evaluates
  delayed-death candidates. Same-owner units need compatible domain and
  formation-class hashes. Other peaceful units need no class match.
  Traders, spies and religious rivals are excluded. War, ordinary alliance
  and permanent alliance use separate reverse-triangular vectors. Team -1
  does not join different owners.
* Best defender at `0x28c9e70` uses the attacker's layer, or zero with
  no attacker. It skips delayed death, applies owner, combat and visibility
  gates, admits priority religious or bypass targets, then compares signed
  melee strength with earlier ties retained. Flag 0x100 bypasses plot and
  hidden visibility but still requires valid coordinates and an eligible
  definition when the player has visibility state. Path obstruction uses
  a separate list at `0x2c434b0`. A war enemy suppresses the rivalry check
  even if the enemy is a civilian that does not obstruct. The editable
  list overload at `0x2c435a0` also clears its output before checking
  player validity and keeps repeated visible entries. The player overloads
  at `0x2c43730` and `0x2c43870` test only war enemies. The latter clears
  its optional obstruction flag even when the visible list is empty.
* Shore legality at `0x2bedd70` and `0x2bedeb0` checks cached formation
  capability, source neighbors, directional cliffs with city and escort
  exceptions, then formation placement. Embark grants check the current
  player before a different valid original owner, with barbarian veto,
  global unlock, per-type passes, then ordered technology and civic grants.
  Use `Placement::CanEmbark(unit)` to refresh each `unit.can_embark`
  before updating formation attributes and movement budgets.

Supply initialized player slots, collection indices, definition hashes,
resolved combat strengths, religion, visibility layers, current technology
and civic acquisition queries, and detached clan or search callbacks. The combat and district reads assume stable resolved values.
The cost interface still needs directed edge facts, including the city
domain answer for the formation. Map import and recycled ID resolution
remain external. [Unit placement](skip_turn.md) uses live or supplied
visibility and map membership.
Direct placement tests and the integrated paths use synthetic inputs.
No original legality queries were replayed. None of these functions
draws randomness directly. Supplied callees may have effects.

## Two-layer formation search

`GameCore::Formation::Movement` starts with capacity for one finder. The options
initializer at `0x29475d0` only applies a nonzero setting. The explicit setter
clamps to at least one. Map initialization at `0x2945f40` trims the pool
first, removes incompatible dimensions, updates wrap flags and requests a
reset on retained finders. It then fills missing slots and clears both
scratch pointers on every finder. Each new finder receives the
formation callbacks. XP2 installs a null heuristic at `0x294613b`. Pool-created
finders therefore search without it. A standalone `TwoLayer` retains the
optional heuristic for direct callback work. Use a finder from the
initialized pool in `MoveServices::finder` and rebind after map changes.

`GameCore::Pathfinder::TwoLayer` owns a normal and a partial node per plot. Give it the
grid once, supply the host execution state, and bind `path.queries` to the
formation, its owner, location layer and destination. Call `GeneratePath`
with the formation's current location. Keep the grid, members, map and
portal exit lists stable while searching. Read `last_node` before the next
generation. A rejected request can leave the previous chain intact.

I checked the XP2 instructions and call targets against the local inventory,
starting with the two Linux path notes cited above. The
[function records](functions/units.tsv) list individual tests and limits.

* The host gate at `0x2a54220` refuses a null formation or an application
  thread query while the core executes. The standalone caller supplies
  these two facts. Direct orders borrow a bound finder. Allocation details
  and checksum logging are excluded. This code draws no random numbers.
* `PathInitialize` at `0x2947210` rebuilds the movement memo, member
  predicates and domain for every request. The minimum of member maxima
  starts at zero. The five domain minima start at INT_MAX. Escort bonuses
  do not replace these reductions. The caller supplies owner, tribe,
  human status, unit limit, automation, visibility and layer lookup.
  Religion comes from the owner unit map. Each domain scan at
  `0x293cd80` requires resolvable IDs up to its first match. The later
  reduction skips missing members. With no matching domain and no
  embarked member, the previous domain survives.
* A direct finder request may specify a separate `PathFormation::location`.
  The search caches the formation location and the map lookup of its
  final destination. Zone-of-control checks use that resolved plot,
  including wrapping or an absent plot. The destination predicate still
  compares raw coordinates. Bind `PathQueries::player_visibility` to
  borrow the owner's live visibility instance for this search, or supply
  the three individual visibility queries.
* In `0x2a50940` reuse requires a matching start and flags with no forced
  reset. The destination may change. Initialization precedes origin
  validation. Fresh searches clear the old lists, invalidate normal-node
  caches, seed the origin and then test destination placement. A reused
  closed destination can succeed immediately. Other requests run
  `Step` at `0x2a50d70` until success, abort or exhaustion.
* Each step closes the head and expands its six axial neighbors, ranging
  the row before converting back to offset X. Ordered portal exits follow
  unless the formation includes a naval unit. An abort stops expansion.
  Even the destination expands children before the success test.
* `PathCost` at `0x2946520` scores movement at 1000 times its Q8 amount.
  Exhaustion adds four points. On revealed stops, shore prohibitions, a
  full plot and automated mountain or canyon stops each add one million
  when applicable. Non-owner stops add three. Exploration scores hills
  and hidden neighbors. Automated land travel on revealed water adds 1000.
  The final bias is two for revealed or exploration steps and three
  otherwise. Only the movement preview affects the remaining budget.
  Score arithmetic wraps, while accumulation into known and total costs
  saturates at signed 32-bit bounds.
* `AddToOpen` at `0x2a517c0` compares total then known cost. Equal keys
  insert before existing ties when scanning from the head and after them
  from the tail. The nearer end uses binary32 absolute differences and
  ties favor the head. `UpdateOpenNode` moves a reduced cost backward
  only past strictly greater totals. `PathNodeAdd` at `0x29455e0` may
  enqueue a stop at the same location with zero remaining, the same
  total and an increased known cost. Its parent skips the normal node.
* `LinkChild` at `0x2a51150` retains even non-improving valid links.
  Improving a closed node propagates cost and movement through its
  retained children using a unique LIFO stack. Both coordinates truncate
  to eight bits and resolve to the normal layer during propagation.

A supplied `PathCallbacks` object selects the generic search. Trade and
synthetic delegates use this path. Empty callbacks permit the destination
and each edge, charge one point and never identify a destination during
expansion. The defaults follow the XP2 dispatchers at `0x2a52340`,
`0x2a52510` and `0x294ae00`. The root receives the node event, validation
and addition in that order. Their return values cannot reject the root.
The optional cleanup runs on rejection, exhaustion and success, including
a reused closed node.

Synthetic checks exercise tied and cheaper alternatives,
rejected stops, portal order, early stops before expensive steps, reuse
and propagation. The [archived adjacent move](skip_turn.md) checks final
effects only. A same-phase native comparison of the selected chain and
search order remains open.

## Finder state and reachable plots

The [pathfinder records](functions/pathfinder.tsv) cover the individual
delegate slots, cache reads and bounded search. The evidence starts with
the two Linux search notes above. I checked the pinned module's call sites,
including the changed delegates in the plots-only traversal at
`0x294a2a0` and their restoration at `0x294a482`.

* `InitializationParameters` starts with empty delegates, null data and
  either zero or map dimensions. `InitializeInstance` copies the slots and
  data, sets both coordinate pairs to (-1, -1), clears request flags,
  abort and forced reset, and constructs normal nodes column by column.
  `TwoLayer::Initialize` adds independent partial nodes. Reinitialization
  invalidates borrowed nodes and the preview that references them. External
  scratch pointers survive until the pool or caller resets them. Storage
  uses C++ containers and excludes aligned allocation and log output.
* Each setter returns the previous callback. An empty integer or Q8
  dispatcher returns 256 raw. The integer dispatcher converts its result
  to Q8 before the positive edge test. Destination predicates accept any
  nonzero integer. The separate destination validator admits an empty
  slot. The list callback always receives a null parent, including when
  closing a node with a populated parent link.
* `GetScratchBuffer` exposes the finder's live `PathSearch` for formation
  callbacks. It shares the five base-move values across preview and
  renewal. Final destination uses optional map coordinates. The cached
  visibility pointer borrows its instance. `GetPathEndTurnPlot` follows
  the result chain back to the nearest turn-one node. A parentless last
  node resolves immediately regardless of turn.
* `AcquirePathFinder` retries the initialized pool from the first slot,
  using a recursive mutex for each finder. Pair acquisition with
  `ReleaseLock` on the same thread. Keep the pool and world queries stable
  until release. Calling it before pool initialization throws instead of
  spinning on an empty array.

`Movement::BreadthFirstSearch` takes a live formation, its current location,
a `PlotsOnly` result and an external one- or two-turn budget. Other budgets
return before acquisition. The request adds 0x800 and, for an unmoved
formation, 0x100. The optional full-movement initializer replaces the
starting Q8 balance with the whole formation maximum converted to Q8.
The search uses an invalid destination and expands to exhaustion. It
restores the saved callbacks, clears the heuristic and the first scratch
pointer, and releases its finder. The caller chooses any subsequent order.

Bind the ordinary `PathQueries` and each pool finder's `reach` queries
for the active formation. Supply plot lookup, district definition hit
points, the layer-zero unit predicate, ordered occupants for the cached
layer and source ZOC without a destination exception. Include unresolved
IDs with their owner and a null unit pointer. The live placement method
`IsSlowedByZOC(formation_location, source, {})` supplies this ZOC check.

The bounded validator at `0x2945160` computes the preview before rejecting
an obstructing parent. An enemy district with positive definition hit
points or an enemy combat unit consumes the remaining balance and clears
the exit charge. The forced stop still checks intermediate source control
but can pass it. Flag 0x200 skips the unit list and source control check.
The turn and final-turn movement bounds run before ordinary path validity.
When a node closes, visible stops require a valid location, passable
terrain and a compatible first occupant if the cached friendly count is
nonzero. Hidden stops still run placement. Nonzero placement permits
reporting. The output retains unique coordinates in encounter order and
can exclude exactly zero remaining movement. It ignores combat reports.

These new checks use synthetic worlds. The archive below covers movement
costs and restoration only. Native comparisons of reachable-plot ordering,
callback replacement and end-turn selection remain open. The search makes
no direct gameplay RNG draws.

## Verification

With checks enabled, run the direct C++ suite and then the archived comparison.

```sh
cargo nextest run --locked movement
C6_RE_DIR=/home/phulin/c6-re cargo nextest run --locked --run-ignored only --success-output immediate captured_movement
```

The reader in `tests/movement.py` verifies SHA-256 before reading either capture.
The first input is `artifacts/linux-movement-cost/native-expanded-cost-1/facts.jsonl`.
All 7,461 queries and 67,149 phase states matched, including both final-cost paths,
the mutable overload, adjacent and bridge results, and the four formation ignore
answers computed from member inputs. The archive supplies the crossing result,
budget and zone-of-control query answer. All steps are adjacent on an unwrapped
106 × 66 grid and flags are zero. Synthetic tests cover portal travel, wrapping,
forced selectors, unusual float inputs, overflow and callback ordering.

The second input is
`artifacts/linux-loaded-upkeep/native-consumer-38215/actual-restore-movement.jsonl`.
One single-member restore matched unit and formation balances, healing eligibility,
attacks, attention, HasMoved and the ZOC flag. This test feeds the captured
pre-call maximum through an equivalent unmodified base value. It checks the
restore transition only. Deriving that maximum, the complete attribute refresh,
report subscribers and further turns still need independent comparison.

The observed RNG bytes were unchanged in both captures. The scalar routines
make no direct random draws. The archives cover a limited set of streams and
the test reporter only records events. No live engine ran for this check.
