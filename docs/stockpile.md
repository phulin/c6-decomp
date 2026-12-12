# Player strategic resources

`PlayerResources` holds the stock used by [luxury allocation](luxury.md).
For mixed resources, pass `PlayerResources{economic, consumption, definitions}`.
Each consumption index must have a corresponding resource definition. Use
`std::nullopt` for a missing consumption row. The player borrows the definitions
and owns the consumption rows. Bind `ResourceEffects::allocate_luxuries` to
the same player's `AllocateLuxuries` with the current cities and chronology.
The [function ledger](functions/resources.tsv) covers both resource modules.

The research starting point was `c6-re/evidence/linux/iron-mine-source/` (annotations,
rules and activation assembly). In `c6-re/artifacts/linux-iron-mine-stockpile/native-2/action/`
the three archived Iron Mine observations show 0 owned and 0 Q8 per turn both before and
after building, then 2 owned and 512 Q8 after the following round. The test starts at
the post-build state and checks that result. The rules row gives base 0, improved 2
and cap 50. Construction itself is outside this component. Its tile-change path at
`0x2b708c0` skips accumulating resources.

## Linux XP2 evidence

RVAs are for the Linux binary pinned in HANDOFF.md. These are Player::Resources
methods unless indicated otherwise.

| RVAs | Behavior |
|---|---|
| `0x2b6cf50`, `0x2b6cf70`, `0x2b6cff0`, `0x2b710b0` | HasResource tests for a positive amount. Reservations floor at zero and reduce only owned amounts when requested. The result can be negative. |
| `0x2b6d030`, `0x2b6d0f0` | Available combines owned and imported. Only the vector query limits results to positive caps. |
| `0x2b6d820` | ChangeResourceAmount rejects invalid indices and direct imported or exported changes for accumulating resources. Only accumulating amounts floor at zero after signed 32-bit wrap. The signal carries the requested delta. |
| `0x2b6d200`, `0x2b71210`, `0x2b70290` | Scale the base cap and each modifier change separately. Deactivation debits excess positive unreserved holdings for accumulating types, even at zero cap. |
| `0x2b70450`, `0x2b711e0` | Player extra accumulation rate getter and change. |
| `0x2b6d560`, `0x2b6dae0`, `0x2b6db80`, `0x2b6db30` | Imported and free extraction getters and changes persist across turns. |
| `0x20a12c0`, `0x2b6d090` | Per-turn signed Q8 getter and whole-unit change. |
| `0x2b6e2d0`, `0x2b6e310` | Activation resets rates, credits positive imports and free grants in definition order, then extracts purchased plots in city order. Only plot changes update rates. The last nonzero plot receives another report after the block. Luxury and park callbacks follow. |
| `0x2b6eee0` | Building maintenance pays up to unreserved owned stock in city and cost-row order. The climate call follows the debit and per-turn rate change. |

The integer speed overload at `0x2be38b0` passes Q8 to the existing Economic scaling
path and shifts back by eight (`0x1fcdc10`, `0x1fccdb0`). Terrain scaling uses Q8
multiply, division and ceiling (`0x1fceb20`, `0x1fe55e0`, `0x20de330`).
Positive terrain modifiers also affect base extraction on unimproved plots.
The improved rate and positive player, city, resource and diversity bonuses
apply once per eligible plot. Diversity counts each locally present accumulating
type once. Activation calls IsObsolete but does not branch on its return value.

## Boundary

Supply dense resource collection indices in definition order, the usual supported
game speeds, resolved visible resources, improvement compatibility, districts,
city modifiers, local counts and building rows. For terrain supply zero if absent
or the owning city's percentage if present. The missing owning-city branch uses
1 at `0x2b6e90a`. Invalid indices are safely ignored even where the binary assumes
valid input. Effects are synchronous hooks for an initialized game. The caller owns
signals, reporting, park amenities and climate changes. The native change routine
skips allocation during teardown and also skips the signal without a game.
These two lifecycle checks are outside the current model.
Power conversion and unit upkeep are separate work. No direct random draw appears
in these routines. Callback RNG and side effects remain external.

The Iron result is a manual comparison to the archived observations. All other
checks are unit tests derived from disassembly, including cap crossings, terrain,
diversity and partial maintenance. No live native run or scheduler integration.
