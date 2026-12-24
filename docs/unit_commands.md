# Unit commands

The [function records](functions/unit_commands.tsv) cover the XP2 manager, shared request fields, Wake, Cancel, Promote and the underlying promotion effects. Use one `GameCore::XP2::Unit::Commands::Manager` per game.

## Upgrades and clan commands

The archived Warrior upgrade
goes through the full command gates, including the XP2 slot replacement,
the inactive-turn rejection and local completion on the old unit.

Registration caches the camp definition index for both commands. The manager and resolver must outlive the
listener. The AI checks a distant raid twice. A raid on cooldown leads
to a dispersal check on the same plot. Both successful actions finish
movement before the command event.

## Registration and dispatch

A custom factory takes precedence when
it returns a handler.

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

* `Initialize` releases old handlers in slot order, clears both indexes, reserves 16 entries and runs the XP2 registration pass. The 43 registrations produce 40 dense IDs. XP2 Condemn Heretic, District Production and Name Unit replace slots 9, 6 and 10. XP2 Plunder Trade Route adds slot 39. This second stage is the tail call at `0x2d77f17`.
* `Register` takes ownership. Replacement preserves both the ID and hash mapping. Wake, Cancel, Promote and Upgrade have built-in implementations.
* `MakeRequest` writes the ID before testing for a miss. The base handler replaces the shared parameters and reads optional scalar fields at keys `0xc65a8ea6` and `0x97b20a17` before dispatching to the parameter reader.
* Both `CanStart` and `GetResults` require permission for tactical commands and an active player. A pause blocks human players. Preview bypasses these turn checks. Either way, a nonempty queue must permit interruption by operation ID −1, and dead or delayed-death units fail. Invalid IDs then throw here.
* `Execute` validates without a results map before `Start`. Direct `Start` skips validation and ignores an unknown ID. Wake clears pending orders and sets activity to awake. Cancel clears orders. Both send the base command event only for the local owner.
* The manager visits handlers in registration order and tries only definitions with HoldCycling set. Each attempt uses an empty command with the resolved ID and a fresh results map. In the archived rules, Promote, Wake and Cancel all have HoldCycling clear.

## Command requests

The cache checks the 64 player slots before accessing a unit. The
`CanStartCommand` query brackets lookup, decoding and validation with
the engine utility calls.
`GetCommandResults` runs without that pair.

`RequestCommand` gates on the cached turn and broadcasts a message
without looking up the actor. The receiving side checks the unit and
command again. Only an accepted command updates end-turn blocking.
`RequestCommandImmediate` checks the live turn and acts without a
broadcast or blocker update. Both preserve handler-specific validation. The message body
starts with a component ID, then two 32-bit words for runtime slot and
flags. The receiver uses its registered
handler to allocate the payload. There is no presence marker or length.
At `0x2d28530` and `0x2d28570` XP2 calls the parameter object's virtual
writer and reader.
If an ID has no slot, `MakeParameters` leaves the previous payload intact.
The reader then consumes that payload's fields, if present.

The version word is 1 for all three built-in payloads. Location and
unit targets precede modifiers. Promote places modifiers first and writes
the promotion type hash. The receiver can load the promotion table in a
different order.

The pinned `Messages::UnitCommand` name pointer at `0x3c00630` relocates
to `0x2f85748`. The constructor sets type `0x493830af`. Manager slots
`0x50`, `0x58` and `0x60` select validation, results and start.

## Promotion

[Unit experience](promotions.md) holds the no-finish-moves count.

Promote requires movement, readiness and no pending orders. With a results map the handler returns all earnable promotion indices in definition order under `0x315247e7`. With no map it checks the selected promotion, read from `0xc8b78a39`. The separate handler `GetResults` checks choices on a copy of the experience view without testing movement, readiness or pending orders. The normal manager gates still apply.

Promotion reports the command for any owner before changing experience. On success the unit gains its promotion, heals if combat-capable, advances one level and updates any random choices and the human notification. Level subscribers run before stored promotions are consumed. If a stored promotion exists, the unit receives the missing experience for the next level through the existing random-choice path. The experience lock clears again before the final promotion signal. A ready unit given an invalid choice directly at the experience layer still unlocks and signals. Command validation normally prevents this. Movement finishes unless the modifier count is positive after these effects.

## Evidence

The command and operations vtable relocations resolve the indirect uninitialization, queue, activity and interruption calls. The local inventory identifies the registration and execution sites. The research script `c6-re/tools/linux/small_fixture_action.py` describes the Battlecry setup and duplicate probe.

The phase 4 and 5 random components have identical seed `0xb3d48262`, 601 calls, zero resets and sync enabled.
