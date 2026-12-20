# Barbarian and Free Cities activation

[Implementation](../src/GameCore/Barbarian/Manager.cpp) · [State and callbacks](../include/GameCore/Barbarian/Manager.hpp) · [Tests](../tests/GameCore/Barbarian/Manager.cpp) · [Native function records](functions/npc.tsv)

## Dispatch and evidence

The Linux XP2 before-inputs in `c6-re/artifacts/linux-campus-turn/natural-1/turn-npc.json` and `turn-npc63.json` show the City listener, then one NPC manager, then BehaviorTree. In these inputs player 62 has Free Cities, player 63 has Barbarian and both managers use priority 4. The latter input has improvement 0, six desired camps and none yet placed. The files describe initial configuration only.

The pinned Linux module in [HANDOFF](../HANDOFF.md) supplies control flow. The constructor stores at `0x282df8f` and `0x294def8` agree with the saved priorities. Symbol names, debug types, direct calls and PLT relocations identify the fields and callee boundaries. The priority loop at `0x201ea6d` passes the same first-activation flag to all listeners in registration order. It visits strategic, high, medium, low and default priorities (4 through 0), restores 4 and reports event `0xa235ddf7`. The earlier off-turn loop waits once, then signals and waits up to 26 times. A false signal result still incurs the wait. After unlocking, unit controllers whose full IDs no longer resolve are cleared.

Bind a `GameCore::AI::Control::Manager` per player with ordered `listeners`. Initialized minor and barbarian controls pick up missing unit views from the live roster after the off-turn wait. Detached controls require supplied `units`. Homeland, Tactical and behavior trees share the player’s recycled controller list. Each allocation advances the generation in the high 16 bits. Lookup validates the full ID. Destruction releases units by full ID and removes by slot, so callers holding an old ID must first check ownership. Pass the gameplay `Random` and first-activation bit to `DoTurnActivate`. Configure only the NPC manager registered for that owner. Before postload, detached setups dispatch player activation after their supplied listeners. The control waits on the live global AI job queue. Game locks, timing and reporting use host hooks. Empty observer functions have no subscribers. Keep arrays stable during traversals. Supply ordinary definitions in collection order, valid indexes and a live `GameCore::Map::Improvement::Yields` map. Bind the live unit services below or supply callbacks that update the same roster and map. The host also binds promotion, AI and city operation effects outside this component.

Both managers return on repeat activation, priority mismatch or absent player. City loyalty and pressure already run through [cultural identity](identity.md), including `0x2875eb0`. Neither NPC activation calls that calculation again. The Free Cities threat test uses AI unit targets.

## Manager lifetime and event routing

The XP2 game component table registers `BarbarianManager` in slot 13. Resolve that factory with `GameCore::Barbarian::Manager::CreateComponent` and retrieve its instance with `Get` or `Edit`. Each game owns its table and registration index. The simulator uses ordinary allocations and omits archive change tracking. A tribe starts with empty containers and an invalid camp. The simulation supplies defaults for otherwise uninitialized scalars until `Initialize` runs. The two dynamic property accessors share the six optional fields used by clan operations.

The registered Free Cities manager receives the city-transfer snapshot
before the city changes hands. District combat queries the same manager
for the city's urban defenses. Each free city keeps the NPC player link
and transfers its build masks when the list grows. A tribe move transfers
its city lists, requests, technology list, bribes and per-player records.
The native weighted incitement list is copied, so both instances retain
their own targets. The property map models only the six clan fields above.

Call `Initialize` with a stable `NpcGame` before player initialization. Its `subscribe` callback receives a signal name and the manager whose method to bind. Return the corresponding disconnect operation. Keep receivers and borrowed services alive until teardown. The existing final argument to `InitializePlayer` can override signal registration in isolated tests. When using the native order, route each event once, accounting for existing direct connections such as [city transfers](city_transfer.md) and [clan conversion](tribe_conversion.md).

* Barbarian initialization attaches the manager to game services, links the configured clans manager and resets the conversion threshold and claim timer. Pass the shared `TribeConversion` through `NpcGame::conversion` to use its capability check and speed adjustment. Without that component, a configured `clans` pointer indicates active clans. Active clans register up to 13 game listeners. City placement requires bound conversion services and uses the shared city signal directly. Detached hosts can supply the remaining events through the adapter. The native logging setup has no simulated effect.
* Barbarian player setup assigns archive component type 68 with local ID zero, registers nine handlers, then appends the definition indices tagged `CLASS_ANTI_CAVALRY`. The registered game component reconnects to the live player signal and rebuilds the tagged defender list on reload. Detached startup retains the original append behavior. Reset disconnects the game handlers when the global game is available. It clears player handles without calling the old player when that player is uninitialized. Tribe cleanup removes the three trees in order, including invalid IDs. Manager reset retains desired camps and per-player raid timers, clears current and lifetime camp counts and removes the camp improvement binding. Uninitialization also disconnects clan signals before reset and invalidates the archive ID afterwards.
* Free Cities disconnects its six handles before each registration pass, even when the player is absent. It registers game transfer, improvement, building, district and combat listeners followed by the player location query. The activation listener belongs to separate scheduler wiring. Reset drops subscriptions and the player pointer while retaining city slots. Individual city reset removes the retaliation tree, rebuilds both eligibility lists at the loaded definition counts and preserves the index and location.

The registration and teardown orders come from the pinned XP2 call sites and relocated method pointers. The handle move at `0x2d520c0` overwrites its destination. The Free Cities list resets at `0x294d160` and `0x294d1a0` query the current definition counts. The manager and instance field identifications agree with the Linux debug types and the owner records in `c6-re/docs/linux-game-barbarian.md` and `linux-game-free-cities.md`. The synthetic lifecycle fixture connects conversion to the initialized game and verifies its threshold before subscriptions. No archived lifecycle transitions were available for comparison.

## Restoring NPC control

The [control stream](functions/control_stream.tsv) follows the participant arrays in a version 47 player. Supply `PlayerRecords::control_definitions`, a control attached to the live player and the active player context. Other participant components still use their own readers. XP2 stores the current priority, recycled controller slots with their generation and free list, two turn flags and typed contracts. A nonempty contract list needs the active global AI factory and matching definitions. The five factory payloads cover production requests, technology, civic, plot purchase and diplomatic action contracts.

Load the owners of controllers before beginning the next turn. Controller callbacks and destruction flags are transient. The [movement readers](functions/movement_stream.tsv) restore Homeland and Tactical callbacks using full controller IDs. The [behavior tree reader](functions/tree_stream.tsv) resolves saved control IDs against the same player before restoring actions, decisions and shared slots. Supply the live manager, initialized factory and definitions for configured NPC nodes. Unknown node payloads stop the read. The player postload hook restores trees, strategy and religious state before control reconstructs three lists at `0x201dde0`. It then calls each restored contract in vector order. In-progress requests with a required city reconnect their production signals once.

* Activation visits City, the matching Barbarian or Free Cities component, BehaviorTree, Planning, Diplomatic, Religious, Targets, GrandStrategic, Governors, Research, Economic, Espionage, Homeland, CultureAi, Military and Tactical. Every priority runs this list once. A city-state has no separate game component in this list.
* Polling visits Targets, City, BehaviorTree, Religious, Homeland and Tactical. All run on each retry.
* Homeland, Tactical and BehaviorTree receive priority completion in that order. Player deactivation remains separate.

Only attached receivers enter the caches. The [checkpoint check](../tests/npc_stream.py) restores control for players 36, 62 and 63 plus both NPC managers twice from each capture. It verifies serialized bytes, generation checks and replacement of listeners. Subsequent decisions use synthetic terrain and rosters. The living tribes advance once, and four Free Cities draw unit classes. These computed results do not establish native turn parity.

