# Turn processing and phases

`GameCore::Player::TurnManager::DoSetTurnComplete` is at `0x2ba17b0`.

When no major civilization survives, processing stops before the end-turn broadcast.

## Processor

Individual action checks remain separate. A true return reports submission only.
Delivery may still reject a paused or duplicate completion.

`BeginTurn` and `EndTurn` are low-level operations. `Update` calls them at
the relevant boundaries.

## Game-owned world turns

The pinned Linux XP2 relocations at
`0x3ae2518`, `0x3b05678`, `0x3af3dc8` and `0x3af3c58` all select the
empty base call at `0x2a426a0`.

The ordering follows `c6-re/docs/linux-turn-progression.md` and the
pinned XP2 instructions at `0x2a0c460`, `0x2d77fa0` and `0x2a480e0`.
Each manager lookup uses the registered index at its call site. Quest
cleanup uses the manager's own records.
See the [function records](functions/world_turn.tsv) for the map
queries and registration and edit calls.

Seed 3 yields
`0xc5531b80` on the timeline draw and `0x1bc3e5b9` on the event draw.
The Great Person selection marks gameplay RNG changed before the timeline
report.

The [victory checks](victory.md) use `GameCore::Game::Signals::turn_started` after
the begin report and `turn_ended` after the end report. The player manager
dispatches `player_turn_start` once on first activation before calculating
score. It resolves the owner through the roster or diplomacy state.

## Work and decision readiness

The [readiness records](functions/turn_readiness.tsv) use the pinned XP2
library. At `0x2667960` only a positive count
means work is pending. With no work, `IsAiProcessing` returns false immediately.
A positive count normally returns true, even with no active NPC.

At `0x2661bc0` the single-player exception visits the diplomacy manager's
`ever_alive` list, including eliminated players. The processor synchronizes participants when turns
activate and deactivate. For each active nonhuman, XP2 first looks for a
pending statement in either direction or an open session involving **any**
nonhuman. It then checks actions and deals for the active player. The deal
query discards the direction and checks outgoing deals and matching
notifications. Any match returns false without processing diplomacy or
clearing the work count. Multiplayer skips these checks.

`GetFirstTurnActiveHuman` scans living majors in player manager order, even
before the activation event runs. At `0x2b5c990` the sequential human count
instead scans turn order. The requested slot ends the scan only when its
raw activation flag is set. The restricted count includes only other living
sequential humans who are inactive with that flag clear. At `0x2b5c8f0` the
timer ignores the requested ID and reads the first living player. For that
inactive player with wait time enabled it multiplies the base limit by the
unrestricted count, using one for zero. The product wraps at 32 bits.

## Restoring the scheduler

Use `Processor::Write(out, effects.world)` for the XP2 processor record.

Start with initialized players and configuration.
The active count must agree with those instances before the next update.

| Record | Version and behavior |
| --- | --- |
| Game, `0x2a0b120`, `0x2a0b1c0` | Version 2 writes both 64-word arrays, the global AI turn, round completion, advance and new game, then the player and phase records. Older reads clear new game. |
| Player, `0x2b5a620`, `0x2b5a6f0` | Version 2 writes six arrays of 64 one-byte flags, three arrays of 64 unsigned counters, the active count and the first-human flag. Older reads skip the game completion array and retain its previous contents. |
| Phase, `0x2a54690`, `0x2a547c0` | Version 3 writes phase index and time limit, a counted list of segment hash and disabled flag pairs added in version 2, then the last valid segment added in version 3. |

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
humans activate in living order.

## Linux XP2 evidence

RVAs refer to Steam build 15296837, Aspyr 1.0.12.9,
`libGameCore_XP2.so` SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The following rules come from its instructions and symbol relocations.

| RVAs | XP2 behavior |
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
in orders 1–3 after normal play at order 0. The processor
sorts matching rows by signed phase order.
Begin and end of the round reset only the current index. The last valid
segment hash survives for the next begin signal.

