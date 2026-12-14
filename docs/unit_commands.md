# Unit commands

The [function records](functions/unit_commands.tsv) cover the XP2 manager, shared request fields, Wake, Cancel, Promote and the underlying promotion effects. Use one `GameCore::XP2::Unit::Commands::Manager` per game. The actor's starting unit, operation manager, health, movement and optional promotion state must refer to the same live unit.

## Upgrades and clan commands

Bind `Actor::upgrades` to the [upgrade manager](unit_upgrade.md) for that
owner. The location request uses the same scalar pair decoder as
[unit operations](unit_operations.md). The archived Warrior upgrade
goes through the full command gates, including the XP2 slot replacement,
the inactive-turn rejection and local completion on the old unit.

Set `Manager::clans` to the live [dispersal rules](clan_entry.md).
Registration caches the camp definition index for both commands.
`Manager::Bind` connects the entry listener to the registry and a resolver
for the unit's current actor. The manager and resolver must outlive the
listener. The AI checks a distant raid twice. A raid on cooldown leads
to a dispersal check on the same plot. Both successful actions finish
movement before the command event. Explicit base completion callbacks
on the underlying managers take precedence over default event delivery.

## Registration and dispatch

Before calling `Initialize`, assign the live game objects to `Manager::worlds`.
The manager borrows these objects. A custom factory takes precedence when
it returns a handler. A null result lets the manager use its normal binding.