Stock `UNIT_SPY` is the only spy in gameplay catalog `c880adae…`. It disallows barbarians and carries only `CLASS_SPY`. The capacity change at `0x2af1f47` stores zero for nonmajors, the grant at `0x236d23d` skips them and training requires spare capacity at `0x28516f8`. Direct grants in the catalog belong to Catherine and the tier-two government building. The espionage callback expires capture memories at the standard horizon. Promotion and assignment for a supplied eligible spy remain pending.

Supply `PlayerRecords::tree_definitions` to restore the tree manager after Targets. Tree v5 restores the v17 trigger and v33 node payloads. A stale tree control ID leaves the current occupant of that slot alone. The [camp pantheon check](../tests/tree_stream.py) compares the archived 130-byte Control and 1,044-byte tree manager records from player 63. The two captures have identical component bytes. The fixture supplies player 0’s city `0x10000`, plot 457 and unit `0x10000` to resolve the saved trigger. It checks callback ownership and shared data on the six-node Barbarian Found City tree. A separate computed turn exercises notification delivery after reload.

Supply `PlayerRecords::movement_definitions`, both movement receivers on the player and an active definition repository. Load Control first. Homeland v1 restores its additional priority. Tactical v2 consumes the saved role and resolves `UNITTYPE_ZOMBIE` again. Both keep signed base priorities and the separately saved move order until activation. The stock catalog `c880adae…` has 36 allowed moves and no Zombie role. Its barbarian Homeland and Tactical lists start with Plunder Trader and Barbarian Rampage. The corresponding minor lists start with First Turn Settler and Support Formation. No policy runs while loading.

The movement readers register the existing player signals and control poll and finish callbacks. XP2 Read leaves the initialization flag unchanged. The simulator uses the receiver binding for cleanup, including fresh loads. Repeated reads replace the old subscriptions. Invalid IDs skip controller registration only for `UINT32_MAX`. A stale generation or a controller already owned by a different receiver fails the load.

Supply `PlayerRecords::city_ai_definitions` to restore the [city manager](functions/city_ai_stream.tsv) after planning. Its player needs a live roster, control manager and matching definition repository. The city roster loads first. City AI slots use the low 16 bits for storage, while each version 17 body carries both full city and AI IDs. The manager also restores the generation and free list used by the next allocation. When NPC strategy is bound, its postload step resolves the working contract and queued handles against the restored control manager before contract callbacks reconnect. The computed tests cover malformed records and a restored production choice without random draws.

Supply `PlayerRecords::strategic_definitions` and the player’s `grand_strategic_ai` to read the [strategic record](functions/strategic_stream.tsv) between Governors and Homeland. Version 12 restores the existing city planner, settlement jobs, victory state, unit efficiencies and yield boosts. Active definitions and the gameplay database supply the leader preferences and scenario commands. The v4 victory record uses normal yield hashes for both priority arrays. Loading clears unit readiness and restores the settlement callback. Player agenda replay precedes strategic postload, which applies active strategy priorities before reconnecting city contracts.

After postload, strategy has its own activation slot. CityManager retains start and off-turn dispatch when initialized. Otherwise a player with AI control uses one set of player signals across repeated strategic reads. [Strategic signals](functions/victory_strategies.tsv) also connect the player’s yield bonus and the game’s conversion, era and population channels once per owner. The yield callback returns zero. An owned city’s growth or decline subtracts twice the settlement decay amount per event. A world era change sets the nonhuman owner’s commemoration flag. First activation at priority four clears it without an order for NPCs, who receive no options.

When a major city loses the observing player’s favored religion, the player receives its full city ID through the AI unit event before initiation. The stock `c880adae…` database lists `TRIGGER_RELIGIOUS_CITY_CONVERTED` under `ReligiousVictoryBehaviors`. The [computed test](../tests/GameCore/AI/CityBuild.cpp) gives a minor an explicit synthetic trigger and verifies that one temporary tree receives the city ID. It does not establish a stock minor response.

The [archived check](../tests/strategic_stream.py) alternates the 1,544-byte and 30,264-byte player 63 records from the Linux international trade completion capture. It uses the original gameplay database to compare all serialized bytes over four consecutive reads and checks settlement jobs, unit scores and listener counts. The minor fixture separately checks roundtrip stability, malformed input, agenda effects and the loaded settlement callback without random draws.

## Scheduling and controller lifetime

Bind the player turn manager's `ai_control` and the world manager to share the gameplay stream. Standalone callers provide the stream through `gameplay`. BeginTurn clears the off-turn flag before querying the begin signal with priority −1. It marks controllers missing callbacks, removes all marked entries and releases the units that match their full IDs. An inactive update replaces the flag with the off-turn signal result and waits once unless the archived gate at +0xe0 is set. The host supplies that gate.

On an active AI update every listener at the current priority gets polled on each pass. Any false answer keeps that priority. Unanimous completion signals the priority and advances to the next lower one. Listeners must eventually finish. Each pass waits for jobs. Only priority −1 reports done. Final deactivation drains outstanding priorities without those waits, signals −1 and removes marked controllers. A switch from human to AI instead executes a nonfinal deactivation and a fresh activation with the first flag clear. The host supplies elapsed seconds for each deactivation. XP2 truncates each reading to milliseconds before adding it to the round total.

The controller lifetime, retry, human handoff and scheduler tests use synthetic signals and disassembly from the pinned module. They cover callback order and state transitions. Loaded NPC checks also cover city production, tree notifications and Free Cities threat responses.

## Barbarian manager

* Player initialization uses the final camp improvement in definition order and the initial count of living majors times the configured cap. The no-tribes agenda sets the desired count to zero. At game start supply region IDs in native container order.
* Acquisition uses the current living majors. The shared technology and civic threshold is `max(1, (n * percent + 50) / 100)`. Walk technology definitions first, then civics. Skip owned entries and set each sufficiently common or free entry through [research](research.md) and [culture](civics.md). Supply the graph, free flags, major views and research subscribers through the bindings.
* Camp sites use map order within each eligible region. The region or its area must exceed ten plots. Empty slots have score −1 in Q8. Reject owned, visible or unsuitable plots. Major cities closer than the configured distance block a camp. A human below handicap 3 can extend the human limit for all human cities. Existing camp improvements also block equality. Score accepted sites with the farthest major city distance in the search radius plus the nonnegative part of the sum of the two nearest tribe distances (−1 for each missing slot) and nearest nonnegative historical plot's distance. Every tribe slot participates. Keep all scores in signed Q8 and stably sort.
* The target scales by the fraction of land hidden from majors. A positive shortfall gives the first-placement percentage of the shortfall, rounded down, or one attempt after a camp has been placed. Among regions tied for the global best score, weight by the number of top sites and remove the drawn region's entire weight. Draw again for a site even if unique. In a multi-attempt pass recheck distance against every tribe slot, including any just created. Failure consumes the attempt. There is no fallback to a lower score.
* `set_improvement` models the builder. Mutate the plot and return whether the creation signal fired. The manager dispatches `OnImprovementCreated` synchronously in that case. Supply resolved visibility, lake, area, coastal and improvement eligibility data. Region jobs execute serially with the same read-only inputs. Notifications use each major's revealed state after the builder returns.
* Active clans use the current definition repository. Keep its tribe, terrain, feature and resource indices aligned with the manager and plot state. For each tribe in definition order XP2 probes for a free name, consuming a draw even if the map later rejects it. A coastal tribe requires coastal land and triples its weight there. Use the highest positive priority among passing sets, or one if the tribe has no sets. Every matching row must pass. A positive range searches unowned plots independently for each specified field. Other ranges inspect the center regardless of ownership. Inversion applies separately to each specified field.
* Weighted selection consumes one more draw, even for an empty list, which returns type zero. A successful selection draws the final name separately. The [builder check](../tests/GameCore/Barbarian/Instance.cpp) starts at seed 1 and reaches 3295386429 after two probes, a weighted draw and a name draw.
* Outside clans mode or on an invalid selection, the first qualifying tribe type wins. Pick an unused name, then one from dead slots excluding living names, then any name if reuse is allowed. Each successful pool selection draws once, even for a single name. A failed choice removes the improvement under a recursion guard. Success updates both counts and history, initializes a fresh slot and signals its creation. The manager visits all tribes after placement, including new ones, then calls the enabled clans manager.

