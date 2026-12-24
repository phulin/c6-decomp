# Rest/Repair and waiting orders

`Context::GetHandlerIDFromHash` inverts these live registrations.
A missing entry gives -1, including in parameter-free requests.

The human stacking check on other orders uses the same formation
count query as Skip Turn.

## Observed differences

| Order | Eligibility and progression |
| --- | --- |
| Rest/Repair | Reject a missing actor, Great Person, zero damage, waiting activity or positive melee strength on unembarked land. Visible-only checks stop here. Execution requires strategic access, permitted territory and a positive signed rate. Start reports the hash. Update finishes actor movement on positive damage. An unfinished check leaves segment_done untouched. |
| Heal | Require positive damage and the same formation, stacking, fortification, waiting and embark gates as Fortify. Only full checks apply territory prohibitions. Start inherits the silent base method. Update increments fortification below the cap when stationary and fortifyable. An unfinished check sets segment_done. |
| Sleep | Allow combat units past the first gate only with no defensive bonus, embarkation or air domain. Apply stacking, reject unembarked fortifyable units, waiting activities and active espionage operations. Send the start report with an extra integer zero, set Sleep, then request removal. |
| Alert | Require formation, legal stacking, combat, no embarkation and no interception. Full checks reject a visible enemy. Fortifiable units increment even after movement. A subsequent update at or above the cap selects Sentry. A visible enemy wakes and completes the operation. Otherwise the segment ends. Deactivation wakes a sentry before the common readiness report. |
| Fortify | Heal, Alert and Fortify copy their counter writes into combat before subsequent activity reports. Other counter writers still need the caller to keep both views current. |

Heal and Rest/Repair both wake and set done at nonpositive damage or a
territory prohibition. Neither changes damage.
Full recovery with Heal at the front clears **all** operations before the
healing signal. Rest/Repair stays queued until the next completion or
turn-start check. A synchronous subscriber can change the front before
the damage handler reads it.

### Rate for Rest/Repair

Positive
religious strength takes precedence over naval rules. Return a
[healing context](combat.md#live-healing-inputs) for the target location
from `Rules::religious_plot`. For the current plot the default is the
unit's healing context. The higher of the district and positive owned
intact improvement rates applies, then the territory modifier and the
owned purchasing city's live religion bonus. The shared healing world
passes the owner's districts in container order to `GetReligionHealRate`.
Only completed districts allowing a Holy
City within distance one qualify. The maximum starts at zero. Each product
uses whole Faith, including base building changes on that district's plot.
Building rows use the initialized collection order and exclude missing,
pillaged and differently located buildings.

Ordinary rates use land or naval global parameters and territory modifiers.
Embarkation prevents ordinary neutral and enemy recovery. Garrison and
governor extras and the fallback for positive owned strategic stock in
end-turn healing do not enter the order check. Products and additions
wrap at 32 bits. Stock rates and multiplier 3 come from
`Base/assets/gameplay/data/globalparameters.xml`.

## Evidence

The [function records](functions/rest_repair.tsv) cover the new bodies.
The c6-re notes `linux-unit-healing.md`, `linux-unit-restore-movement.md`
and `linux-unit-operation-manager.md` identify adjacent work. I checked
the local function inventory, module instructions, PLT destinations and
ELF relocations. The manager slot at +0xa0 resolves the runtime ID and
+0xc8 sets activity. Handler slot +0xc8 resolves the territory checks or
Alert's enemy test. The inherited Heal Start and Sleep TurnStartCheck
resolve at `0x3aff4e8` and `0x3b00ee8`. Rest/Repair tests zero damage at
`0x2daab89` and nonpositive damage at `0x2dab042` and `0x2dab076`.
The religious district call at `0x2daaccd` uses the supplied plot.