| Field | Commands |
|---|---|
| `dismissal` | Delete, Unlevy |
| `formation` | Enter Formation, Exit Formation, Form Corps, Form Army |
| `great_people` | Activate Great Person |
| `production` | District, Wonder, Building and Project Production, Harvest Wonder |
| `ranged` | [Priority Target](ranged_operations.md#priority-target) |
| `relocation` | Airlift, Jump, Paradrop |
| `religious` | Condemn Heretic, Spread Dissent |
| `trade` | Plunder Trade Route |

The relocation and religion objects must refer to the same command manager.
Manual registration after initialization can still replace a handler.

* `Initialize` releases old handlers in slot order, clears both indexes, reserves 16 entries and runs the XP2 registration pass. The 43 registrations produce 40 dense IDs. XP2 Condemn Heretic, District Production and Name Unit replace slots 9, 6 and 10. XP2 Plunder Trade Route adds slot 39. Bind `Initializer::commands` to replace slot 15 at the end of component initialization, or call `RegisterXP2Upgrade` directly. This second stage is the tail call at `0x2d77f17`.
* `Register` takes ownership. Replacement preserves both the ID and hash mapping. The host can provide a factory for external handlers, with a flag distinguishing expansion registrations, or replace them later. An unbound command keeps its slot and throws when invoked. Wake, Cancel, Promote and Upgrade have built-in implementations. Bind the clan rules before initialization for Raid Clan and Disperse Clan.
* `MakeRequest` writes the ID before testing for a miss. The base handler replaces the shared parameters and reads optional scalar fields at keys `0xc65a8ea6` and `0x97b20a17` before dispatching to the parameter reader. The names of these fields and the extra request byte are local conventions. Inputs are decoded 32-bit values. Generic typed variant conversion remains external.
* Both `CanStart` and `GetResults` require permission for tactical commands and an active player. A pause blocks human players. Preview bypasses these turn checks. Either way, a nonempty queue must permit interruption by operation ID −1, and dead or delayed-death units fail. The processor supplies phase and player state when bound. Otherwise use the resolved operation context, which also supplies pause state. Both native checks assume a registered ID once the gates pass. Invalid IDs then throw here.
* `Execute` validates without a results map before `Start`. Direct `Start` skips validation and ignores an unknown ID. Wake clears pending orders and sets activity to awake. Cancel clears orders. Both send the base command event only for the local owner. Command reports use the operation manager's existing component event sink.
* Load `hold_cycling` by command hash from the active definitions. Bind `Simulation::SkipTurn::Context::command_holds_cycling` to `Manager::HoldCycling(actor)`. The manager visits handlers in registration order and tries only definitions with HoldCycling set. Each attempt uses an empty command with the resolved ID and a fresh results map. It stops at the first successful full check. The cycling test uses synthetic definitions. In the archived rules, Promote, Wake and Cancel all have HoldCycling clear.

## Command requests

The cache checks the 64 player slots before accessing a unit. The
`CanStartCommand` query brackets lookup, decoding and validation with
the engine utility calls. Bind `lock` if synchronization is required.
`GetCommandResults` runs without that pair. Both pass the supplied
preview setting and results map through to the live handler.

`RequestCommand` gates on the cached turn and broadcasts a message
without looking up the actor. The receiving side checks the unit and
command again. Only an accepted command updates end-turn blocking.
`RequestCommandImmediate` checks the live turn and acts without a
broadcast or blocker update. Both preserve handler-specific validation.
The in-memory message shares the request payload. The message body
starts with a component ID, then two 32-bit words for runtime slot and
flags. The local request byte is omitted. The receiver uses its registered
handler to allocate the payload. There is no presence marker or length.
At `0x2d28530` and `0x2d28570` XP2 calls the parameter object's virtual
writer and reader. Supply `WritePayload` and `ReadPayload` for additional
parameter types. Both request functions return the original stream.
If an ID has no slot, `MakeParameters` leaves the previous payload intact.
The reader then consumes that payload's fields, if present. A registered
handler that lacks a binding still raises an error.

The version word is 1 for all three built-in payloads. Location and
unit targets precede modifiers. Promote places modifiers first and writes
the promotion type hash. The receiver can load the promotion table in a
different order. Supply the table in runtime index order and the same
handler slots at both ends. Transport framing remains external.

The byte layouts are checked with synthetic messages against the pinned
instructions. A synthetic handler checks virtual dispatch and the retained
payload after an unknown slot. The Battlecry state comparison routes the
promotion through a locally encoded and decoded message. The archived
case provides gameplay state and RNG checks, without a captured message body.

The pinned `Messages::UnitCommand` name pointer at `0x3c00630` relocates
to `0x2f85748`. The constructor sets type `0x493830af`. Manager slots
`0x50`, `0x58` and `0x60` select validation, results and start. The
synthetic test changes the roster and handler eligibility after sending.

## Promotion

Share `GameCore::Unit::Experience` with the [player promotion manager](espionage.md) and the two readiness flags with `UnitStartActor`. Supply the global healing amount, health effects and any notification or signal subscribers. [Unit experience](promotions.md) holds the no-finish-moves count. Bind movement services for finishing movement.

Promote requires movement, readiness and no pending orders. With a results map the handler returns all earnable promotion indices in definition order under `0x315247e7`. With no map it checks the selected promotion, read from `0xc8b78a39`. The separate handler `GetResults` checks choices on a copy of the experience view without testing movement, readiness or pending orders. The normal manager gates still apply.

Promotion reports the command for any owner before changing experience. On success the unit gains its promotion, heals if combat-capable, advances one level and updates any random choices and the human notification. Level subscribers run before stored promotions are consumed. If a stored promotion exists, the unit receives the missing experience for the next level through the existing random-choice path. The experience lock clears again before the final promotion signal. A ready unit given an invalid choice directly at the experience layer still unlocks and signals. Command validation normally prevents this. Movement finishes unless the modifier count is positive after these effects.

## Evidence

The [pinned Linux XP2 library](../HANDOFF.md) supplied the manager bodies, constructor hashes, XP2 registration order and handler branches. The command and operations vtable relocations resolve the indirect uninitialization, queue, activity and interruption calls. The local inventory identifies the registration and execution sites. The research script `c6-re/tools/linux/small_fixture_action.py` describes the Battlecry setup and duplicate probe.

The [Battlecry check](../tests/GameCore/Unit/Commands/Handlers.cpp) compares selected archived outcomes from `c6-re/artifacts/linux-small-unit-promotion/native-small-unit-promotion-1/action/unit-promotion.jsonl`. Warrior 131073 starts at level 1 with 15 experience and 25 damage. Promotion 7 is accepted. After one start the unit has level 2, 15 experience, next threshold 45, no damage or moves, and the promotion. Both readiness flags and the experience lock clear. The duplicate check fails. The phase 4 and 5 random components have identical seed `0xb3d48262`, 601 calls, zero resets and sync enabled. The test uses those inputs and checks the unchanged state. Other definitions, subscriber order, notifications, queue cases, stored promotions and cycling use synthetic fixtures. No new engine run or full snapshot comparison was performed.