A city sighting requires an `NpcUnit` bound to its live roster record. For an affiliated barbarian on a sighting of owned land, active clans add the owner as an incitement target before the scout and cooldown tests. A scout sighting an improvement or district at or after the allowed turn calls the tribe listener even if no owning city resolves. The next allowed turn adds the nonnegative difference between the maximum delay and the difficulty reduction. Supply the owner's handicap for this timer. Target queries return the first matching tribe in slot order.

## Live services and external orders

* Call `NpcPlayer::BindUnits` with a [unit lifetime manager](unit_lifetime.md) and a stable map of unit views for this owner. New views point to the shared roster. Keep the definition indexes aligned and maintain existing views and roster order through final cleanup. The layer-zero count blocks occupied sites. Failure after allocation requests delayed death. The Free Cities visitor stamps the live record after checking its location. Barbarian placement sets affiliation before validation.
* Initialize the [builder](builder.md) and point the game's `GetSignals().build` at it. Call `BindCamps` after player setup to replace the improvement creation listener and use live eligibility and optional visibility. The listener consumes the same game RNG as `CreateCamps`, inside the builder call. Reset detaches it. Keep all borrowed state alive until then. Supply area, lake, coast and region metadata. With no binding, the caller supplies eligibility, visibility and the builder result.
* `CreateSpecificTribe` takes a name index. `CreateTribeOfType` allows name reuse and draws even from a single name. Both accept a negative plot for an unplaced tribe. A missing nonnegative plot or an existing improvement rejects before any draw. The guarded builder runs before type-based name selection and the improvement remains on name failure. Explicit creation skips the automatic camp counts and history. `CreateTribeUnits` falls back to the camp when the requested plot is absent. A short result returns false and keeps the placed units. `SetNeededSpawns` replaces the ordered tag list for future activation.
* `GetTribeType` on the manager returns the stored name index, whereas the tribe method follows the definition link. `GetRampagingTribes` lists the stored IDs of dead tribes with a target. Raid score includes the independently resettable count of turns in hostile territory.
* Route [unit sight](unit_sight.md) through `UnitSawPlot`. The dispatch at `0x2c45f33` and subscription at `0x282d83a` both use the signal at offset `0x10c8`. The tribe ignores missing cities, nonmajor owners and further reports while a scouting controller is assigned. For an accepted sighting the bound builder resolves the live player and city. Supply stable camp plot views through `campPlots` for the lifetime of the scouting triggers. The tribe assigns the trigger before registering at priority 3 and recording the tree ID. Name settings override type settings. Human targets use their difficulty and other targets use 3. The unit receives its target before the city signal and report, even on allocation failure.
* A scouting notice resolves the city through the assigned tree before the temporary tree sweep. Supply the city through `notice_city` for other notices. A missing result has no effect. For a scouting notice bind `control` to the same ordered units as the NPC. It clears target players only on matching units without delayed death. XP2 relocations at `0x3b14900` and `0x3b14e30` identify the two follow-up operation requests. Thresholds, bribes and failed requests can defer the city to a later activation. A raid notice leaves its current raid handle intact and can therefore defer an attack. The caller can override either whole listener with `city_spotted` or `tree_notice`.
* `StartOperationWithCityTarget` resolves the requested city through the bound builder and uses the barbarian player's military component. Bind the player to its military, AI control and tree managers, supply operation definitions and evaluators, and configure the tree factory. The order sets the camp rally and enemy even if the named tree is absent. An existing tree receives the city, tribe index and difficulty, then takes the owner name `Tribe %d`. If the first start fails before off-turn analysis, the manager runs military evaluation, waits on the same global AI job queue and retries the explicit city order.

## Operation startup

[Military evaluation](functions/military_operations.tsv) submits active backup searches first, then the eligible war and ally groups in living player order and finally the unopposed definitions. Each group retains a slot per operation definition. The caller must wait for the global AI jobs before changing operations, rosters, target reports or lists. Bind the live game diplomacy, army observations, player statistics, map areas and regions. City raids also require a cached trade path from an owned city. Naval searches use the city queue's training service. The evaluator keeps the later candidate on a tie between Q8 scores. Emergency-qualified definitions, special mode target scripts, disaster selection and nuclear inventory access remain pending.

[Regional force analysis](functions/military_offturn.tsv) counts reports up to two turns old in primary regions. Queued units contribute to the owner's comparison strength. A rival counts toward the enemy peak and receives a war evaluation group even at peace. `NeedsMoreMilitary` requires an enemy lead above 20 or a neutral lead above 60. The city-state's signed defender shortage adjusts its combat preference after the threat cap.

`Military::AnalyzeDefenses` records cities and linked choke points. The pinned off-turn path submits operation evaluators only. No dispatch of `MilitaryDefense::Execute` was found there. City-state defender assignments come from `CityBuild::CalculateDefendersNeeded`, which skips combat units and surplus scouts already assigned to a controller.

After the job barrier, `Military::UpdateOps` assigns valid backup searches to their running operations. Among eligible self-starting definitions it chooses the highest priority, then the highest success odds, retaining the first exact tie. During a major war another major target must be at war with this player or flagged as a rival. Selection uses the previous type counts. Inactive operations are removed afterwards, so a full quota can delay replacement until the next pass. Each survivor refreshes its enemy reports and teams before the selected start rechecks the quota. A created tree receives the integer evaluator value in its trigger count and the owner name `Military Op`. The separate war refresh only updates active operations.

In the [SQL fixture](../tests/GameCore/Barbarian/Manager.cpp), the city-state selects `Attack Barb Camp` over a naval candidate with higher odds. Its 22-node `Simple Operation Attack` tree receives a trigger count of 150 and a priority-three controller. The check removes the controller before the next evaluation and verifies that the previous quota prevents immediate replacement. The stock barbarian orders and Free Cities raid require explicit starts. A direct Free Cities raid checks the SQL assault tree, controller lifetime and new enemy observations. The city-state check enters through the player turn manager. It calculates unit efficiencies before any army sightings, completes an empty policy analysis and checks inactive polling, job completion, operation startup at priority two and unchanged gameplay RNG. Later maintenance checks call the private update directly.

The [formation check](../tests/GameCore/Formation/Instance.cpp) uses the
15-node Naval Superiority tree from the [SQL fixture](../tests/CampAttackRules.hpp).
It supplies the stock team requirements and directly runs the single operation
evaluator and military update on a synthetic coast. At priority 2 the controller
recruits a Galley and leaves a Warrior idle. Without a visible opponent, Naval
Patrol moves the Galley one tile and leaves two movement points. A visible rival
four tiles away instead changes the target and rally point. Operation Move
spends all three points reaching adjacent water. Each case inserts one order
and checks formation position, occupancy, queue and unchanged gameplay RNG.
The [ranged checks](../tests/GameCore/Combat/Ranged.cpp) separately run Naval
Pillage against a ship and a district. These are computed cases without a live
engine comparison.

The military listener evaluates operations off turn and consumes them on first activation at its configured priority. It then attempts one upgrade with the largest positive efficiency gain among legal choices that purchase savings and the slush fund can cover. The [upgrade check](../tests/GameCore/Unit/Upgrade/Manager.cpp) exercises a live minor command with supplied efficiencies. Bind the roster's experience service and the same game's NameManager for veteran naming. After upgrades the listener visits all combat units in slot order, including units awaiting delayed death. Each unnamed veteran of level three or above draws a prefix and then a suffix from the gameplay stream when those parts exist. A missing suffix leaves the name empty and retains the prefix draw. Upgrades carry existing names. Stock emergency invitations are limited to living majors, and the target cannot start the emergency operation. Nonmajors skip the explorer assignment pass.