At `0x2a55010` the phase time limit uses independent maxima for city and
unit counts across living human majors. A strategic blocker from the
three queried types adds 30 once. Missing segment data allows all commands
and yields a zero time limit.

At `0x2a0bef0` each human at war with other humans loses simultaneous
eligibility in dynamic mode. Each phase begins with simultaneous activations
in turn order, followed by at most one eligible sequential player. Network
mode prioritizes sequential NPCs before phase selection. Turn numbers wrap at the signed 32-bit boundary.
Stock ignores some invalid messages and has no equivalent active-sender guard
in the inspected message handler.

## Reopening a simultaneous turn

The original send path checks the outgoing message property before sending
the original operation. A true result means that a separate unready
message was sent first.
`PlayerTurnUnready::Execute` checks eligibility again, clears turn
completion and restores the player's activity before reporting.

The two checks follow `c6-re/docs/linux-gameplay-oracle-scope.md` and the
pinned entry points at `0x2d24090`, `0x2d281c0`, `0x2b31700` and
`0x2b5bb00`. The direct ID overload at `0x2b5b8d0` permits ID 64 in
the native comparison. The message handler itself rejects 64.

## Player selection and pending diplomacy

The separate 64-entry turn order determines who
activates next and the order of deactivations.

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

## World startup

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
| Map, climate | `0x2a480e0` checks the live component count before every index. |
| Trade, Great People | `0x2c05960` and `0x2c05990` clear temporary routes in reverse order and signal once only if the old count was nonzero. `0x29cf480` marks the timeline initialized after its callback returns, checks [guarantees](great_grants.md) with both IDs −1 and checks lapsed claims. When the grant manager is bound, a qualifying player receives a unit before claims lapse. |
| Religion, quests | `0x2a160c0` resets the pantheon turn owner. Among living majors without a pantheon, skip the previous owner and keep the first highest signed Q8 balance, even if negative. If none qualifies, restore the previous owner if still without a pantheon. `0x26a7710` calls `0x26a7720`, which archives then erases state 2 and erases state 3 without archiving. |
| Random events, fallout | `0x2a0f470` gates events on capability `0x72ce2afb` and the inclusive turn `game_start + RANDOM_EVENT_START_TURN - 1`. Continue existing climate events, check volcanoes, compile and log candidates, then choose if nonempty. Apply only a non-sentinel type. Send climate notifications even for an empty list. `0x29a8670` updates [fallout](fallout.md) before reactor ages. End-of-turn unit damage reads the same map. |
| Relations, eras, emergency, Congress | Bound [relations](relations.md) update alliances and grievances. Congress reads signed grievances after decay. A bound [emergency manager](emergency.md) advances the shared Congress entries before the favor pass. Its player-start subscriber runs on the first activation, at the begin signal (signal offset `0x990` at `0x292af96` and `0x2ba0b86`). Bound game eras advance before Congress reads the era. `0x2c4a600` reads the era before awarding favor. Capability `0x7237dec9` enables favor and both counters even before the initial era. Once eligible, a special discussion takes precedence over a due regular session. Only a regular session resets its counter. Resolution starts disabled in every case. |
| Economy, heroes | `0x26472b0` forwards to economic recalculation. The Heroes tail call at `0x2d7805f` collects optional logging data. [Hero unit effects](heroes.md) run later at the end of the player turn. |

The [era manager](eras.md) updates the shared technology, civic and Great People era.
The player reads the age and its starting turn during culture, then recalculates
the personal era later in activation. The two era indices can differ.

