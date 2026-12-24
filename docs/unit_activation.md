# Player units on first activation

The manager at `0x2ba0b60` calls the climate reset at `0x2ba0ca2`, resource
accumulation, then `Player::Units::DoTurnActivate` at `0x2ba0cc2`. This is
the early nonbarbarian resource pass. The later loop at `0x2ba0f4b–0x2ba0f8b`
restores movement and attacks, checks operations and promotion, then clears
processed status. Formation movement follows at `0x2ba100b`. Existing
[turn](turn.md) and [movement](movement.md) code runs both restoration
steps. Health recovery runs during [end-of-turn upkeep](combat.md).

## Game state

Reset consumption for the owner before
accumulation.

* Omit entries when the base unit,
  XP2 row, maintenance type or resource is absent. The separate reference
  index is for reporting.
* Defaults use Standard and the
  XP2 global parameters for unit emissions (50) and maximum penalty (20).
* Manual creation ignores the automatic
  creator override. An absent definition causes Send to discard the
  candidate.
* The roster can change between passes.
  Subscribers run synchronously. Exceptions leave preceding writes in place. An absent observer sees no shortages.

## Queued orders and turn blocking

The first activation traverses the live unit slots, resolves each ID and
restores movement and attacks before checking the front order. It checks
promotion after the operation, then clears the processed flag. Insertions into later slots can extend the pass.
Reactivation in the same turn skips these steps.

Appended orders wait for the processor's tactical automation pass. An interrupted
human order can set attention and request a turn reopening. Command blocking and the processor's
unit counts use the live movement, cycle, readiness and formation queries.

## Linux XP2 observations

The inventory edges and c6-re notes `linux-unit-turn-upkeep.md`,
`linux-unit-turn-start.md`, `linux-unit-restore-movement.md` and
`linux-unit-healing.md` identify the two passes and existing work.
The notes `linux-command-units-notification.md` and
`linux-unit-promotion.md` describe the count and selection paths.
Global defaults come from `DLC/expansion2/data/expansion2_globalparameters.xml`.

| RVAs | Observed behavior |
| --- | --- |
| `0x2ba7360` through `0x2ba750b` | Resize demand to the resource count with zeros. Visit units in container order. Clear forfeiture even for exempt units, then accumulate signed amounts with 32-bit wrap. DWARF identifies wrappers at Unit +0x6f8, +0x710 and +0x740 as hidden, forfeited and exempt. |
| `0x2ba7510` through `0x2ba7991` | Block `0x1153df52` encloses the major check and resource loop. Pay positive demand in definition order from owned stock after reservations. No imported stock or accumulated-per-turn adjustment. Change stock, call climate usage 3, then revisit all matching units in a freshly obtained order. Each unit loop retains its end. |
| `0x2ba7606` through `0x2ba773f` | Multiply the missing amount by 100 with wrap and divide by total demand as signed integers. Convert to float, multiply by 0.01f and convert to Q8 via floor and truncated fractional byte. Multiply by the Q8 limit and take the arithmetic high bits. A 10% shortage with maximum 20 gives 1. Sufficient payment sets zero. Nonpositive demand skips both writes. |
| `0x2ba7744` through `0x2ba77e7` | After setting the combat modifier, check observer visibility and the XP2 resource reference. Forward event `0x45b517d6` with live unit and resource. Localization is excluded. |
| `0x296be00`, `0x296c310`, `0x2b32e30` | Positive consumption with positive CO2 rate by a major updates four owner/resource Q8 fields. Apply the unit percentage to one pair and positive owner reduction to both. Reset clears only matching turn fields. Event `0x0d7c38a3` uses original amount unless generating. For usage 0–3 and positive weighted power, accumulate whole CO2 after inverse speed scaling. |
| `0x2da1960`, `0x2d95680` | Reset timer even with no front or delayed death. A true handler result pops the current front. |
| `0x2d9fe90`, `0x2dab0c0` | Heal and XP2 RestRepair wake and request removal at nonpositive damage or a neutral/enemy healing prohibition. No damage changes. |
| `0x2d959e0`, `0x2d95a70` | Alert copies sight plots and scans layer zero for a visible, living, foreign unit at war. Wake before requesting removal. |
| `0x2c18a40`, `0x2d318c0` | Clear a pending promotable flag before testing human control. Find or create a notification, append a distinct component and select the first target. The stock +0x18 setter binds to component assignment at `0x2d28ff0`. Only newly created notifications are sent. No promotion choice occurs here. |
| `0x2ba0f20–0x2ba0fb3`, `0x2b5b20e–0x2b5b61b` | Activation resolves each cursor's ID with Find. Automation dereferences the cursor directly and tests pending orders before the update. Both refresh End. |
| `0x2b5c0d0` | Count every entry. Skip processed nonhuman units and delayed deaths. Count attention before movement. Check cycling before readiness. A moved formation excludes a ready unit unless it currently needs attention. |
| `0x2d2f7d0`, `0x2d31c70` | Insert the stock creator under `0x2ba6e111`. Duplicate registration reports success and preserves the original entry. |
| `0x2d31b70` | Pass null variant arguments to the pooled creator. Only automatic creation scans live slots, refreshing End. Add every promotable unit regardless of pending notification or delayed death. |

A subsequent promotion command removes that
unit from the group and a duplicate fails. The inspected bodies make no direct
RNG draw.