`Operation::Initialize` rejects humans before modifying the operation. The operation owns its copied definition, and each team borrows its matching row from that copy. Bind `external_targets` to the player's `Targets` component. Supply its target type collection when the global definitions repository is unavailable, and its diplomatic relations for orders without a specific enemy. Bind the knowledge component to the game and combat parameters. The game, rosters, definitions and parameters must outlive these observations.

For the [NPC knowledge turn](functions/knowledge_turn.tsv), initialize the knowledge base with its live player and bind the same map to the game and global context. Supply the game visibility manager and the target component's war relations. On first activation at priority 4, `Targets::DoTurnActivate` ages army and city reports, drops stale visible or revealed locations, updates yield statistics, scores remembered trade routes and counts hostile major units before scanning for new observations. Camp reports do not age in this pass. Barbarians use remembered camp locations as operation origins and city-states use their cities.

At startup, the global AI samples plots around each living non-barbarian player's starting location. A newly founded NPC city ranks yields against those samples until its owner knows at least as many cities as there were starting players in the sample. It then uses the owner's city statistics. The [founding checks](functions/knowledge_turn.tsv) cover the threshold, fractional rates and the difference between nearby and full plot potential.

Off-turn city builds cache revealed trade paths through the active upkeep trade manager. Route scoring reads district yields and modifiers, then applies definition weights and strategic bonuses. The [city observation scan](functions/city_observations.tsv) records visible wonders on plots without a district. Keep plot yields and the owning city's building slots synchronized. Completion clears construction progress. The city retains both flags through aging until an ownership change invalidates the observation.

The [city-state economic listener](functions/economic_spending.tsv) recruits idle traders and queues the highest-ranked legal route. Bind the trade operation registry and city roster to the same game's signals. A route start increments the origin city's AI count. Expiry and cancellation decrement it. For archive restore, load the [city AI trade field](functions/knowledge_turn.tsv) and graph edges independently. The field contains both counters, connected cities and failed path IDs. Rebinding the city preserves the saved values. The [city AI stream](functions/city_ai_stream.tsv) also restores this field during a player load.

`CollectTargets` clears the prior list, scans map plots in index order, then appends unseen enemies from the previous turn. It promotes civilian escorts before checking threats near barbarian camps or city-state and allied districts. Bind the target definitions, map areas, player influence, district strength, unit roster and active upkeep services for the scan. The defender search covers enemies at war on layer zero. With a bound strategic AI, collection rebuilds the tertiary region list from visible and revealed plots before adding unseen enemies. This includes visible plots excluded by the release turn. Native signal hookup remains pending.

The regional exploration query scans unrevealed plots in map order. It requires an empty layer zero and successful placement validation. It returns a map-owned view that remains valid until plot storage is reset or resized. Explore Land uses this query on its first pass.

[Enemy refresh](functions/operation_initialization.tsv) uses observations within three tiles. Armies include sightings up to two turns old. Unit counts merge by type across eligible opponents. Each nearby city contributes its highest outer defense or garrison strength reduced by ten, with a floor of zero. For a specified major or an unspecified enemy, the first defended city can also add the difference between its owner's maximum trained melee strength and the specified enemy's observed army strength. The latter is zero for an unspecified enemy.

[Operation teams](functions/operation_teams.tsv) keep saved unit lists and their locations in matching slots. Call `AddUnitList` before reading a saved list. It reserves slot zero for out-of-range requests. Releasing a unit clears its controller and the bound view. XP2 removes the ID from a copy of each team, so live membership changes on a subsequent controlled update. Camp and enemy district operations finish when the target location disappears from the corresponding knowledge list.

The [computed checks](../tests/GameCore/AI/Operation/Operation.cpp) exercise a city order with no teams, controller registration, a missing tree, trigger fields, supplied army and city observations, and forced backup switching. They check gameplay RNG consumption. Conditional team creation, parts of target validation and the team update callees remain pending. The probe `python3 -B tools/operation_initialization.py` checks native callers, DWARF owners, GNU listings and emitted C++ lifetime and call order. These checks do not establish live XP2 parity.

For [planner movement](functions/planner_movement.tsv), bind placement to
the unit owner's roster and formation before initialization. Bind the search
to the same map's movement pool and the owner's visibility. The planner
collects reachable plots for one or two turns and records up to six unique
attack positions per target in arrival order. Damage simulation remains separate.
The [formation checks](../tests/GameCore/AI/Operation/OperationTeam.cpp)
supply reachable positions to test escort selection. The [command checks](../tests/GameCore/Formation/Instance.cpp)
exercise formation execution separately.

## Homeland orders

For [Homeland dispatch](functions/homeland.tsv), load the matching leader and allowed move definitions, gameplay database and active game context before initializing GlobalAi. Initialize the NPC's control manager, then call `Homeland::Initialize(&player)` once with that control bound to the player. Keep Homeland and the player at stable addresses. The controller runs at priority zero. Activation, polling and completion use the existing AI control signals. Call `Uninitialize` before releasing the roster. The direct `bindTurn` helper takes an existing controller ID and one resolved priority per allowed move.

The first leader marked as barbarian supplies the personality even before participation. The cached index resets during global AI initialization. Base `leaders.xml` links LEADER_BARBARIAN to TRAIT_LEADER_BARBARIAN. In `tactics.xml`, Default Barbarian HL lists Plunder Trader, Move to Safety, Explore Land and End Turn in that order. Their default zero values use favored item row IDs at 0x20fffb0. The formation fixture first enables Explore Land alone to check a deferred MoveTo and release of control. A second dispatch enables all four items and checks movement onto two active routes and their plunder. Hotseat still needs tactical turns, player targets, influence, movement and trade services before enabling the full list.

Supply the player's control manager, signals, targets, influence map, formation operations and roster. The dispatcher reads `Targets::GetReleaseTurn` and processes enabled moves in ascending priority order, keeping the input order for ties. Negative priorities disable moves.

Plunder Trader scans the collected targets in order. Supply an active upkeep trade manager backed by the live unit rosters and register the XP2 plunder handler against the same routes. Run the unit planners before dispatch. Each unit pursues its first trader reachable in one turn, even if movement would exhaust the unit. The command checks eligibility at the actual location after the movement request. Deferred movement still marks the unit processed.

Explore Land resolves the unit's live planner, formation and placement rules for a one-turn search. Bind the current context to the same map as the player and supply visibility, unit sight, terrain, climate and strategic regions. Keep the movement plots and finder pool alive through dispatch. The first pass can fall back to an unrevealed area or region destination. Up to three passes share reservations. MoveTo requests use flags `0x42` before release and `0x40` from the release turn onward. Explorers remain available for subsequent moves.

Move to Safety reserves retreat destinations within the batch. A barbarian with no destination attempts to fortify. End Turn queues SkipTurn for remaining eligible units. Operations run before commands, and deferred requests retain their parameters until the queue releases them. The [formation checks](../tests/GameCore/Formation/Instance.cpp) exercise all four barbarian move types and the minor civilization promotion path. Additional move handlers remain pending.

## Tribe turns

A living tribe with valid coordinates sums local unowned food including its camp and clamps the result to one. In clans mode the roll must **exceed** the conversion parameter. The increment is the truncated single-precision natural log of points with a minimum of one. Expiring bribes signal in player order. The [conversion manager](tribe_conversion.md) can supply unique unit training, claim selection and city-state conversion.