Random events and Congress query the bound [capabilities](capabilities.md)
manager on each world turn. Congress uses the resolved turn segment indices and disabled flags. The
setter at `0x2a55380` ignores index zero. The getter at `0x2a54f90` reads it
and treats an invalid index as disabled. `0x2c4a830` uses the arithmetic right shift in
`FixedPointT<8>::AsInt` at `0x1fccdb0`, including for negative fractions.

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
the bound river and feature managers. Weight entries carry their own indices. `0x2a0f990` uses
`0x263ce80` and `0x263ef30` to draw with the low 16 bits of the total weight
and subtract signed 32-bit weights until negative. Even a zero bound
consumes a draw. A malformed index throws locally after that draw.
A bound [weather manager](weather.md) advances existing events before
volcano selection and delivers grouped notices after event selection. Unit fuel use then reaches the threshold and floods a coastal
improvement. A second turn at that threshold leaves event history unchanged.

## Ordered player activation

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
returns.
At `0x2b5ad20`, automation can reactivate the player. A reactivation clears
the event flag again and reports subtype `0x07085d90` with a false first
flag. Ordinary deactivation runs the manager and sends `0x6c4dc5c4`.
`SetTurnActive` at `0x2b5adc0` skips unchanged values and updates the active
count and automation flag before choosing local or remote reporting.

`UpdatePlayer` at `0x2b5c720` calls AI control alone when the player is
inactive. The three update counters are independent unsigned words read at
`0x2b5bd10`, `0x2b5bd30` and `0x2b5bd50`. Completion, game completion and
automation use separate arrays at the native level. The game completion
setter at `0x2b5bba0` always returns true, even for an unchanged value. Platform diagnostics are excluded.

The manager makes no direct RNG draw. Nested gameplay, subscriber effects,
policy choices and their draws depend on the provider.

## Evidence

The separate `c6-re/evidence/linux/small-player-turn-31769.json` confirms
the one-update gap between human activation and readiness. It reports equal
known RNG owners across that handoff and an incomplete RNG inventory.

## Player manager

The nonbarbarian path at `0x2ba0b60` then calls
research (`0x2b8a950`), tax (`0x2b99d30`), culture (`0x2a71e10`),
influence accrual (`0x2b207a0`) and resource collection (`0x2b6e2d0`).
Building maintenance (`0x2b6eee0`) uses the later barbarian check after
city transfers. These six steps replace the corresponding `Run` callbacks.
Bind `deals` to run [deal upkeep](deals.md) at `0x2c75470` between tax and
culture. Bind `faith` to run
[religion](religion.md) at `0x2b5f430` after culture. Its inputs reference
the world's pantheon and faith state.

The registered Great People manager uses the gameplay random stream
for timeline selection and the current candidates for lapsed claims. Earned-person
modifiers are refreshed at each yield step. Religion reads the previous
round's unused points before the [points manager](great_people.md)
records the current round.

Each manager reads the yield at its own call site. Refresh yield inputs,
contexts and spans when their sources change. An earlier callback can
update a later input during the same activation. In particular, a building
completed during city activation can incur maintenance that turn. Technology notifications and the other omissions
documented by the individual components remain open.

## Turn completion delivery

`PlayerTurnComplete::Execute` (`0x2d27b50`) accepts resolved messages.
Out-of-range players return immediately. A paused human causes synchronous
report `0xa7b85261` before the duplicate check. Duplicates return without
updating. `GameTurnComplete::Execute`
(`0x2d232b0`) checks the advance flag first and sets the separate game
completion flag. Both delivery paths run `GameUpdate` (`0x2661ba0`) once
and repeat if the sender is still active after pending diplomacy.

`SetTurnComplete` (`0x2b5b840`) calls the sender's hook once per valid
slot on true, retesting whether the sender is alive before each call. The cities hook (`0x2a5b640`)
only removes unassigned overflow (`0x2a5b570`) for forced and timed-out
human turns. A null front, including
on the const path at `0x1fe5090`, triggers `ClearOverflow`.

These paths were checked against the pinned XP2 instructions and
`c6-re/docs/linux-turn-progression.md`.

## Unit automation and returning control

The pending ID list follows the living roster and includes players whose
game turn is complete. The count optionally skips those players. Ordinary
turn completion alone has no effect on either query.

