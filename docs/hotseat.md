# Sequential hotseat driver

Use the [game commands](../README.md#sequential-hotseat-in-game-mode) or
pass a `GameSession` to `game_command`. A successful `hotseat` command
consumes the two starting city entries and creates stable city records in
their owners' rosters. Read those records through `capital`, player managers
through `player` and scheduler state through `turns`. No session state is
serialized.

Each session owns a game context and an AI role cache. Commands temporarily
bind that context and restore the caller's bindings on return or exception.
Sessions can alternate on the same thread. The NPC unit catalog is empty
unless the camp unit rules are supplied. Optional human Builders use the
placement roster in a separate scenario.

## XP2 research

Use `hotseat-rules 9 6 "/path/to/gameplay.sqlite"` after setup and city
creation to load [XP2 technologies and civics](research_init.md). Both
players share the graphs and keep separate queues. The driver initializes
Culture and then Technologies from the current gameplay RNG. It starts in
the Ancient era at standard speed. The session loads XP2 global parameters
and uses the catalog values for culture border costs and plot influence. The map, building rows, policy prices,
available cards and governments remain scenario inputs. Boost triggers,
later era transitions and the full set of object unlocks are outside this driver.

`technologies 0` and `civics 0` list the first player's eligible rows in
graph order. Use the returned index with `research 0 index` or `civic 0 index`.
The short scenario prints a dash for each unnamed row. The optional
`C6_XP2_RESEARCH_DB` test input for `check_game` expects batch 8258's
gameplay.sqlite. The test supplies its inferred RNG entry after 30 draws.
The session keeps the read-only catalog open for the behavior tree factory's
prepared statements. Only tree setup exposes that connection to the context.
The check copies the 16-node Free Cities Assault prototype after setup and
checks the city threat node and movement defaults. It does not run an assault.

## Scenario and boundaries

The local scenario has one sequential phase, two human majors and two
cityless slots for Free Cities and Barbarians. It uses a 44×26 horizontal
cylinder. Each capital starts with fresh water, a Palace, a center and
two workable plots. Each capital tracks all 37 positions within three rings.
Culture expansion ranks live plots, transfers ownership and reassigns workers. The map, terrain rows, faith per population, civic costs
(3 and 7), technology costs (5 and 8), prerequisites and building rows are
synthetic inputs. The starting city IDs must be distinct and exclude the
invalid ID 4294967295.

* `step` calls the [scheduler](turn.md) or drains the [message queue](messages.md).
  Activating a human and reaching the first decision are separate updates.
  A ready human rejects another update. After `end 1`, five steps process
  Free Cities, Barbarians, the round broadcast, human selection and human upkeep.
* Human orders require readiness. Technology and civic choices check graph
  eligibility, then use player operation requests. Building orders use the
  live city cache with both preview and execution checks. XP2's preview
  checks missing research. The execution path alone can let such a request
  reach the queue and then discard it. These admission checks are local.
  Packets use the same receiver and live owner during delivery.
* Citizen and focus orders use the [city command](city_commands.md) cache and
  message receiver. The driver restricts targets to the active capital and
  plots with capacity in the preview. XP2 itself can accept a location that
  leaves the workers unchanged. Focus settings belong to each city and feed
  both worker reallocation and subsequent growth. The `plots` query uses the
  same live list and includes the center with zero worker capacity.
* Gold purchases go through the [city purchase handlers](purchase.md).
  The land list reflects adjacency, ownership and the owner's research.
  The driver checks the requested plot and balance before broadcasting.
  The receiver checks affordability again before debiting the treasury.
  Bought plots become workable immediately and do not raise the culture
  expansion threshold. The Monument and Granary each use their own cost.
* A human end request runs through the completion receiver, including the
  forced overflow hook. Research, civic and production blockers refresh
  after activation and orders. They do not veto the raw completion message.
  This follows the dispatch boundary in `c6-re/docs/linux-turn-progression.md`.
* Only humans accept `end` or `force`. Each NPC runs the city AI and its
  own [activation listener](npc.md) on a separate control manager. The
  scheduler deactivates the owner when priority reaches −1. Each active
  update finishes in one pass without a player completion packet.
* Slot 62 has no cities to manage. Slot 63 acquires eligible technologies
  and civics at priority 4 from the two majors’ live ownership and the
  definitions’ free flags. Both graphs use `BARBARIAN_TECH_PERCENT`.
  The default of 50 requires one major. This pass consumes no gameplay
  draws. `hotseat` and `hotseat-rules` define only Farms and Mines, so the camp placement
  guard exits before evaluating regions. Neither NPC has units or trees.
* The world runs through `WorldTurnManager`. Every player has a
  `Simulation::CityTransfer::Roster`, `PlayerUpkeep`, notification binding and completion
  queue view. First activation calculates score and reads science, gold,
  culture and faith from live [city yields](city_yield.md) before [city
  activation](city_turn.md). Growth can change workers, religious pressure
  and subsequent yields. Border choices draw from the gameplay stream.
  The round-end game completion goes through the same queue.

The default scenario has no units, city transfers, active diplomacy, trade routes,
disasters, Congress, world era progression or automated major choices. Optional
managers without scenario data and outside event subscribers stay unbound.
It does not generate a map, initialize a full match or load stock rule tables.

## Capital districts

Each session owns one district placement world. The two capitals use the
center sequence from Linux XP2 `City::Placement::Set` (0x28bd1c0).
After plot ownership, `SetDistrictType` (0x2a3b5b0) calls
[city district creation](functions/district_placement.tsv) (0x2884e10).
The [player roster](functions/district_instance.tsv) allocates the ID
(0x2ae11c0). The city records it and the center plot stores it before
completion. The driver resolves the district at that location, completes
it with both flags set, reports placement and updates valid domains.
On shutdown the driver disconnects scout services, destroys each city's
districts and clears the player rosters.

The city center is the only zoning row. Its 200 hit points and zero
district strength bonus are scenario inputs. The driver supplies starting
population, land and Palace separately and skips the rest of XP2 founding.
The Builder and camp adapters borrow the same improvement builder as
district placement.

## Barbarian camps

`hotseat-camps first_id second_id terrain handicap` adds a synthetic camp
improvement, one inland tribe type and one name to the short scenario.
The terrain argument is the camp's valid terrain row. Row 0 occurs only
under the capitals, row 1 covers the remaining land and row 2 is unused
on this map. The handicap index (0–7) applies to both humans. Values
below 3 increase the minimum city distance by one hex per level.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 0' 'city 6 1 0' 'hotseat-camps 9 6 1 3' \
  step step 'end 0' step 'end 1' step camps step camps | target/cpp/c6-decomp game
```

The first `camps` query returns 0 while player 63 awaits activation.
The second gives the count and plot indices in tribe order. With terrain 1
the first placement uses three gameplay draws for the region, tied site
and name. With terrain 0 the count stays zero and placement uses no draws.
Both queries are read-only. The `builders` option uses unrestricted sight
and is unavailable in this scenario.

The Linux XP2 disassembly of `Manager::DoTurnActivate` (0x282f980) puts
`CreateCamps` (0x282fcb0) after knowledge acquisition and before tribe
activation. The driver calls `OnGameStarted` (0x282f160) for one continuous
land region. The [camp manager](functions/npc.tsv) uses global parameter
defaults, live ownership, current sight, improvement legality and distances
to major cities and other camps. The builder updates the map and barbarian
improvement roster. Its construction signal reaches `OnImprovementCreated`
(0x282f190) before the turn advances. Region jobs run serially. This
scenario has no clans, raids or camp notifications.

### Optional camp units

Append `units defender_tech interval` to supply four synthetic land units.
Omitting this suffix leaves the catalog empty. Use −1 for no Spearman
technology prerequisite, or 0 or 1 for an index in the short technology
graph. The military spawn interval is a positive whole number of turns at
standard speed, up to 8,388,607 so the signed Q8 conversion fits.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 0' 'city 6 1 0' 'hotseat-camps 9 6 1 3 units -1 2' \
  step step 'end 0' step 'end 1' step camp-units step camps camp-units | target/cpp/c6-decomp game
```

`camp-units` prints a count, then ID, unit type name, tribe index, AI role
and plot index for each unit in creation order. The first query precedes
activation. The second reports the units on their initial hexes. The Spearman
(role 4) starts on the camp and the Scout (role 2) starts on the first open
neighbor. With `units 1 15` the missing technology blocks the Spearman and
the Scout starts on the camp. It can explore on its next activation. With
`units -1 1` the tribe also attempts a military spawn on its first turn.

The pinned GNU listing for `Instance::Initialize` at 0x28256e0 checks the
camp location and a non-editor configuration before attempting the defender,
scouts within three hexes and any bonus rows. The [tribe code](functions/npc.tsv)
resolves tags against `CanTribeTrainUnitNow` (0x282eca0). At 0x2828c30 the
visitor skips impassable, district, occupied and wrong-domain plots, checks
placement with flags 16 and range two, then places the affiliated unit
before the game’s unit-initialized signal and tribe role overrides.
Roster creation sends the game and owner unit-created signals before
placement. During an active AI turn, [control](functions/homeland.tsv)
finds Homeland’s zero recruit priority, marks the unit processed and
finishes its moves. The next activation restores movement and clears the
processed flag before Tactical and Homeland recruit. The [unit initializer](functions/starting_grants.tsv)
calls `UnitProduction::DefaultUnitAi` at 0x2c26b23. The session loads the
Base `units.xml` role rows for the four unit types through the definition
builders. The Scout starts with role 2 and the other three start with
role 3. The tribe overrides the Spearman to role 4 after the signal. The session binds the
shared roster, layer-zero counts, formation and unit sight. A failed
placement requests delayed death. The barbarian end-turn pass (0x2ba79e0)
releases failed slots and their views after visiting the roster.

The single land area has no water, features or impassable terrain.
The Spearman, Scout, Warrior and Slinger have melee strengths 25, 10, 20
and 5. The Slinger has ranged strength 15 and range one. All have two
sight and two moves except the Scout’s three moves. These are scenario
rows with trainable flags, no civic gates and no bonus rows. The initial
units take no additional draw. The new tribe advances its timer in the
same activation. At the interval it draws once from gameplay RNG while
below the military cap, choosing a Slinger below 25 out of 100 and a
Warrior otherwise.

The existing unit sight signal reaches both [Targets](functions/knowledge_turn.tsv)
and the barbarian manager. `Targets::RevealedPlot` (0x21ab630) passes
the plot's district component ID to [CivKnowledge::UpdateCity](functions/city_observations.tsv)
(0x2001030). The observation uses the parent city's full ID and live
population, buildings, yields and defenses. For an eligible affiliated
Scout, `Manager::OnCitySpotted` (0x282f740) resolves the owning city,
updates the Scout's target and applies the raid cooldown. The synthetic
camp catalog supplies no scouting tree.

`test_hotseat_centers` in `check_game` temporarily increases a spawned
Scout's sight range, withdraws it and restores it. It checks city knowledge,
the district defense ID, spotting, repeat visibility without extra gameplay
draws and isolation across sessions. These are computed scenario checks.

The session-local SQLite database supplies all 13 Base `Default Barbarian`
and four `Default Barbarian HL` favored items in `tactics.xml` order.
Camp creation and target collection run at priority 4. The
[planning manager](functions/planner_movement.tsv) searches two turns at
priority 3. [Tactical](functions/tactical_turn.tsv) recruits at priority 1.
The Scout's explorer pseudo-yield and the absence of a rampage target
leave it available for Homeland. Defend Camps sends the Spearman a Fortify
order on the camp. With no enemy targets the Warrior or Slinger reaches
Wander Near Camp. It draws once from gameplay RNG among open first-turn
positions within five hexes of the camp, even for a single option. An
empty list instead sends it back to camp without a draw.

At priority 0 Homeland checks for traders and danger, explores with role 2
and ends remaining turns. Both controllers use live visibility, influence,
formation placement and Move To operations. Each move updates occupancy
and unit sight. Completed priorities release control and deactivation
clears planners. Fortification and exploration consume no draws. The
single land region uses serial planning without behavior trees. There
are no hostile units, trade routes, coastal raids, destroyed camps or
promotions in the ordinary patrol checks.

The camp unit driver registers Move To, Skip Turn, Fortify, Pillage and
Coastal Raid through [InitializeComponents](functions/initialization.tsv).
The XP2 calls at 0x2d77eee and 0x2d77ef3 replace the two base raid handlers.
The session owns the operation definitions, map builder, diplomacy, unit
lifetime manager and player statistics. Pillage and Coastal Raid share
these services. Farms heal 50 and mines have a base gold reward of 50,
from Base `improvements.xml`. The only district is the internal city center.

A separate case in `test_hotseat_camps` puts a hostile farm under a wounded
patrol between activations. The next target scan and [Tactical turn](functions/tactical_raids.tsv)
use the live plot and unit. The check covers XP2 registration, rejection
of a land unit's raid, the pillage signal and score, healing, movement,
controller release and unchanged gameplay RNG from priority 1 activation
to the signal. It also tears down another active session before the order.
The driver has no sea units, water, civilian capture targets, clan mode or
city raid behavior trees. Positive naval orders remain covered separately
by `tacticalCoastalRaids` in `tests/GameCore/Formation/Instance.cpp`.
On a separate synthetic coast the barbarian controller observes a hostile
improvement at priority 4 and plans an approach at priority 3. At priority 1
it moves a ship and raids the tile. The next scan omits the pillaged target.
The check follows both orders, occupancy, movement, score, controller release
and unchanged gameplay RNG.
These are computed checks without an engine comparison.

`test_hotseat_camps` in `tests/GameCore/Game/Instance.cpp` checks the
scheduler boundary, unavailable terrain, changes in sight and handicap,
the gameplay and map streams, ownership and same-turn tribe activation
across concurrent sessions. These checks use computed synthetic state.
The unit cases also check the three configurations above, the first
eligible hexes, role and signal ordering, controller and planner lifetime,
fortification and the original Scout moving on the second round. With a
one-turn interval they check the military spawn roll and compare two
patrol destinations with independent rolls over the live planner list.
A second session replays both rounds and compares the full unit listing
and random streams. The separate `live_camps` test in
`tests/GameCore/Barbarian/Instance.cpp` checks deferred cleanup with
impassable placement inputs. There is no archived camp comparison.

## Builder orders

Send `builders` once after `hotseat` and before the first `step`. For example,
both players have a unit ID of 65536 in this scenario. Each belongs to
a different roster.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 0' 'city 6 1 0' 'hotseat 9 6' \
  builders step step 'move 0 65536 503' 'improve 0 65536 0' 'unit 0' 'end 0' step \
  'move 1 65536 523' 'unit 1' | target/cpp/c6-decomp game
```

* `unit player` reads unit ID, formation ID, plot index, layer, remaining
  unit and formation movement in Q8, charges, formation moved flag and
  operation queue size. The C++ session exposes the same rosters and
  occupancy through `units()`.
* `move player unit_id plot_index` requires a ready human and the full
  current unit ID. The local driver checks readiness and path duration
  because the XP2 Move To operation can also accept a future destination.
  Only paths arriving this turn are sent. The operation goes through
  [unit operation requests](unit_operations.md), message delivery and
  [Move To](skip_turn.md). Preview and execution use the same formation,
  terrain, ownership and map occupants. Placement updates the live map
  container and the layer-zero counts. Activation restores each owner's
  movement and checks the same unit operation queue.
* `improve player unit_id index` sends the [Build Improvement](builder.md)
  operation for the Builder's current tile. A Farm (0) on ordinary owned land
  adds one food. Two Farms assigned to a city give one housing. A Mine (1)
  on owned rough land requires Mining (short technology 0) and adds one production. Building
  ends movement and consumes a charge. The final charge removes the Builder
  from the map and `unit` returns −1 while the roster retains the delayed death.
* All land is visible. Each Builder has three charges and two movement
  points (512 Q8). Plots 501 and 523 cost two points to enter. Other land
  costs one, including both capitals under the city cost cap. Both players
  enforce borders at peace. Synthetic terrain, costs, visibility and the
  Builder row are scenario inputs. The session has no other improvements,
  other unit orders, expulsion after annexation, sight updates or combat.

The [three definition getters](functions/hotseat_units.tsv) read signed
32-bit fields in the pinned Linux XP2 ELF. The terrain rule calls the
movement getter at `0x2bed651` and initialization reads build charges at
`0x2c26ec8`. The unit base movement query ends in the definition getter
at `0x2c27a81`. The scenario resolves this last value during unit creation.
The commands and connections in `src/Simulation/Hotseat/Units.cpp` are local glue.
The research starting points were `c6-re/docs/linux-unit-placement.md`,
`linux-unit-restore-movement.md` and `linux-move-to-native-contract.md`.

## Evidence

The two [native accessors](functions/hotseat.tsv) return the existing
research and civic queues by reference. The pinned Linux XP2 ELF returns
the addresses of the members at offsets 0xc8 and 0x3f0 respectively.
The session, command syntax and scenario bindings are local code.

`tests/GameCore/Game/Instance.cpp` checks 15 turns of computed gameplay, including 30
border choices, completed buildings, research and civic progression,
worker locks on newly acquired land, focus changes, rejected orders and
forced overflow cleanup. A second scenario sets treasury balances to test
purchase thresholds, changes in land prices and building unlocks after
research. These are synthetic checks.
The paired three-turn check varies the first human research order, checks
barbarian ownership immediately before and after activation, and compares
the gameplay stream. The catalog test checks first-turn free grants.

`tests/GameCore/Player/Processor.cpp --trace` compares this driver with the
external-decision fixture at the 42 boundaries where both queues are empty.
`tests/turn.py` checks all 54 fixture observations against the six-round
Plantation capture, including twelve pending NPC completions supplied
externally in that run. These are passes 1 and 3 after player 1 ends
each round. For the autonomous driver the test observes priority 4 inside
each of those twelve activations. It checks the active owner, AI work,
human readiness and absence of a queued completion before the first update
returns. This archived comparison covers scheduler fields only. It provides no original-engine check of autonomous choices or RNG.

`tests/Simulation/Hotseat/Units.cpp` checks signed definition reads, first placement,
movement by both humans, rejected orders, occupied destinations and
restoration across six rounds. It compares scheduler output and all three
random streams with an otherwise identical unitless session. The inputs
and expected results are synthetic. No native run was used for these checks.