When the theft timer expires, walk the game technology list in order. Skip missing, repeatable and barbarian-owned technologies. Each living major that owns or has boosted the technology contributes one, doubled for critical technologies. A positive pool draws once from the gameplay stream even for one option. An empty pool skips both the selection and cooldown draws. A tribe can select a technology it already stole. That suppresses the ownership change and signal, while the speed-scaled cooldown still draws jitter.

Bind the [tribe lifecycle](tribe_lifecycle.md) before manager initialization to connect theft, claim, conversion and turn end to the shared game signals. The first three listeners send IDs to the clan log. At turn end, living tribes raided that turn expel foreign units from occupied camps and attempt to create a defender. The layer-zero count gates the operation. Expulsion itself visits every layer.

A due military spawn consumes the first requested tag even on failure. Otherwise try required melee, ranged, siege and support, stopping on success. Only melee and ranged increase the standard count. Below its cap, the fallback draws against the ranged percentage. Other turns advance the missing scout timer and attempt a replacement every fifth eligible turn. Unit selection maximizes combat with the first definition winning ties. Exact bonus unit names bypass eligibility. Barbarian placement validates an off-map unit with flags 16 and mode 2, then sets the resulting location with flags 1 and 0 before signaling creation. Invalid placements destroy the temporary unit and continue.

After stale tree cleanup and boldness growth, a pending city attack takes precedence over raiding. A missing target or successful operation pops the last entry. Failed starts retain it. The host supplies operation hashes, target lookup, operation creation, tree lookup and trigger assignment. Operations keep the camp rally point. Only attacks set the enemy explicitly. A started operation can have no matching tree and still signal success.

## Barbarian recruitment and spawn rate

Configured trees use the behavior tree manager's live barbarian manager and
starting grants. Supply the same ordered roster to AI control, including
movement links, unit definitions and player signals. Bind attack force
references on each name and type in definition order. The first match on
raid status and target difficulty wins, searching names before types.
A negative or absent spawn rate restores the default interval. Nonnegative
rates allow the matching force to override the node before speed scaling.

Recruitment checks unclaimed units, then sorted offers from other controllers.
A failed first pass retains the missing tags even if the second pass also
fails. With no controlled units, the tribe receives those tags in melee,
ranged, siege and support order. With controlled units, the node succeeds
and leaves prior spawn requests intact. When the player's military component
resolves the tree's operation ID, the node assigns units to team zero in
controller order. The caller still supplies the operation and its teams.

Assignment rejects a missing tree controller or an out-of-range team.
For team zero, a unit already on any team succeeds without changing its
controller. Other successful assignments set the tree controller before
adding the ID to the selected team's member and new-member lists. Emergency
readiness also accepts a team with a unit fewer than four tiles from its
target. It uses the player's active roster and the game map.

The [tree checks](../tests/GameCore/AI/BehaviorTree/BehaviorTree.cpp) cover
operation lookup, controller offers, team assignment and a subsequent due
spawn attempt. The [team checks](../tests/GameCore/AI/Operation/Operation.cpp)
exercise duplicate IDs, wrapped distance and tree cleanup. Run
`python3 -B tools/operation_team_lifetimes.py` to compare member operations
and caller probes with XP2 assembly and DWARF. These are computed checks.
No live or archived turn comparison was made.

## Free Cities

In the camp scenario with a unit catalog, Free Cities and barbarians each
own a target list and influence map. They share terrain, district strength
and the scenario war table. Free Cities checks the preceding list for
repair spawns before the priority-four observation pass. At priority two
each Free Cities city reads the updated army knowledge and its original
owner’s trained melee strength. An active operation against the opponent
within five hexes suppresses the threat while the garrison is undamaged.
The scenario binds an empty Free Cities military roster for this lookup.
It does not schedule Free Cities military operations. The computed
`freeCityTargets` check also installs an operation and removes its
controller to check both outcomes without further gameplay draws.

Pass the old city's owner, location, urban defenses and build eligibility to `OnCityTransferred` before ownership changes. Each newly free city appends a slot. Trait-specific trainable units unlock their ordinary replacements. Positive eligible wall definitions are retained. The city attempts two initial melee units within radius three. Leaving Free Cities control marks matching slots dead, destroys their units after gathering pointers and removes retaliation trees. The actual transfer, original build queries and event routing belong to the caller.

For pillage callbacks, point `NpcGame::occupants` at the shared `StartingGrants::occupants`. Use the current yield map with matching owner, city ID and center data. Improvement and district callbacks take the last unit owner on layer zero of the affected plot. A building uses the city center and ignores repairs. Combat supplies a defending district and attacker and defender player IDs. The live player binds all four game signals in `InitializeSignals`. Detached hosts can supply the same events through `NpcGame::subscribe`. The first living slot at the affected city's center tries to start `Free Cities Raid`. Indexed location queries can still return a dead slot's coordinates. Coordinate queries require a valid location and a living slot.

Retaliation requires an attached military AI, an evaluated operation list and the owner's tree manager. The raid takes the attacker's first city in recycled slot order, or invalid coordinates if there are no cities. It uses the hash overload with invalid starts allowed. The Free City becomes the rally point and the operation's enemy remains unset. Only a resolved tree records the target and tree ID. When the tree disappears the next activation clears only the ID, so that target still blocks another raid until the city resets.

The [formation check](../tests/GameCore/Formation/Instance.cpp) emits a district combat result, recruits two warriors through the stock `Free Cities Assault` tree and moves a warrior to the rally point. The [manager checks](../tests/GameCore/Barbarian/Manager.cpp) exercise all four event handlers, operation rejection, missing trees and retirement. These checks use synthetic inputs.

Every fifth active turn the city counts its units without AI controllers. Six units with nonpositive build charges defer the spawn without resetting the timer. Otherwise, with no builder, a pillaged improvement in city plot order and no live high-priority unit target closer than six, request a builder without RNG. Other cases draw one of melee, ranged and light cavalry in that order. Reset the timer after the attempt, including failure. Free Cities creates directly on land, destroying results with invalid coordinates.

Whenever the queue is empty, try fully pillaged districts in definition order before buildings. For buildings prefer the first accepted repair. Remember the last eligible wall for a fallback request. The host supplies district locations, eligibility and operation validation and execution. A successful request ends the search irrespective of execution effects.

## Verification limits

The focused C++ checks use synthetic fixtures. They assert branch order, state changes and exact gameplay seed and call counts, including a rejected second camp after five draws. The [builder fixture](../tests/GameCore/Barbarian/Instance.cpp) starts with seed 1 and checks seed 662824084 after the region, site and name draws. Placement, occupancy rejection and validation failure leave that count at three. The [sight fixture](../tests/GameCore/Unit/Sight/Manager.cpp) verifies target mutation, callback order and no draws on rediscovery. The unsigned shuffle at `0x28e8a90` is shared with [leader setup](../tests/GameCore/Configuration/Game/Resolver.cpp). Its signed count and shrinking 16-bit bound include a zero-bound draw at 65,536 elements. These new checks use synthetic inputs. No live engine execution or recorded turn-output comparison was performed for these functions. Region data, definitions, indexes, availability and callbacks must reflect the current world. Logging, display strings and asynchronous scheduling are omitted. The model assumes initialized in-map coordinates for distance queries and ordinary nonnegative radii. Empty tags represent absent definitions. The [function records](functions/npc.tsv) identify supplied dependencies per address.

## Autonomous barbarians and city-states

Autonomous barbarian and city-state decisions are in scope. Keep major
civilization strategy external. The current driver still needs supplied
orders for these NPCs while their decision paths are being reconstructed.

After [graph analysis](graph.md), run `python3 -B tools/npc_scope.py`.
The script joins the barbarian listener from the saved turn to behavior
trees selected by the XP2 tribe and trait tables. It combines the minor
trait trees with callers observed in archived city-state events. For each
configured node it follows the registered update functions. A broader
search adds the turn dispatcher, post-load handlers and saved listeners.

