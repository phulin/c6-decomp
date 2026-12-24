# Unit commands for city production

Both paths bind five slots, including the base district handler followed by the XP2 override in slot 6. The [function records](functions/production_commands.tsv) include each handler's factory and registration.

Missing player modifiers default to zero. A missing observer query or visibility instance suppresses that report.

## Admission

Each production handler checks positive charges, a non-Great Person, movement, a plot and ownership before inspecting the city's front order. The plot owner may be −1 or the actor's owner. A missing city rejects here. Neither preview nor a result map changes these handler checks. The manager applies its own turn, interruption and life checks.

| Command | Slot | Additional conditions |
|---|---:|---|
| District Production | 6 | Incomplete, non-internal district of the current type. The base version requires a positive player percentage. XP2 uses a positive player percentage first, otherwise the first matching district and unit row. |
| Wonder Production | 11 | Positive player percentage and an incomplete wonder matching the current building. A positive maximum era bounds both the prerequisite civic and technology by chronology, inclusively. |
| Harvest Wonder | 12 | Always rejects. Direct start remains callable. |
| Building Production | 18 | Complete, non-internal district at the current building's construction plot and a matching building and unit row. |
| Project Production | 35 | Positive player percentage and a district matching the project's prerequisite or a replacement. The city's project flag must be clear. The handler itself does not check district completion. |

For both tables, an unresolved reference skips a row. Building and XP2 district starts repeat the percentage lookup and return without reports or charge changes on a miss.

## Effects

The production starts multiply the whole cost and whole percentage as signed Q8 values before dividing by 100. The city receives the result through [AddProgress](production.md), with base production zero and overflow allowed. This preserves the city's modifiers and existing overflow. Districts and projects use the queue's bound cost routines. Otherwise they read the resolved cost from the front rules callback or the building definition.

After progress, the handlers send a location report if the observer can see the player, then an action report when the unit's plot is visible locally. Building, district and wonder production spend one charge and finish movement if charges remain. The last charge reports removal and requests delayed destruction. All successful starts end with the base handler's local-owner command report.

Project production multiplies the percentage by all current charges and sets the city's project flag after adding progress. The flag and unit effects still apply when the queue rejects the project during progress, for example if its district is incomplete. City activation resets this flag. The instruction at `0x2d8f816` passes the current count as a **positive** delta to `ChangeBuildCharges` at `0x2c28ae0`. Three charges therefore become six before the removal report and unconditional delayed destruction. This intermediate count remains observable until cleanup.

Direct Harvest Wonder start returns early if the city is missing. Otherwise it reads the wonder's whole progress, grants half in gold, adds half to the current order through the single-amount overload, removes the wonder order and construction, then reports and spends one charge. Fractional progress is discarded before the split. An empty queue retains the production share as overflow.

## Evidence

The local research notes `c6-re/docs/linux-capture-readiness-effects.md` and `c6-re/docs/linux-hold-cycling-scan.md` identify the charge guards and the disabled Harvest Wonder check.
