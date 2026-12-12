# Rest/Repair and waiting orders

Register the five `rest_repair` handlers in [the operation context](skip_turn.md)
by numeric runtime ID. Keep IDs and hashes unique across built-ins and
extensions. `Context::GetHandlerIDFromHash` inverts these live registrations.
A missing entry gives -1, including in parameter-free requests. The handler
objects and their borrowed inputs must outlive every invocation.

Use one `Rules` per owner and its existing [UnitStart](unit_activation.md).
Bind each actor to the same live movement, health, operation manager and
queue records as the rest of the turn. Register valid identities throughout
dispatch. An absent actor models a null unit in RestRepair::CanStart and
Alert::CheckComplete. Supply Great Person status, for example via
`StartingUnit::IsGreatPerson`, and supply the resolved GetCombat(false),
ranged and bombard strengths in movement. Populate `TurnUnit::healing` for
the current location, including territory, resource access inputs and
prohibitions. Keep the separate combat domain and embark fields current
for end-turn healing. Bind the live player and reporter in MoveServices for
Rest/Repair. The human stacking check on other orders uses the same formation
count query as Skip Turn. Alert uses the activation sight bindings.

## Observed differences

| Order | Eligibility and progression |
| --- | --- |
| Rest/Repair | Reject a missing actor, Great Person, zero damage, waiting activity or positive melee strength on unembarked land. Visible-only checks stop here. Execution requires strategic access, permitted territory and a positive signed rate. Start reports the hash. Update finishes actor movement on positive damage. An unfinished check leaves segment_done untouched. |
| Heal | Require positive damage and the same formation, stacking, fortification, waiting and embark gates as Fortify. Only full checks apply territory prohibitions. Start inherits the silent base method. Update increments fortification below the cap when stationary and fortifyable. An unfinished check sets segment_done. |
| Sleep | Allow combat units past the first gate only with no defensive bonus, embarkation or air domain. Apply stacking, reject unembarked fortifyable units, waiting activities and active espionage operations. Send the start report with an extra integer zero, set Sleep, then request removal. |
| Alert | Require formation, legal stacking, combat, no embarkation and no interception. Full checks reject a visible enemy. Fortifiable units increment even after movement. A subsequent update at or above the cap selects Sentry. A visible enemy wakes and completes the operation. Otherwise the segment ends. Deactivation wakes a sentry before the common readiness report. |
| Fortify | The queue adapter invokes [the standalone methods](fortify.md). Heal, Alert and Fortify copy their counter writes into combat before subsequent activity reports. Other counter writers still need the caller to keep both views current. |

Heal and Rest/Repair both wake and set done at nonpositive damage or a
territory prohibition. Neither changes damage. End-turn `TurnUnit::Heal`
uses [combat](combat.md). Derive the host's UnitEndEffects from
`rest_repair::QueueHealth` to check the current queue after damage reporting.
Full recovery with Heal at the front clears **all** operations before the
healing signal. Rest/Repair stays queued until the next completion or
turn-start check. A synchronous subscriber can change the front before
the damage handler reads it.

### Rate for Rest/Repair

The full check uses the actor's current diplomatic territory. Positive
religious strength takes precedence over naval rules. Supply the target
plot's owner match, district rate, improvement rate and pillage state, and
purchasing city's extra religious healing through `Rules::religious_plot`.
For the current plot the default is the live healing context. Use zero for
absent improvement and city bonuses. The higher of district and positive
owned intact improvement applies, then the territory modifier and owned
city extra. For the district rate pass the owner's districts in container
order to `GetReligionHealRate`. Only completed districts allowing a Holy
City within distance one qualify. The maximum starts at zero. Each product
uses whole Faith, including base building changes on that district's plot.
Building rows use the initialized collection order and exclude missing,
pillaged and differently located buildings. Supply live CityYields with
its building ownership table or omit the city when absent.

Ordinary rates use land or naval global parameters and territory modifiers.
Embarkation prevents ordinary neutral and enemy recovery. Garrison and
governor extras and the fallback for positive owned strategic stock in
end-turn healing do not enter the order check. Products and additions
wrap at 32 bits. Stock rates and multiplier 3 come from
`Base/assets/gameplay/data/globalparameters.xml`.

## Evidence and tests

The [function records](functions/rest_repair.tsv) cover the new bodies.
The supplied Linux XP2 library is build 15296837 with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The c6-re notes `linux-unit-healing.md`, `linux-unit-restore-movement.md`
and `linux-unit-operation-manager.md` identify adjacent work. I checked
the local function inventory, module instructions, PLT destinations and
ELF relocations. The manager slot at +0xa0 resolves the runtime ID and
+0xc8 sets activity. Handler slot +0xc8 resolves the territory checks or
Alert's enemy test. The inherited Heal Start and Sleep TurnStartCheck
resolve at `0x3aff4e8` and `0x3b00ee8`. Rest/Repair tests zero damage at
`0x2daab89` and nonpositive damage at `0x2dab042` and `0x2dab076`.
The religious district call at `0x2daaccd` uses the supplied plot.

Run `cargo nextest run --locked -E 'test(=rest_repair)'` after building the
C++ checks. Synthetic tests exercise direct calls, rejected orders, live
queues, formation updates, city building pillage, combat and activation.
No original engine comparison ran. These handlers make no direct RNG
draws. Host effects, placement, scripts and report subscribers remain
external, including any draws. Localization, archive tracking and automatic
world binding are outside the reconstructed behavior.