In `target/graph/`, inspect `npc_roots.tsv` for entry evidence,
`npc_policy.tsv` for individual paths and `npc_summary.tsv` for counts.
Each column after Roots counts additional runtime and catalog addresses
outside the stock walk. Walks are cumulative from left to right.

| Scenario | Roots | Direct calls and jumps | Virtual targets | Registered callbacks | Stack descendants |
|---|---:|---:|---:|---:|---:|
| Barbarian | 42 | 347 | 540 | 567 | 782 |
| City-state | 21 | 534 | 683 | 709 | 905 |
| Either | 59 | 658 | 800 | 829 | 1,025 |
| Either plus general listeners | 88 | 1,096 | 1,230 | 1,290 | 1,433 |

After folding helpers and excluding recorded or diagnostic routines,
the [worklist](runtime_worklist.md) retains 899 specific owners. Of these,
596 appear for both player types, 89 only for barbarians and 214 only
for city-states. The 334 additional listener candidates need evidence
of use by one of these players. Verify player-type guards and the actual
dispatch target before following a shared path. Sampled stacks can omit
intermediate calls and cannot establish which branch ran.

### AI interface lifetimes

`GameCore::AI::IDiplomatic` and `PlayerComponent` are abstract bases. Their
DWARF records show one vtable pointer, no data members or bases, and the pure
virtual methods declared in the headers. The [interface lifetime record](functions/npc_ai_interface_lifetimes.tsv)
is checked by `python3 -B tools/npc_ai_interface_lifetimes.py`. It covers the
native C2 constructor and D2 base destructor entries, ABI aliases, vptr writes,
and emitted derived construction and destruction callers against explicit
empty bodies. The inspected native derived classes are `Diplomatic` and
`Governors`, respectively.

Both native deleting destructor entries are `ud2`. The abstract base's D0
slot cannot handle a valid complete object: constructors replace the base
vptr before completion, and virtual deletion dispatches to the derived D0.
The direct XP2 callers destroy the base subobjects through D2. The
[abstract lifetime check](../tools/abstract_lifetimes.py) verifies the native
trap bytes, slots and derived deletion paths as part of the inline assembly
audit. The diplomatic stream test exercises virtual deletion. Host compilers
can emit different code for the unreachable D0 entries.

### Configured behavior trees

[Tree creation](functions/tree_creation.tsv) uses a shared game factory.
Bind the live definition collection with `Factory::configure` and initialize
the returned array in collection-index order with the factory's prototype
manager and the prototype flag. Keep the definitions and factory alive.
Each NPC manager borrows this factory. The first matching name hash wins.
The copy remaps shared slots once per data type and source index, so
separate trees can change their own values independently. A failed copy
returns its slot to the free-list head and consumes a generation.
City-state production registers at city priority and saves the tree ID
before assigning the trigger. Human and major decisions remain external.

Run `python3 -B tools/tree_creation.py` to check the native caller sites,
factory ownership and emitted Clang lifetime probes. The factory builds
prototypes from gameplay SQL and copies their blackboard slots when
the player manager creates a tree.

[Tree execution](functions/tree_execution.tsv) covers the common
manager and tree passes for already resolved nodes. The
[fixture](../tests/GameCore/AI/BehaviorTree/BehaviorTree.cpp) installs
trees in recycled ID slots, registers AIControl listeners for activation
and polling, and dispatches through native-shaped function tables. The
manager updates every tree before sweeping marked or finished temporary
trees. The image registers activation and polling in InitializeLists.
DoTurnEnd has a separate direct test.

The stored decision fields use the XP2 parent, jump, first child, last
child and resume index. Next computes the node's own destination before
propagating status. ParentUpdate at `0x26b740d` recurses to compare
destinations and may visit the parent again. Only completed or running
leaf actions execute. A deferred parent still invokes its child's update.
The raid-score test changes the score from the live game signal before
the threshold comparison, and owner notices pass through the player's
signals.

The stock minor and Free Cities default event selects `Simple City Tree`.
Set `cityCommands` on the player's tree manager to the same live
`CityCommandRequests::World` used for district orders. It must resolve
districts to their city's combat state and provide the transfer world's
unit manager. [City Attack](../tests/GameCore/City/Commands/RangeAttack.cpp)
checks the priority-two control pass, ordered target previews and the
district order. Only an admitted strike consumes a gameplay draw.

The minor threat event requests `City Defense` at priority four. The
[threat check](../tests/GameCore/AI/CityBuild.cpp) loads all eleven nodes of
`Simple City Defense`. Its priority branch sums each movable team member's
best [predicted hit](../tests/GameCore/Combat/Ranged.cpp) against the
city center. It succeeds at half the remaining garrison health. The
[garrison action](../tests/GameCore/Formation/Instance.cpp) uses controlled
units, layer-zero occupants, planner reachability and the formation order
registry. No stock XP2 turn trace has been compared for these decisions.