XP2 clears each operation
timer before the front handler checks automatic activation. A human who
already completed the turn can regain control when a pending order ends
and the unit is ready with an action left. Readiness checks other members
of the formation. Cycling uses placement, remaining whole moves, and command
and operation availability.

The unready reasons in priority order are single-player diplomacy
(`0xfc731e25`), the non-network engine request (`0xd60b7e54`), and unit
attention (`0x05006dda`). Successful approval clears completion and
reactivates the player without another activation signal.

## From player deactivation to round completion

The XP2 ELF and the call edges in `target/inventory/edges.tsv` confirm the
order in `c6-re/docs/linux-turn-progression.md` and
`c6-re/docs/linux-unit-turn-upkeep.md`. The [activation records](functions/activation.tsv)
list the direct manager tests. The [scheduler](functions/units.tsv) and
[round records](functions/world.tsv) cover the enclosing calls.

Other slots keep their original callbacks.
The callback `deactivate_ai_control` denotes `DoTurnDeactivate(true)`.

| RVA | Synchronous work |
| --- | --- |
| `0x2ba1750`, `0x2ba16c0` | All owners start AI Control at player begin. Active updates call AI Control only for a nonhuman. |
| `0x2ba16f0` | Record [diplomatic visibility](contact.md#visibility-history) only at major level `0x253718b0`. Then deactivate AI Control, cities and resources, including for barbarians. Successful automation reactivation bypasses this path. |
| `0x2ba1770` | End units, then cities, then culture. This runs at the global round boundary, after all deactivations. |

Bind `GameCore::Player::TurnManager::upkeep` for the stockpile cap at `0x2b70290` and the
culture completion flag reset at `0x2a736c0`.

### City decisions and district healing

At `0x2a5b280` and `0x2a5b290` the city manager collects IDs with either a
conquest or a rebellion origin. It looks each up again, skips lost cities
and reads the owner's human flag each time. The virtual
slot at `0x3ab9b28` resolves to `0x281b1b0`. For an NPC, clear both origins.

At `0x2a5b190` and `0x28b94f0` every city visits its districts in order.
Missing districts are skipped. A besieged center signals before notification
`0x17ca2d2f`. Besieged, contaminated or pillaged districts cannot heal here.
Other districts receive the negative garrison heal parameter with attacker
−1. Refresh those inputs after changes.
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
next pass. The code rereads container lengths.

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
  disable healing on a match, then set the property to −1. Wake a holding human or an unfortified holding AI.
  A healing unit wakes for AI, automation or zero remaining damage.
* ELF slots `0x3ab31b8`, `0x3ab31a8`, `0x3ab31d0` and `0x3aff948`
  resolve to damage, kill, heal and activity change respectively.

### Phase reports, timing and delivery

At phase start `0x2b5ab10` requests activation for living humans, clears
all phase update counters and reports the phase. At phase end
`0x2a0ca90` signals first, then `0x2b5abe0` reports the current phase.
At `0x2a0c750` the advance and completion flags become true before
`EndPlayerTurns` (`0x2b5aa00`). XP2 truncates seconds times
1000, reads and resets the AI counter, then reports the low signed words
of both values as `0x1be52206`. Invalid timer readings outside the unsigned
64-bit millisecond range throw locally.

The message does not request unready (`0x2d233c0`). Delivery while advance is true returns immediately. The scheduler
then clears the phase, reports `0x66ade3b3`, signals the ending turn and
runs `Autoplay::EndTurn` at `0x2824910`. Active autoplay decrements a
nonnegative count, requests a stop on expiration and tests the
`AutoPlayEndTurn` script even on expiration. The end signal flag is set
also for inactive autoplay. The processor checks [pending changes](autoplay.md)
both on entry and on exit. The exit check consumes an end signal raised
within the update. A direct `EndTurn` leaves it pending until the next check.

## Research and civic queues

The [queue accessors](functions/hotseat.tsv) return references to existing
members. The XP2 addresses are at offsets `0xc8` for research and `0x3f0`
for civics relative to the owning object.
