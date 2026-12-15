# Turn processing and phases

The C++ `Processor` models the scheduler for a roster of up to 64 players.
When no major civilization survives, processing stops before the end-turn broadcast. The sequential hotseat fixture begins on turn 1 with humans 0 and 1
and nonhumans 62 and 63. The human who just finished remains the local player
through NPC activations. A new human activation becomes decision-ready on a
subsequent update.

## Using the processor

Fill the 64 slots of `Processor::players` by player ID. Keep valid slots for
eliminated players. Call `Update` to start the game, then process queued
messages or call `Update` until `GameCore::Exports::Context::PlayerDecisionReady`
permits a human decision. That helper follows the capture driver's decision
check, which requires the local human's activation to be complete and all
six processing flags clear. It reads the live message queue and the
processor's `IsAiProcessing` query. Individual action checks remain separate.
`RequestEndTurnIfReady` submits the local human's End Turn through the
configured broadcast callback. A true return reports submission only.
Delivery may still reject a paused or duplicate completion.

Use `ExecutePlayerTurnComplete` for a checked local request. It invokes an update
and pending diplomacy processing, then repeats those steps once if automation
has reactivated the sender. Standalone `Update` calls correspond to the
processor itself. The caller handles any outer game work after those calls.
`BeginTurn` and `EndTurn` are low-level operations. `Update` calls them at
the relevant boundaries.

Implement `TurnEffects` for the world, player managers, notification blocker
query, policy work, automation and diplomacy. `BeginWorldTurn` handles the
begin signal. If `TurnEffects::world` is unset, supply world upkeep there too.
`EndWorldTurn` represents the end signal. Queue NPC commands and outbound
game completions externally. Deliver pending messages after the processor
returns. The processor stores no callback references or RNGs. Callbacks
must preserve the roster and avoid reentrant scheduler calls. Exceptions from
effects have no rollback guarantee. Integrating this state and the queue
into `Game`, snapshots and the CLI is separate work.

## Game-owned world turns

For the five-argument [XP2Game constructor](game_components.md), call
`owner.state->BindWorldTurn(turns, host)` before updating the owned
processor. The optional `Simulation::World::Effects*` supplies missing manager calls,
gameplay queries and subscribers. Without a host, missing callbacks do
nothing, optional lookups return empty and unresolved predicates return
false. The game supplies the gameplay stream, map component count, current
turn and living major order. A different processor rejects the binding
before starting a round. This guard is local.

The [game registry](../include/Simulation/Components/Game.hpp) owns the
Great People and Heroes managers. Keep borrowed rule data, player records
and the city transfer world alive through teardown. Congress connects to
`owner.state->world.congress` during initialization. Quests use the game
RNG. Use the registered climate manager for
random events. Register feature and river adapters in the map registry.
The Route, Terrain, Territories and TerritoryBuilder slots can use
`GameCore::Map::Component::IInstance` directly. The pinned Linux XP2 relocations at
`0x3ae2518`, `0x3b05678`, `0x3af3dc8` and `0x3af3c58` all select the
empty base call at `0x2a426a0`. Other unbound map slots use the host.

The ordering follows `c6-re/docs/linux-turn-progression.md` and the
pinned XP2 instructions at `0x2a0c460`, `0x2d77fa0` and `0x2a480e0`.
Each manager lookup uses the registered index at its call site. A
religion or event adapter can borrow separate world records. Quest
cleanup uses the manager's own records. The host still provides player
effects, missing definition inputs and any unsupported manager work.
See the [function records](functions/world_turn.tsv) for the map
queries and registration and edit calls. The adapters and the binding
method are local.

The [two-player test](../tests/Serialization/GameStream.cpp) runs an advancing turn
through the processor. It checks map expiry before climate, route cleanup
before timeline selection, pantheon priority in allocation order, quest
archival, grievance decay, an era change and emergency cleanup before
Congress. Replacing the heroes adapter during economic recalculation
affects that same turn. A duplicate begin leaves the next route intact.
The direct world calls check updated player lists after elimination,
disabled capabilities and a weighted no-event result. Seed 3 yields
`0xc5531b80` on the timeline draw and `0x1bc3e5b9` on the event draw.
The Great Person selection marks gameplay RNG changed before the timeline
report. Other nested draws through borrowed RNG references mark it on
exit from world upkeep or the Congress phase callback. Intermediate
archive visibility for those draws remains unverified. These are
synthetic tests with no original engine comparison.

The [victory checks](victory.md) use `GameCore::Game::Signals::turn_started` after
the begin report and `turn_ended` after the end report. The player manager
dispatches `player_turn_start` once on first activation before calculating
score. It resolves the owner through the roster or diplomacy state.
With neither binding the processor uses the world game and the active
slot. Leave these signals to the processor when supplying external hooks.

## Work and decision readiness

The [readiness records](functions/turn_readiness.tsv) use the pinned XP2
library. In the hotseat driver, NPC controls call `ProcessAi` and
`EndAiProcessing` to increment and decrement the signed outstanding work
count. The archived fixture supplies this count externally. At `0x2667960` only a positive count
means work is pending. With no work, `IsAiProcessing` returns false immediately.
A positive count normally returns true, even with no active NPC.