The [city request path](functions/city_requests.tsv) follows the recorded return at
`0x26dd69c` from the unit initializer. Bind a shared control factory on
the tree managers, the player's military and priority components, and
player signals before creating city AI receivers. The
[city check](../tests/GameCore/AI/CityBuild.cpp) uses a configured minor
tree and real queue admission. Bind the queue parent and live city
training. At `0x2858c75` the queue calls city creation, which sends
`unit_initialized` before updating stats and cost. For each successful
creation the queue then sends the game and player completion signals
at `0x2858cb6` and `0x2858ce4`, before removing the order. The check
covers released land units, retained naval units and cleanup on the
next build selection. Naval validation needs the terrain builder for
water and lake queries. An adjacent sea or a completed naval district
on non-lake water permits the normal queue checks. Post-load [handle lookup](ai_cities.md#contract-lifetime) requires a game binding.

Building and district requests need the active definition context for
civic prerequisites, a valid player slot and a city bound to its world.
Bind the player building replacement table and district placement owner.
The tree checks eligibility in unit, building, district order. Execution
prefers the district list, then units, then buildings. District validation
uses the desired location. Execution uses the controller reservation or
chooses a site from the city's plot evaluations. Conflicting sites can
cancel a started order on revalidation. Building completion sends the
game signal at `0x2859a7b` before the player signal at `0x2859aa9`.
District completion sends the player signal at `0x291e822` before the
game signal at `0x291e842`. Computed checks exercise these orders and
zero RNG draws with supplied evaluations and rules.

Run `python3 -B tools/city_requests.py` to check XP2 callers, virtual slots
and emitted cleanup. Partial entries retain verified inline assembly. The local registry
uses dense indices for three selectors and four decorators. Decisions cover
trigger decoding, raid score, recruitment, unit search, target search and
operation readiness.
Leaves cover notification, spawning, upgrades, city requests, operation
target changes, formations, movement and unit protection. Trigger decoding assigns the
live unit controller and updates its control view. Movement uses the unit
planner for reachability and checks signed influence when danger is disabled.
ProtectUnit checks the damage threshold and positive influence, then searches
one-turn planner positions. Supply the influence cells, live plot views,
formation movement and unit operation services. Influence generation is pending.
Other payloads and the SQL factory, leader triggers, event subscriptions,
military operation teardown, archive desync handling and native controller
ID recycling remain open. The simulator must supply a live player,
control, signals, game, and the grants, barbarian manager and difficulty
rows used by its nodes. These tests do not establish full NPC policy or
live engine parity.

### City-state unit search

The Upgrade Units tree uses the [Find Available Unit decision](functions/tree_execution.tsv).
The decision table at `0x26b4e3c` binds `NT_FINDUNIT` to `0x26d5500`.
DWARF gives five 16-byte handles in `FindUnitsData`. Bind the tree manager
to the player's starting grants and AI control roster. The game supplies
the map and the registered upgrade component for that player.

An absent type list with no valid unit name or upgrade request is an error.
An empty list under the same conditions clears the output and succeeds.
A resolved name seeds an empty list. Every list match and the independent
name match append IDs, including duplicates. A controlled match skips
recruitment unless upgrade mode is active. For a nonempty list the evaluator
chooses one candidate per pass by the first matching priority, then shortest
map distance, retaining the first tie. Without a list of types, upgrade mode
takes every visible upgrade candidate in offer order. After recruitment the
node assigns controlled units to operation team zero when present. In upgrade
mode a resolved controlled unit then suffices for success.

[Computed checks](../tests/GameCore/AI/BehaviorTree/BehaviorTree.cpp) exercise
the decision, actual controller and team changes, visible upgrade eligibility
and unchanged gameplay RNG. The fixture uses resolved synthetic slots.
Target selection and movement are separate nodes.

The [Upgrade Units leaf](functions/tree_execution.tsv) succeeds with any
controlled unit. Execution snapshots the IDs again and skips human players.
Bind the player's activation roster and initialized city AI, the same player's
upgrade component, the operation registry for queued orders, and XP2 unit
commands with dismissal services. The control manager registers a successful
replacement in recycled-slot order. The source view remains valid through
delayed death. Removing its slot retires the view before the record is erased.
Immediate dismissal and full roster cleanup also retire their views.

The economic AI spends purchase savings first, then the slush fund. If
those two accounts fall short, the current balance must exceed the quote.
That path takes funds in account order until the quote is covered or all
accounts are exhausted. Command rejection leaves the AI budget debited.
Successful replacement charges the treasury in the upgrade handler.

An absent Can Delete flag allows dismissal. If the economic attempt fails
for a strategic resource upgrade, only units at level one or below with
at least eleven of their type qualify. If an upgrade is visible but fails
the full check, dismissal requires an owned plot and no upgrade resource.
A unit without a visible upgrade loses its controller and is marked processed
even when deletion is disabled. The command manager checks legality before
every dismissal. [Computed checks](../tests/GameCore/Unit/Upgrade/Manager.cpp)
use a synthetic city-state and exercise recruitment, replacement, treasury,
budget, rejection, deletion and gameplay RNG.
No live or archived comparison was made for this decision.

### First-turn city-state settlement

[GrandStrategic](functions/unit_roles.tsv) submits the victory job followed
by all cached regions in order. It starts that batch, calculates unit
estimates at `0x2123035` and polls once. Control joins the batch after
dispatch. Ready unit estimates skip the whole dispatch even if a region
is pending. The separate readiness check used by Military requires all
regions and the unit estimates. The C++ check exercises these gates
with active jobs and verifies that only a new dispatch edits the two
job fields after the turn reset.

The [regional jobs](functions/settlement_scores.tsv) run on the live map.
Priority four initializes the cache for a minor with no previous entries.
Control waits for the jobs before Homeland runs. The
[settlementRegions check](../tests/GameCore/AI/CityBuild.cpp) uses Geneva's
leader inheritance to select First Turn Settler. It checks zero site
values with stock minor preferences and uses explicit test weights to
exercise positive scores. Archived opening records omit regional site scores.

The [cityStateOpening check](../tests/GameCore/Formation/Instance.cpp)
starts with one live settler on synthetic terrain. Player startup registers
Planning and Homeland. Geneva inherits all five minor moves, with First Turn
Settler first. Control clears a stale controller ID on the starting unit.
The priority-four regional evaluation gives zero to both the starting tile
and a reachable fresh-water neighbor. The priority-three planning search
supplies actual movement options. Homeland submits Found City in place
during its extra priority-three pass. The check covers the capital and its
six adjacent plots, promotion of its region, the priority-two city AI,
delayed death, planner cleanup and unchanged gameplay and map RNG.

The [economic listener](functions/economic_spending.tsv) loads the four
DefaultSavings weights from the inherited minor trait. Bind the gameplay
database before global AI initialization, and the treasury, city manager and
game Great People component before player AI startup. The opening fixture
uses the batch 8258 rows with a synthetic 1,280 gold balance and no available
Great Person class. Priority three allocates 575 to the slush fund, 565 to
purchases and 140 to plots. The last account stays empty. The host supplies
CityPurchase through CityManager::configure and fills in the center at placement.
After founding, a direct frontier purchase attempt verifies that the stock
city-state annexation restriction leaves the treasury and all accounts intact.
This check does not establish an autonomous request for that tile.

The separate [economicTribes check](../tests/GameCore/AI/CityBuild.cpp)
supplies attack and raid trees that already target a minor. A threatened
city allows the economic listener to try the attacking tribe first. An
executed request ends the search even if the clan rejects payment. The
stock scouting path at `0x28272a3` accepts major owners only. Incitement
sets a separate rampage target. These checks establish payment and budget
behavior for existing trees. Ordinary creation of those targets against a
city-state remains unverified.

The same check binds research, culture, military and diplomatic analysis.
It accounts separately for the 128 first-impression draws during diplomacy
setup. At founding, the city submits its 37 plot evaluations and waits
for the batch before analyzing terrain. The fixture supplies a small
production catalog and a city-center minimum of two Production. At one
population with no amenities, the rate drops from 512 to 461 Q8. With
a 100-turn horizon and zero discount, the Warrior takes 23 turns and
the Monument takes 34. A Monument yielding one Culture loses to the
Warrior. With two Culture it wins. Both cases check the calculated
bids before any order, one order at priority two and zero progress
through priority zero. The synthetic map has no improvement definitions.
The next turn resets the analyses. The city waits for technology,
policy and diplomatic analysis before its job can run again. The check
adds a revealed destination to the live roster and verifies that the city
finds a trade path on its first eligible pass. Its previous production order
survives this work without a gameplay draw. The test then invokes the
roster's city activation directly. Both orders receive 461 Q8 of progress
from the selected production yield. The assignment pass reads all 37
city indices and borrows the city's focus list. Releasing the build removes
its contract and wonder subscriptions and preserves the queue. This
checks a single city activation on synthetic inputs. A full second player
turn and completion of the order remain outside the check.

The [Free Cities placement check](../tests/Simulation/Hotseat/Units.cpp)
uses the recipient half of placement in a Hotseat session. The two
human capitals stay with their original owners. Placement annexes all six
neighbors even with a zero starting count. The center and one assigned
citizen each produce one Production. The one-amenity deficit reduces
512 Q8 to 461 Q8. Adding one starting amenity and activating the city
restores the full 512 Q8. Removal releases its build slot and wonder subscription. This
case uses the simple center flag and no district roster for the new city.
It covers neither a rebellion nor autonomous production by Free Cities.
Hotseat still starts without a minor player.

For these openings the roster borrows the city's growth rows, queue
services, worker plots and cultural identity. Refresh the transfer world's
views after changing the roster. The shared workers cover the center and
ordinary plots. Bind specialist slots, richer defensive inputs, powered
buildings and culture expansion separately for scenarios that need them.
Major orders remain external.

The separate `firstTurnSettler` check supplies movement and cache records
to isolate a positive fractional Q8 score, deferred movement and the
seven-site fallback draw with bound 350.
See the [settlement records](functions/settler.tsv) for coverage and limits.

### Archived city-state opening production

Run `target/cpp/check_ai_cities` after building the Release target
`check_ai_cities`. The [archivedOpeningProduction check](../tests/GameCore/AI/CityBuild.cpp)
includes a numeric projection of the five cities with complete planner inputs.
It requires no external capture or rule files at run time.

The source is `c6-re/artifacts/stock-city-state-opening-inputs.QaFTXk/events.jsonl`
(SHA-256 `6501deb9c25ae6a53cdd10966226eacbf7438e64e79aac3cf18b405debed16c9`).
The pinned Linux XP2 run used Standard Continents, Standard speed, Ancient start,
Prince, map seed 917431 and game seed 591941 with barbarians disabled.
Its stock `rules/gameplay.sqlite` has SHA-256
`c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`,
also used by `c6-arena/runs/native-npc-full-game-10/native/rules`.

| Owner | City | Turn | Event lines | Best ordinary unit | Queue order | Order score Q8 |
|---|---|---:|---:|---|---|---:|
| 8 | Preslav | 1 | 21–210 | Slinger | Slinger | 3974 |
| 9 | Geneva | 1 | 237–402 | Slinger | Monument | 11383 |
| 10 | Brussels | 1 | 429–614 | Slinger | Monument | 14528 |
| 13 | Nazca | 1 | 671–836 | Slinger | Monument | 8445 |
| 17 | Kumasi | 2 | 1096–1261 | Warrior | Monument | 8445 |

The check drives `CityPlotEvaluation::Execute` on the city center. For each
`planner_delay_call`, it checks the zero-progress estimate for Scout,
Warrior, Slinger and Monument against `planner_delay_input` and the returned
delay. The check uses the discount rate and horizon from `value_start`.
It compares all 20 delays and bids, the normalized incomes and both discount
streams. A separate one-turn valuation with zero discount isolates each
unit's income. The Monument has one direct Culture from `Building_YieldChanges`.
The stock weights are one. The trace records combined normalization results
only, so these checks use default strategy lists and cannot isolate strategic
or diplomatic bonuses.

#### Production before the Palace

The opening uses the Ancient `StartEras` capital population of one and zero
starting amenities. GNU `0x2895775..0x2895792` reads Growth for each non-food
yield. The need of one places the city in the Displeased band. The modifier
is −2560 Q8 and the signed percentage change truncates toward zero.
`stock-city-state-opening-yields.VhPUEu/events.jsonl` records worked tile
totals of 256 and 768 Q8 for Preslav and Geneva and rates of 231 and 692.
The totals of four, two and two whole Production for Brussels, Nazca and
Kumasi are inferred from rates of 922, 461 and 461 Q8 under the same
modifier. The fixture represents each aggregate on one synthetic worked
plot. The individual tiles and citizen choices are unknown.

`stock-city-state-opening-context.XShr6b/events.jsonl` records zero amenities
against one needed at AI founding, then two against one before
`CheckProduction` for Preslav (58–344), Geneva (439–721) and Kumasi
(1144–1414). For Brussels and Nazca the same sequence is assumed.
`Placement::Set` calls city AI before `Placement::Create` sets the capital
and adds the Palace. The fixture runs the center evaluation, then grants
the Palace through the queue. Its stock two Entertainment restore Content
and its two Production raise the current rate. The later rate check assumes
unchanged workers and uses the stock rows. The deferred order uses the
earlier bids.

#### Unit estimates before founding

`stock-city-state-opening-knowledge.jS8iSK/events.jsonl` (SHA-256
`252b4be1913f39caa29210d4c5db559f787cc124f1a62771f882dda6809064fc`)
records unit estimation at return address `0x212303a` before the priority-four
Targets refresh for owners 8, 9 and 17 on turns one and two. The fixture dispatches the registered off-turn listener
through `GrandStrategic::DoOffTurn`. Owner 17 has an activation scan at
return PC `0x21aaef1`, priorities 3 through 0, and a deactivation scan
at `0x202111d` before the second estimate. The fixture emits those player
signals. Priority 4 ages observations before scanning visible ground units.
Deactivation refreshes them without aging. Both Warriors already count
toward `NumInUse` on turn one, when the estimator knows none. On Kumasi's
second off-turn it knows both before the next activation. The check compares
the distinct full IDs, positions, damage, formation, area, region and zero
observation ages against the fixture state.

The Ancient `BonusMinorStartingUnits` row grants two Warriors at Prince.
The extra Warrior requires Emperor. The minor melee record of 25 comes
from `StartEras`, so training a strength-20 Warrior earns no record bonus.
The fixture calls `InitUnitByName` on two synthetic neighboring land plots.
Placement registers the units and their formations and updates player
visibility through the Warriors' range-two sight. The captures do not
establish their IDs, positions, visibility footprints or individual ages.
The fixture assumes no foreign observations and omits the settler, start
plot search and intervening moves. It stages the city before the scans
and evaluates founding production after them.

`stock-city-state-opening-context.XShr6b/events.jsonl` (SHA-256
`07734f0d1f6b8a0e718ca91b04fcab834cd7ab8a6caa8faab52b2131d496d8c8`)
records neutral turn-one efficiency for Preslav, Geneva and Kumasi.
Brussels and Nazca use the same timing assumption. On turn two the trace
records two own Warriors at peace. The scratch combat matrix yields 256
against Warrior and 328 against Slinger. `UnitProduction::CalculateBestUnits`
inverts the sums of 512 and 656 Q8 for two observations, giving 256 and
199 Q8. These numbers are assertions. No recorded efficiency or unit bid
enters the planner.

GNU `0x21c5fa9..0x21c606f` starts an explorer at one and multiplies by
one plus the normalized Golden Age value of the player's era score per
successful spy mission. The shared minor leader query reads the −100 recon
preference from `MinorCivUnitBuilds` and cancels that income before Explorer
normalization at `0x21c64eb`. A separate synthetic test uses a positive
preference and non-unit weights to expose the era bonus.

#### Monument modifiers and the queue

The [building scorer](../src/GameCore/Map/Plot/Yields.cpp) now evaluates both
stock `BuildingModifiers` entries in order through the owner collection.
`MONUMENT_CULTURE_AT_FULL_LOYALTY` provides a second one-Culture stream from
turn of completion to the horizon. The [effect](../src/GameCore/AI/AdjustCityYieldEffect.cpp)
converts its discounted value to a whole integer before accumulation.
`MONUMENT_LOYALTY` has no AI effect analyzer. The GNU registration table
at `0x20e4650` also has no entry for `REQUIREMENT_CITY_HAS_FULL_LOYALTY`,
so the AI's all-of subject set contains no analyzed leaves. This describes
only scoring and says nothing about the actual city's loyalty. The checks
compare both `modifier_factor` records, including the Culture amounts
6, 22, 28, 16 and 16, then the Q8 modifiers subtotal and final
`value_end.score_q8`. No modifier output is supplied to the scorer.

The second witness, `stock-city-state-opening-production.qldSl5/events.jsonl`
(SHA-256 `eb0827a9e92d16889bdb0a93c4b9797aecd86446fd79fb08ec21c34591068a76`),
records the five founding turns on lines 1–15, 16–30, 31–45, 76–90 and
403–417 respectively. Homeland runs after activation. The new city's
`CheckProduction` leaves the queue empty. Its first `CityManager::DoTurn`
dispatch at return site `0x1fcfaf2` has priority two. The city chooses
production at `0x1fde534`, then receives priorities one and zero.

Stock project zero is `PROJECT_REPAIR_OUTER_DEFENSES`. The center
evaluation computes a zero bid from undamaged defenses with no project
modifiers. The trace supplies the winning project index and score for
comparison only. The fixture checks the empty queue and resumes
`Control::Manager::DoTurn` at priority
two with the registered city manager. It compares the best building,
project and ordinary unit, the order and score from `build_unit` or
`build_building`, and one queue entry with zero progress after the remaining
priorities. DWARF locates `CityBuild::QueueNextBuild` at `0x1fd9590`.
The GNU listing shows the unit query and order return sites at
`0x1fd98ff`, `0x1fd9b24` and `0x1fd9a52`.

The fixture represents one minor at a time with compact legal candidate slots.
It omits settler placement, eligibility discovery, contract generation and later
progress. The separate matched
`stock-city-state-opening-production.qldSl5` witness reports no gameplay
draws between AI founding and insertion. The check asserts zero simulated
draws in the narrower decision path. It does not compare RNG state or
execute the original engine.
