# Unit commands for city production

Set `manager.worlds.production` before [unit command initialization](unit_commands.md) or call `Simulation::ProductionCommands::World::Register(manager)` afterward. Keep the world alive for the lifetime of the handlers. Both paths bind five slots, including the base district handler followed by the XP2 override in slot 6. The [function records](functions/production_commands.tsv) include each handler's factory and registration.

The world borrows the [builder world](builder.md). Use the same live starting unit, movement record, operations, city and plot for each call. Supply the modifier totals by owner, ordered charge rows with resolved definition indices, the wonder command's maximum era, the observer query and the local visibility instance. Missing player modifiers default to zero. A missing observer query or visibility instance suppresses that report.

## Admission

Use `Manager::Execute` for gameplay requests. Each production handler checks positive charges, a non-Great Person, movement, a plot and ownership before inspecting the city's front order. The plot owner may be −1 or the actor's owner. A missing city rejects here. Neither preview nor a result map changes these handler checks. The manager applies its own turn, interruption and life checks.

| Command | Slot | Additional conditions |
|---|---:|---|
| District Production | 6 | Incomplete, non-internal district of the current type. The base version requires a positive player percentage. XP2 uses a positive player percentage first, otherwise the first matching district and unit row. |
| Wonder Production | 11 | Positive player percentage and an incomplete wonder matching the current building. A positive maximum era bounds both the prerequisite civic and technology by chronology, inclusively. |
| Harvest Wonder | 12 | Always rejects. Direct start remains callable. |
| Building Production | 18 | Complete, non-internal district at the current building's construction plot and a matching building and unit row. |
| Project Production | 35 | Positive player percentage and a district matching the project's prerequisite or a replacement. The city's project flag must be clear. The handler itself does not check district completion. |

For both tables, an unresolved reference skips a row. A matching row supplies its signed percentage even when zero. Building and XP2 district starts repeat the percentage lookup and return without reports or charge changes on a miss.

## Effects

The production starts multiply the whole cost and whole percentage as signed Q8 values before dividing by 100. The city receives the result through [AddProgress](production.md), with base production zero and overflow allowed. This preserves the city's modifiers and existing overflow. Districts and projects use the queue's bound cost routines. Building and wonder commands use the queue’s [building cost calculation](production.md#building-costs) when bound. Otherwise they read the resolved cost from the front rules callback or the building definition. The caller supplies any additional production modifiers through the queue's rules callback.

After progress, the handlers send a location report if the observer can see the player, then an action report when the unit's plot is visible locally. Building, district and wonder production spend one charge and finish movement if charges remain. The last charge reports removal and requests delayed destruction. All successful starts end with the base handler's local-owner command report.

Project production multiplies the percentage by all current charges and sets the city's project flag after adding progress. The flag and unit effects still apply when the queue rejects the project during progress, for example if its district is incomplete. City activation resets this flag. The instruction at `0x2d8f816` passes the current count as a **positive** delta to `ChangeBuildCharges` at `0x2c28ae0`. Three charges therefore become six before the removal report and unconditional delayed destruction. This intermediate count remains observable until cleanup.

Direct Harvest Wonder start returns early if the city is missing. Otherwise it reads the wonder's whole progress, grants half in gold, adds half to the current order through the single-amount overload, removes the wonder order and construction, then reports and spends one charge. Fractional progress is discarded before the split. An empty queue retains the production share as overflow.

## Evidence and limits

The local research notes `c6-re/docs/linux-capture-readiness-effects.md` and `c6-re/docs/linux-hold-cycling-scan.md` identify the charge guards and the disabled Harvest Wonder check. The pinned Linux XP2 library supplied the handler bodies, hashes, report fields, request lookups and modifier arithmetic. The [direct checks](../tests/GameCore/Unit/Commands/Production.cpp) exercise both district handlers, registration, rejected requests, queue progress, completion, treasury changes, report order, movement, map removal and unchanged gameplay RNG using synthetic inputs. No engine run or archived production command replay was used.

Definition loading, modifier effect dispatch, observer selection and event subscribers remain external. The adapter assumes valid unit references and initialized production catalogs. It returns early for missing plots or cities where native starts generally assume valid inputs. The existing queue, wonder placement and unit lifetime implementations retain their documented limits.