At `0x2661bc0` the single-player exception visits the diplomacy manager's
`ever_alive` list, including eliminated players. Keep that list and participant
control types current. The processor synchronizes participants when turns
activate and deactivate. For each active nonhuman, XP2 first looks for a
pending statement in either direction or an open session involving **any**
nonhuman. It then checks actions and deals for the active player. The deal
query discards the direction and checks outgoing deals and matching
notifications. Any match returns false without processing diplomacy or
clearing the work count. Multiplayer skips these checks. Without a bound
manager the simulation uses valid slots and `TurnEffects` predicates.

`GetFirstTurnActiveHuman` scans living majors in player manager order, even
before the activation event runs. At `0x2b5c990` the sequential human count
instead scans turn order. The requested slot ends the scan only when its
raw activation flag is set. The restricted count includes only other living
sequential humans who are inactive with that flag clear. At `0x2b5c8f0` the
timer ignores the requested ID and reads the first living player. For that
inactive player with wait time enabled it multiplies the base limit by the
unrestricted count, using one for zero. The product wraps at 32 bits.

The [turn tests](../tests/GameCore/Player/Processor.cpp) inject a pending delegation and deliver
an invalid response followed by the matching response. The latter queues
an update that finishes human activation. This single-player case, the
query edge cases and timer arithmetic use synthetic inputs. The six-round
hotseat comparison checks the readiness flags against the archived trace
with the work count supplied by the fixture. The autonomous driver
compares the [queue-empty boundaries](hotseat.md#evidence).

## Restoring the scheduler

Use `Processor::Write(out, effects.world)` for the XP2 processor record.
Supply the full, densely indexed turn segment catalog in
`processor.segments.indices` and its flags in `disabled`. The bound world's
Congress flags take precedence for matching hashes, as in phase traversal.

Start with initialized players and configuration. Call
`Processor::Read(in, config, effects.world)`, then
`Processor::InitializePostLoad(config, effects)` once player instances and
their living order are available. Supply the game turn, local player,
player activity, blocking states and dynamic mode eligibility separately.
The active count must agree with those instances before the next update.
RNGs, the message queue, autoplay and the outer save format remain external.
The CLI snapshot format is unchanged.

| Record | Version and behavior |
| --- | --- |
| Game, `0x2a0b120`, `0x2a0b1c0` | Version 2 writes both 64-word arrays, the global AI turn, round completion, advance and new game, then the player and phase records. Older reads clear new game. |
| Player, `0x2b5a620`, `0x2b5a6f0` | Version 2 writes six arrays of 64 one-byte flags, three arrays of 64 unsigned counters, the active count and the first-human flag. Older reads skip the game completion array and retain its previous contents. |
| Phase, `0x2a54690`, `0x2a547c0` | Version 3 writes phase index and time limit, a counted list of segment hash and disabled flag pairs added in version 2, then the last valid segment added in version 3. Older reads preserve omitted fields. Supplied phase definitions are filtered and sorted again after reading. |

The segment list resets all flags before reading. Removed definitions
consume their saved flag, repeated hashes overwrite the same slot and
index zero is writable during load. At `0x2d51af0`, the last segment can be
a collection index or an existing type hash. The writer tries an index
first. Reading at `0x2d4fa00` resolves the hash to a current index, using
−1 for a missing definition. The result can differ from the hash held by
an uninterrupted scheduler. Truncated input throws locally after earlier
field assignments.

At `0x2a0b390`, matching current and last configured phase types skip all
migration. On a change, the lowest active sequential human ID stays active.
Other active sequential humans deactivate and queue for another activation.
In play by cloud, later sequential humans also queue when needed. If new
game, advance and round completion are all clear, pending simultaneous
humans activate in living order. The processor then updates configuration
and reports the last phase type change through the host.

The [function records](functions/turn_stream.tsv) refer to synthetic tests
based on instructions and version constants from the pinned Linux XP2
binary. The handoff test saves at player 0's decision, restores into a
fresh fixture and compares the queued completion and player 1's next
decision with uninterrupted play. These checks use inert gameplay hooks.
No native save capture or engine run verified the processor stream.

## Linux XP2 evidence

RVAs refer to Steam build 15296837, Aspyr 1.0.12.9,
`libGameCore_XP2.so` SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The following rules come from its instructions and symbol relocations.

| RVAs | Behavior in this subset |
| --- | --- |
| `0x2a0b240`, `0x2a0c430`, `0x2a0c9d0`, `0x2a0d4a0–0x2a0d4c6` | Initialization sets identity order and the new-game flag. Turn processing exposes the round-complete flag. A new round starts on a new game or when both completion and advance are set. |
| `0x2d27b50`, `0x2b5b840`, `0x2661ba0` | The completion message checks ID range, paused humans and duplicates. The setter marks the player complete and calls the same living sender's manager once per valid slot, including eliminated slots. The game update runs the processor before pending diplomacy. |
| `0x2a0cb70`, `0x2a0c0c0`, `0x2a0c2b0` | Clear the update flag, handle a new turn, then update players before selecting deactivations. The first human on a new turn yields immediately. A continuously active NPC runs at most 100 iterations per update. Either completion bit or a finished NPC can cause deactivation on this path. |
| `0x2a0bf90`, `0x2b5bce0`, `0x2b5bbf0` | Scan valid slots in turn order. `NeedsSequentialActivate` first checks `NeedsTurnActivate` (alive, inactive, activation pending), then excludes simultaneous turns. The hotseat path supplies false for `IsSimultaneousTurns` (`0x2b316a0`) in its fixed sequential phase. |
| `0x2b5c890`, `0x2b5adc0` | Activation clears the player's completion bit and schedules the activation event. Hotseat changes local player only for a human. |
| `0x2b5bbc0–0x2b5bd00`, `0x2b316e0` | The active-complete query tests active and no activation update needed. The separate active-and-updated query explicitly requires a living player. |
| `0x2b5c720`, `0x2b5ac00`, `0x2b5acb0`, `0x2b5bd70` | Clear first-activation and event bits before the activation callback. Increment unsigned phase, turn and AI update counters after player work. Invalidate the blocker on the first phase update and refresh it unless complete. |
| `0x2b5ad20`, `0x2b5b1a0`, `0x2a0cae0`, `0x2a54880` | Clear active before automation. Successful unready during deactivation suppresses a second activation event. The tactical phase revisits outstanding automation before it ends. |
| `0x2a0ca90`, `0x2a0c750`, `0x2b5aa00`, `0x2a54870` | Phase end precedes round end. Set advance and completion, end living players' turns, clear phase to −1 and signal the ending turn. The turn number stays unchanged. |
| `0x2a0c460`, `0x2b5a8c0`, `0x2a54860`, `0x2d77fa0`, `0x2a0c9e0`, `0x2b5ab10` | Report the upcoming turn (0x1e39e493) before player upkeep. Begin players in slot order and then increment the 32-bit turn number if advancing. The virtual world call resolves to Game Instance DoBeginTurn. Begin the enabled phase, reset phase counters and activate the first player before clearing round flags. |

The base gameplay data in `turnphases.xml` describes the sequential phase.
`expansion2_turnphases.xml` adds three sequential World Congress segments
in orders 1–3 after normal play at order 0. When supplied with loaded rows,
initialization selects the configured network phase type in network modes
and `TURNPHASE_SINGLEPLAYER` in local modes including hotseat. The processor
sorts matching rows by signed phase order. Equal orders retain input order,
which is unverified for large tied groups. Without a catalog the processor
keeps its supplied phases, defaulting to `TURNSEG_SINGLEPLAYER`.
Synthetic tests cover mode selection, unresolved segments and activation
with one of the three Congress segments enabled. Phase traversal reads live
Congress flags when bound and falls back to the processor's segment map.
The current index stays on the old phase when the definitions run out.
Begin and end of the round reset only the current index. The last valid
segment hash survives for the next begin signal.

At `0x2a55010` the phase time limit uses independent maxima for city and
unit counts across living human majors. A strategic blocker from the
three queried types adds 30 once. Missing segment data allows all commands
and yields a zero time limit. Bound notification managers supply these predicates. Unbound players use TurnEffects.
Player activation runs [power conversion](power.md) during resource maintenance
when the power manager is bound. Timer expiration and asynchronous jobs remain external.

At `0x2a0bef0` each human at war with other humans loses simultaneous
eligibility in dynamic mode. Each phase begins with simultaneous activations
in turn order, followed by at most one eligible sequential player. Network
mode prioritizes sequential NPCs before phase selection. Use the active bits
or count with simultaneous turns. The single-player convenience query
`ActivePlayer` rejects multiple active slots. Multi-phase, dynamic and
network-priority cases have synthetic tests only. The API rejects unsupported
rosters and inactive senders. Turn numbers wrap at the signed 32-bit boundary. These are local checks.
Stock ignores some invalid messages and has no equivalent active-sender guard
in the inspected message handler.

## Reopening a simultaneous turn

The original send path checks the outgoing message property before sending
the original operation. Call `HandleSendTurnUnready` with that property
and the same send delegate. A true result means that a separate unready
message was sent first. The caller still sends the original operation
on either result. The send and execution checks use distinct request
subtypes and both require phase permission and engine approval.
`PlayerTurnUnready::Execute` checks eligibility again, clears turn
completion and restores the player's activity before reporting. The
host owns message transport. These tests use an in-memory queue.

The two checks follow `c6-re/docs/linux-gameplay-oracle-scope.md` and the
pinned entry points at `0x2d24090`, `0x2d281c0`, `0x2b31700` and
`0x2b5bb00`. The direct ID overload at `0x2b5b8d0` permits ID 64 in
the native comparison. Bind the initializer's scratch turn to
`TurnEffects::scratch_turn` to forward that ID for phase and engine approval.
An unbound scratch slot fails locally. The message handler itself rejects 64.

## Player selection and pending diplomacy

The manager supplies living players in allocation order. Standalone fixtures
default to slot order. The separate 64-entry turn order determines who
activates next and the order of deactivations. Keep both lists current.

* At `0x2a0c0c0` the first active nonhuman preempts all other work. Otherwise
  the scheduler marks global AI processing once per round (`0x2a0beb0`), sends
  an extra request for local slot status 4 on every pass, and checks each
  living player's initial processing (`0x2a0b2e0`). Only active players with
  a nonzero excluded count at offset 8 of UnitCounts defer this last mark.
  Global notification precedes its timestamp write. The local one follows it.
* All active humans and at most one inactive player can run in one pass.
  Auto player mode suppresses that inactive work. The initial human yield
  occurs after selection, before any player update.
* At `0x2a0c2b0` either explicit completion bit clears auto player mode.
  Otherwise a done nonhuman validates pending diplomacy. Single player
  waits for statements, actions, deals or statements matching control type 1
  and direction 1. At `0x2a0d280` the scheduler waits for AI jobs and also
  yields for open sessions before repeating an NPC pass. Hotseat is a
  multiplayer mode (`0x28e4cf0`, `0x28e4d70`).
* The job wait also follows a sequential handoff or an end-turn broadcast.
  The phase-change result from `ActivateNextPlayer` determines whether to
  repeat. A new phase runs immediately, even after processing a human. A
  sequential handoff yields. The outstanding automation count and ID list
  at `0x2a0cfe5` and `0x2a0d004` feed diagnostics only.
* These branches have direct synthetic tests. The archived replay supplies
  NPC decisions. The scheduler refreshes the bound upkeep turn at activation
  so score and culture use the current round.

## World startup

Assign a borrowed `WorldTurnManager` to `TurnEffects::world` for XP2 upkeep.
Construct it with the game's gameplay `Random` by reference and a
`Simulation::World::Effects` implementation. Populate temporary routes, Great People
timeline status, player religion, quest records, event settings, volcanoes
and Congress state from the same game. Keep them live across calls. The
host supplies living majors in manager order, stable during each pass.
The world manager runs after the signed turn increment and before the
begin report and signal at `0x2a0c6d6–0x2a0c71c`. A failed callback stops the
sequence and leaves earlier mutations in place.

The XP2 override at `0x2d77fa0` starts with map upkeep and ends with a tail
call to Heroes. The base implementation at `0x2661e40` returns immediately.
The order agrees with `c6-re/docs/linux-turn-progression.md` and the XP2 ELF
dispatch targets recorded in `target/inventory/dispatch.tsv`. Each row
below follows the previous row synchronously.

| Stage | Evidence and behavior |
| --- | --- |
| Map, climate | `0x2a480e0` checks the live component count before every index. Assign the [river and feature managers](map_turn.md) their indices in the host map. Each bound manager runs at its own index and other components use the host callback. A bound [climate manager](climate.md) snapshots fuel consumption before trade and supplies the emissions delta and average used to award Congress favor. |
| Trade, Great People | `0x2c05960` and `0x2c05990` clear temporary routes in reverse order and signal once only if the old count was nonzero. A bound trade manager supplies live previews. Isolated fixtures use handles. `0x29cf480` marks the timeline initialized after its callback returns, checks [guarantees](great_grants.md) with both IDs −1 and checks lapsed claims. When the grant manager is bound, a qualifying player receives a unit before claims lapse. |
| Religion, quests | `0x2a160c0` resets the pantheon turn owner. Among living majors without a pantheon, skip the previous owner and keep the first highest signed Q8 balance, even if negative. If none qualifies, restore the previous owner if still without a pantheon. `0x26a7710` calls `0x26a7720`, which archives then erases state 2 and erases state 3 without archiving. |
| Random events, fallout | `0x2a0f470` gates events on capability `0x72ce2afb` and the inclusive turn `game_start + RANDOM_EVENT_START_TURN - 1`. Continue existing climate events, check volcanoes, compile and log candidates, then choose if nonempty. Apply only a non-sentinel type. Send climate notifications even for an empty list. `0x29a8670` updates [fallout](fallout.md) before reactor ages. End-of-turn unit damage reads the same map. |
| Relations, eras, emergency, Congress | Bound [relations](relations.md) update alliances and grievances. Congress reads signed grievances after decay. A bound [emergency manager](emergency.md) advances the shared Congress entries before the favor pass. Its player-start subscriber runs on the first activation, at the begin signal (signal offset `0x990` at `0x292af96` and `0x2ba0b86`). Bound game eras advance before Congress reads the era. `0x2c4a600` reads the era before awarding favor. Capability `0x7237dec9` enables favor and both counters even before the initial era. Once eligible, a special discussion takes precedence over a due regular session. Only a regular session resets its counter. Resolution starts disabled in every case. |
| Economy, heroes | `0x26472b0` forwards to economic recalculation. Bind the [monopoly manager](monopolies.md) for resource control and ownership. The Heroes tail call at `0x2d7805f` collects optional logging data. [Hero unit effects](heroes.md) run later at the end of the player turn. |

The [era manager](eras.md) updates the shared technology, civic and Great People era.
The player reads the age and its starting turn during culture, then recalculates
the personal era later in activation. The two era indices can differ.
The synthetic `test_era_quest_trade` runs four world turns. It binds the
[quest manager](quests.md) to the world's records and gameplay stream, subscribes
it to the era and route-start signals, then checks the quest draw, Congress
opening, rejection of an invalid route, one free envoy and next-turn archival.
Supply the subscribers for other quest types and contacts.

Random events and Congress query the bound [capabilities](capabilities.md)
manager on each world turn. Without that binding they use the host's enabled
flags. Congress uses the resolved turn segment indices and disabled flags. The
setter at `0x2a55380` ignores index zero. The getter at `0x2a54f90` reads it
and treats an invalid index as disabled. Provide the game-speed-adjusted
session interval and either a live [Congress manager](congress.md) or the
discussion predicate, per-player favor rates and balance change callback. `0x2c4a830` uses the arithmetic right shift in
`FixedPointT<8>::AsInt` at `0x1fccdb0`, including for negative fractions.
The phase processor consumes the disabled bits after this pass.

### Event draws

The gameplay stream follows `c6-re/docs/linux-rng-inventory.md` and the
`GetRandNum` reference at `0x3b1c648`. Volcano activity uses the virtual
slots resolved at `0x3b04b10`, `0x3b04b18` and `0x3b04b28`. A normal volcano
is active from a positive activation turn. Natural wonder volcanoes always
count as active for the percentage. They never enter the normal selection
pool. `0x2a0f590` can draw to change status and then draw again to select a
normal volcano. Deactivation can select past the named subset because the
bound counts unnamed active volcanoes too. Both transitions report a true
flag. Only living majors with the plot revealed get a notification.

A bound [event manager](random_events.md) compiles the candidate list and
applies the weighted result using its own climate manager, the world RNG and
the bound river and feature managers. Supply the realism percentage. With
no manager the host supplies the ordered event and weight vectors. Weight entries carry their own indices. `0x2a0f990` uses
`0x263ce80` and `0x263ef30` to draw with the low 16 bits of the total weight
and subtract signed 32-bit weights until negative. Even a zero bound
consumes a draw. A malformed index throws locally after that draw.
A bound [weather manager](weather.md) advances existing events before
volcano selection and delivers grouped notices after event selection. The
three-turn storm fixture checks a delayed notice, two eastward moves,
expiration and seven gameplay draws. The host supplies visibility, reports
and either a [damage manager](disaster_damage.md) or a damage callback. The three-turn sea-level fixture starts with
no event. Unit fuel use then reaches the threshold and floods a coastal
improvement. A second turn at that threshold leaves event history unchanged. Native dirty tracking, logging text and
localization are outside this model.

The [world function records](functions/world.tsv) identify the direct
tests. They use synthetic inputs to verify changes to state, draw counts,
seeds, callback failures and the processor boundary. The archived handoff
fixture leaves the manager unbound. It provides no comparison of the new
world behavior against a live engine.

## Ordered player activation

Bind the owner's `GameCore::Player::TurnManager` to `TurnEffects::managers[player]`
or call `DoTurnActivate(first)` from the external activation hook.
The manager borrows the live
[unit and formation state](movement.md) and an `ActivationEffects` provider
bound to the same player. The provider executes each remaining manager,
signal, report and operation callback synchronously. It also supplies live
city records, processed flags and the player containers' iteration order.
City and unit passes refresh the order on each iteration. Preserve the
visited prefix and the current object's identity during its callbacks.
Every visited unit and formation must resolve. Formation order and storage
must remain stable throughout the formation pass.

The ordering comes from the XP2 instructions and ELF relocations at the
sites below, checked against `c6-re/docs/linux-turn-progression.md` and
`c6-re/docs/linux-unit-turn-upkeep.md`.

| RVAs | Behavior |
| --- | --- |
| `0x2b5ac70`, `0x2ba0b60–0x2ba0bb1` | The caller passes the saved first-activation bit. On first activation dispatch the begin signal, calculate score with false and check barbarian status. `IsBarbarian` at `0x2b31590` compares the civilization level with `0xd959ec24`. |
| `0x2ba0bc2–0x2ba0d02` | Nonbarbarians run research before tax, then deals, culture, religion and the other ordered player managers through stats and logging. Player cities and units have their own manager calls here. |
| `0x2ba0d12–0x2ba0d33` | All first activations run eras, forced unit rebase (placement slot +0x78 to `0x2bef9a0`) and improvement captures. |
| `0x2ba0d90–0x2ba0e80` | Skip missing cities. Collect IDs with a transfer target after city activation at `0x2ba0dd9`. Look each up again in encounter order. Skip missing or ownerless cities, otherwise pass the current transfer target to `0x2ba10b0`, even if it became −1. |
| `0x2ba0e92–0x2ba0ec1` | Recheck barbarian status before resource maintenance, resource notifications and the trade capacity notification. |
| `0x2ba0f4b–0x2ba0f8b`, `0x2ba100b` | For each unit the stock virtual calls restore movement (`0x26af6c0`), restore attacks (`0x26af860`) and check operations (`0x2da1960`). Check promotion notification and clear processed. Then restore each formation once via `0x293d190`. |
| `0x2c27eb0`, `0x2c27f70` | Attack restoration uses the live maximum. A changed count reports `0x35597c21` after assignment. A processed flag change reports `0xd70ba51f` only when setting true. |
| `0x2ba103e–0x2ba1077` | End the first activation with a signal. Every activation dispatches the continuation signal, invokes the external influence map through `UpdateInfluenceMap` at `0x2b31a80` and calls AI Control with true. |

The enclosing processor sends `0x8953f126` at `0x2b5ac93` after the manager
returns. `TurnEffects::ReportTurn` supplies the synchronous recipient.
At `0x2b5ad20`, automation can reactivate the player. A reactivation clears
the event flag again and reports subtype `0x07085d90` with a false first
flag. Ordinary deactivation runs the manager and sends `0x6c4dc5c4`.
`SetTurnActive` at `0x2b5adc0` skips unchanged values and updates the active
count and automation flag before choosing local or remote reporting.
Initialize the count consistently when constructing an already active roster.
In hotseat, local player selection precedes the report. Disabling hotseat
leaves local selection external.

`UpdatePlayer` at `0x2b5c720` calls AI control alone when the player is
inactive. This entry point supports explicit calls outside the active-player
loop. The three update counters are independent unsigned words read at
`0x2b5bd10`, `0x2b5bd30` and `0x2b5bd50`. Completion, game completion and
automation use separate arrays at the native level. The game completion
setter at `0x2b5bba0` always returns true, even for an unchanged value.
These paths follow the supplied XP2 machine code and
`c6-re/docs/linux-turn-progression.md`. Direct tests check event order,
counter wrap and unchanged state. Platform diagnostics are excluded.

The manager makes no direct RNG draw. Nested gameplay, subscriber effects,
policy choices and their draws depend on the provider. These tests use a
synthetic provider, including a draw during research, and check callback
order, mutations during iteration, both barbarian checks, unit and formation
state and reactivation. The archived handoff fixture below still supplies
its own activation hook and gives no native comparison of this upkeep.

## Verification

`tests/GameCore/Player/Processor.cpp` checks the handoffs, activation predicates, counter wrap,
callback ordering, rejected requests, automation and phase transitions. It
uses injected effects to check that a change to a city and a gameplay RNG
draw happen once when requested. Other tests check all three local streams
and city state remain unchanged with inert world hooks.

`tests/turn.py` checks SHA-256 pins for the twelve readiness files and the
event log under
`c6-re/artifacts/linux-plantation-luxury/native-1`. The test compares the continuous
six-round C++ fixture with a second pass that reloads the processor before
each of twelve human completions. It checks that both traces agree, then
compares the reloaded trace with 54 archived boundaries. It checks the
turn, phase, local and observed players, target activity, activation status,
processing flags and player decision readiness. For the twelve pending
observations it also checks the queued NPC owner and counts policy returns
before message execution as a proxy for updates. The archived policy queued
one completion and returned another 99 times before delivery. The C++ test
supplies the same external decision. It delivers player completions through
the [message manager](messages.md) and reads pending status from its queue.
The fixture excludes unit legality,
research and civic choices and all underlying world effects.

```sh
C6_RE_DIR=/home/phulin/c6-re cargo nextest run --locked --run-ignored all --success-output immediate -E 'test(=captured_turn)'
```

The separate `c6-re/evidence/linux/small-player-turn-31769.json` confirms
the one-update gap between human activation and readiness. It reports equal
known RNG owners across that handoff and an incomplete RNG inventory. No
live engine was run for this work. The six-round comparison establishes
agreement on scheduling fields with externally supplied policies. Full
world state, all RNG streams and command legality remain unverified.

## Player manager integration

Bind a `PlayerUpkeep` from `GameCore/Quests/Upkeep.hpp` to `GameCore::Player::TurnManager::upkeep`.
The scheduler sets `turn` before activation. Set it manually for standalone calls. When `scoring` is bound, a first activation
calculates the [score](score.md) after the begin signal and before the
barbarian check. The Granary fixture scores seven points, then nine on
the next activation after gaining a building and a citizen. The
nonbarbarian path at `0x2ba0b60` then calls
research (`0x2b8a950`), tax (`0x2b99d30`), culture (`0x2a71e10`),
influence accrual (`0x2b207a0`) and resource collection (`0x2b6e2d0`).
Building maintenance (`0x2b6eee0`) uses the later barbarian check after
city transfers. These six steps replace the corresponding `Run` callbacks.
Bind `deals` to run [deal upkeep](deals.md) at `0x2c75470` between tax and
culture. Use the same TreasuryInputs as the treasury so the final payment
is collected before a deal expires. Bind `faith` to run
[religion](religion.md) at `0x2b5f430` after culture. Its inputs reference
the world's pantheon and faith state. Unbound steps still call `Run`.

The registered Great People manager uses the gameplay random stream
for timeline selection and the current candidates for lapsed claims.
Standalone turns can bind `WorldTurnManager::great_people` directly. `PlayerUpkeep::great_people`
provides the matching points manager and yield IDs. Earned-person
modifiers are refreshed at each yield step. Religion reads the previous
round's unused points before the [points manager](great_people.md)
records the current round.

Bind `unit_activation` to reset per-turn climate totals before extraction.
[Unit maintenance](unit_activation.md) charges the newly available stock,
records emissions and sets strength reductions before [governors](governors.md)
and [trade](trade.md) run. The later capacity check sees building charges
and resource notifications. Bind `unit_start` on the player manager to run
operation and promotion checks between restoration and the processed flag
write. Bind `completion_cities` for forced or timed completion to clear
overflow in idle queues. The same trade manager can supply world preview
cleanup, player upkeep and city yields. Keep its city and unit views current.

The binding borrows the player's current managers. Supply live city
views in `science.cities` and `culture_turn.yield.cities` in owner order.
These views override the resolved yield arrays. Each treasury and faith
city record can also bind the same `CityYields` through `rates`.
Each manager reads the yield at its own call site. Refresh yield inputs,
contexts and spans when their sources change. An earlier callback can
update a later input during the same activation. In particular, a building
completed during city activation can incur maintenance that turn.
`test_managed_upkeep` checks these transitions with synthetic inputs.
Culture uses the live sources and optional tourism and policy bindings in
`culture_turn`. Keep its policy context on the same game turn as the owner.
Bind `levies` for [suzerain sight and levy expiry](dismissal_commands.md)
around influence accrual. Technology notifications and the other omissions
documented by the individual components remain open.

## Turn completion delivery

`PlayerTurnComplete::Execute` (`0x2d27b50`) accepts resolved messages.
Out-of-range players return immediately. A paused human causes synchronous
report `0xa7b85261` before the duplicate check. Duplicates return without
updating. There is no additional active-player gate in this function.
`Processor::ExecutePlayerTurnComplete` retains the standalone driver's
stricter validation for local requests. `GameTurnComplete::Execute`
(`0x2d232b0`) checks the advance flag first and sets the separate game
completion flag. Both delivery paths run `GameUpdate` (`0x2661ba0`) once
and repeat if the sender is still active after pending diplomacy.

`SetTurnComplete` (`0x2b5b840`) calls the sender's hook once per valid
slot on true, retesting whether the sender is alive before each call.
Bind the hook to `GameCore::Player::TurnManager::DoSetTurnComplete` (`0x2ba17b0`)
and pass the sender's live `PlayerCities`. The cities hook (`0x2a5b640`)
only removes unassigned overflow (`0x2a5b570`) for forced and timed-out
human turns. Pass non-null queues in city order. A null front, including
on the const path at `0x1fe5090`, triggers `ClearOverflow`.

These paths were checked against the pinned XP2 instructions and
`c6-re/docs/linux-turn-progression.md`. The tests exercise synchronous
hooks, rejected messages, repeat delivery and mutations in those hooks.
Network transport and unavailable in-range player objects remain outside
this model.

## Unit automation and returning control

The pending ID list follows the living roster and includes players whose
game turn is complete. The count optionally skips those players. Ordinary
turn completion alone has no effect on either query. During automation the
processor exposes the current player ID to unit and host callbacks. It
clears the ID before asking to return control.

Supply `TurnEffects::automation[id]` in player unit order. An empty bound
roster still performs diplomacy and engine queries. XP2 clears each operation
timer before the front handler checks automatic activation. A human who
already completed the turn can regain control when a pending order ends
and the unit is ready with an action left. Readiness checks other members
of the formation. Cycling uses placement, remaining whole moves, and command
and operation availability. The host supplies those queries.

The unready reasons in priority order are single-player diplomacy
(`0xfc731e25`), the non-network engine request (`0xd60b7e54`), and unit
attention (`0x05006dda`). Successful approval clears completion and
reactivates the player without another activation signal. See
`test_unit_automation` and the operation checks in `tests/GameCore/Unit/Operations/SkipTurn.cpp`.

## From player deactivation to round completion

The XP2 ELF and the call edges in `target/inventory/edges.tsv` confirm the
order in `c6-re/docs/linux-turn-progression.md` and
`c6-re/docs/linux-unit-turn-upkeep.md`. The [activation records](functions/activation.tsv)
list the direct manager tests. The [scheduler](functions/units.tsv) and
[round records](functions/world.tsv) cover the enclosing calls.

A bound manager handles begin, activation, active updates, deactivation and
end for its own slot. Other slots keep their original callbacks. The [AI controller](npc.md) handles
active and inactive processing when bound. Other AI calls use the host.
Completion decisions, automation and the city overflow hook can use
`TurnEffects` callbacks. Keep the manager's civilization level
consistent with the roster. The owner supplies the live human flag.
The callback `deactivate_ai_control` denotes `DoTurnDeactivate(true)`.

| RVA | Synchronous work |
| --- | --- |
| `0x2ba1750`, `0x2ba16c0` | All owners start AI Control at player begin. Active updates call AI Control only for a nonhuman. |
| `0x2ba16f0` | Record [diplomatic visibility](contact.md#visibility-history) only at major level `0x253718b0`. Then deactivate AI Control, cities and resources, including for barbarians. Successful automation reactivation bypasses this path. |
| `0x2ba1770` | End units, then cities, then culture. This runs at the global round boundary, after all deactivations. |

Bind `GameCore::Player::TurnManager::upkeep` for the stockpile cap at `0x2b70290` and the
culture completion flag reset at `0x2a736c0`. Bind `city_end` and `unit_end`
independently for the passes below. An unbound dependency invokes the
corresponding external manager step. Visibility recording, AI policies and
their RNG draws remain external.

### City decisions and district healing

At `0x2a5b280` and `0x2a5b290` the city manager collects IDs with either a
conquest or a rebellion origin. It looks each up again, skips lost cities
and reads the owner's human flag each time. For a human, supply the Destroy
request with directive 2 and command Start with no district. The virtual
slot at `0x3ab9b28` resolves to `0x281b1b0`. For an NPC, clear both origins.
The caller resolves the command and all changes to city ownership.

At `0x2a5b190` and `0x28b94f0` every city visits its districts in order.
Missing districts are skipped. A besieged center signals before notification
`0x17ca2d2f`. Besieged, contaminated or pillaged districts cannot heal here.
Other districts receive the negative garrison heal parameter with attacker
−1. `TurnDistrict` borrows the live garrison and outer damage words.
Supply current maxima, the city's contamination result for that district
type, siege and pillage state. Refresh those inputs after changes.
The setter at `0x291f790` clamps before sending event `0xf74afc79` with
the defense subtype and current and previous damage. At `0x291f840` an
attacking nonmajor unable to raze a center leaves at least one garrison
hit point. The adjusted delta must be positive to stamp the damage turn.
The initial city records must resolve in both passes. An invalid initial
ID throws locally.

### Unit end work

At `0x2ba79e0` the water parameter is read once for a nonempty container.
The pass collects previously delayed deaths in encounter order, then
skips other barbarian work. Destruction of the collected units follows
the entire pass. Death requests during a visit can mark a unit for the
next pass. Maintain each ID and its live object until destruction. Preserve
the visited prefix of each order. The code rereads container lengths.

`TurnUnit` borrows the owner's movement, combat and operation records.
Use the same ID in the combat record and the order. Movement supplies the
healing flag to combat and combat supplies delayed death. Keep any other
views of those flags synchronized. Supply resolved human status, healing
inputs, the current location, plot, type and hero metadata, and converted
integer properties. Keep the initial plot alive through damage callbacks.

* Fallout needs positive remaining turns and either no plot property
  `0x170a779f` or a value strictly below the current turn. Water damage
  independently follows on the initial plot. Positive resistance uses a
  float percentage truncated to Q8 before multiplication. Either call
  clears healing eligibility, even when the damage resolves to zero.
* Decrement a positive lifespan `0xb16c65f9` and signal the write. A
  present original value at most one expires the unit, even if a signal
  recipient changes it. The hero notification carries the hero class.
* Apply the improvement damage rule when the current plot differs from
  property `0xa281ca07` or the property is absent. Reread both values,
  disable healing on a match, then set the property to −1. Run hero work
  before healing. Wake a holding human or an unfortified holding AI.
  A healing unit wakes for AI, automation or zero remaining damage.
* ELF slots `0x3ab31b8`, `0x3ab31a8`, `0x3ab31d0` and `0x3aff948`
  resolve to damage, kill, heal and activity change respectively.
  Existing combat rules supply damage and healing. The host supplies
  [improvement damage](improvement_entry.md) when unbound, kill requests, destruction, hero work, subscribers,
  operation clearing and notifications. Localization is omitted.

### Phase reports, timing and delivery

At phase start `0x2b5ab10` requests activation for living humans, clears
all phase update counters and reports the phase. At phase end
`0x2a0ca90` signals first, then `0x2b5abe0` reports the current phase.
At `0x2a0c750` the advance and completion flags become true before
`EndPlayerTurns` (`0x2b5aa00`). The latter starts a supplied timer and
checks slots 0 through 63 for validity and life at each visit. Supply
elapsed seconds and the accumulated AI timer. XP2 truncates seconds times
1000, reads and resets the AI counter, then reports the low signed words
of both values as `0x1be52206`. Invalid timer readings outside the unsigned
64-bit millisecond range throw locally.

After that report, read the local player and broadcast `GameTurnComplete`
even for −1. The message does not request unready (`0x2d233c0`).
`BroadcastGameTurnComplete` receives the resolved value by copy.
Serialization, network transport and the delivery decision remain with the
host. Delivery while advance is true returns immediately. The scheduler
then clears the phase, reports `0x66ade3b3`, signals the ending turn and
runs `Autoplay::EndTurn` at `0x2824910`. Active autoplay decrements a
nonnegative count, requests a stop on expiration and tests the
`AutoPlayEndTurn` script even on expiration. The end signal flag is set
also for inactive autoplay. The processor checks [pending changes](autoplay.md)
both on entry and on exit. The exit check consumes an end signal raised
within the update. A direct `EndTurn` leaves it pending until the next check.

The new paths have direct synthetic tests. The archived comparison keeps
its external player policies and does not verify these gameplay changes,
timer values, subscribers, RNG effects or message transport against XP2.
