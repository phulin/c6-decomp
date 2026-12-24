# Unit upgrades

The [function records](functions/unit_upgrade.tsv) cover XP2 gold and resource
quotes, admission, the two command bodies, the operation and transfer helpers.

## What changes during an upgrade

XP2 converts the signed whole percentage to Q8 on each change. Adding and
removing one percent leaves a raw value of -1. The
[experience view](promotions.md) stores the general and attacking modifiers.
The command converts a positive combined modifier to a whole percentage
increment on top of the replacement's initial 256 raw Q8.
Callers retire external experience objects after delayed cleanup.

Full admission accumulates gold, territory and
resource failures in order. The stockpile check subtracts positive
reservations. Valid territory includes allied territory and city-states where
the unit owner is suzerain. Missing suzerain and alliance queries default to
no relationship.

Both commands take the gold quote before delayed death. They create and place
a replacement, then debit the treasury. The old unit remains in its owner's
roster while the transfer reads its embarkation and earned promotions.
The ability list is saved earlier. Each missing permanent ability can grant
one count if the destination qualifies. Movement is exhausted and the new
unit marked processed. The following differences matter to callers.

| Handler | Distinct behavior |
|---|---|
| `StartXP2` | Checks the replacement's plot and queue, then requotes the old unit's strategic cost. Major owners can pay resources and record climate usage 3 before the stats update. |
| `Start` | Emits the game signal at offset `0x1440` before updating stats. Only gold is charged. |
| `Operation::Start` | Admission always fails. A direct start quotes gold after creation, adds build charges, resets promotion readiness even when false, omits XP modifiers and abilities and emits the same game signal as the base command. Both operation flags are set even on creation failure. |

The handlers accept an already selected unit. They do not revalidate it.
Creation failure leaves the old unit pending deletion and charges nothing.
An unplaced but successfully allocated replacement is still a successful
allocation for this branch. The
`GameCore::Unit::Experience` name index represents a resolved veteran name. The initialization and
placement limits in [starting grants](starting_grants.md) also apply.

## Evidence

I used the Linux XP2 build with SHA-256 prefix `a0b6611f45ed28fa`,
`c6-re/evidence/linux/unit-upgrade-source`, the associated transfer and
resource disassembly, and the local function inventory. The action directory
under `c6-re/artifacts/linux-small-unit-upgrade/native-small-unit-upgrade-1`
contains the archived observations.

* `unit-upgrade.jsonl` records the zero-gold rejection, funded command,
  target 33, 110 gold and 20 Iron quotes, and balance change from 256000 to
  227840 Q8. Both units retain level 2, one XP and promotion 7.
* The component manifests and version 28 unit records give Warrior 131073
  and Swordsman 196610. The Warrior loses its map location. The Swordsman
  occupies (18, 11). Its version 1 formation has one member and zero moves.
* The two 18-byte gameplay random records agree on seed 3017048674, 601
  calls, zero resets and synchronous flag 1.

`archived_command` compares those selected fields with reconstructed state. Assertions about the resulting stockpile and stats
follow the disassembly.
