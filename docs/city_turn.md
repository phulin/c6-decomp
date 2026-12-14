# City activation

The [function records](functions/city_turn.tsv) follow Linux XP2 build 15296837. The player manager at `0x2ba0b60` calls the city's `0x28c8f50` during first activation. The test binds the existing `ActivationEffects::ActivateCity` to `GameCore::City::TurnManager`, then checks when the player manager transfers a city and runs resource maintenance. A detached city manager returns immediately.

The Granary fixture runs two activations through the turn processor.
One human owns the city. An externally selected Monument enters the
city operation queue before the End Turn action in the same message
batch. Turn completion clears idle overflow, so reversing that order
would lose the Granary's remaining production. The test checks that the
Monument retains all 1023 Q8 overflow through deactivation, then receives
2303 Q8 progress on the next activation. The initial Granary progress,
building catalog and world inputs are supplied.

See [city save records](city_stream.md) for the XP2 reload path and the two archived Granary activation comparisons.

## Ordered state changes

1. The build queue applies salvage and production to the front order. Bind `CityTurnInputs::yields` to the same city, queue, workers and buildings to calculate the selected and generic production yields, reset project yields, and query food again after production. `BuildingCompletion` supplies the live building collection, era and economic rules.
2. The local `ResolveGrowth` adapter refreshes ownership, pillage and creation era on copies of the building definitions. Growth sees the new queue and buildings, the current power balance and the workers assigned at that point. Food, housing and amenities use the existing growth queries. Without the full yield binding, if plot food is empty and population effects are bound, the adapter queries each worked plot through the same yield provider as citizen assignment. Explicit plot food takes precedence. The adapter requires one row per building and rejects a catalog length mismatch before production. It binds the live project queue and optional start-era rates. After population changes, the [growth notification checks](growth.md#growth-notifications) refresh housing and amenities in order before border expansion. Supply the turn, owner, city ID and delivery callback through `growth_turn`.
3. Border expansion consumes culture at most once. The cost raises the signed product of the prior culture acquisition count and multiplier to the supplied single-precision exponent in double precision. XP2 truncates before adding the first cost and adjusting for speed. A missing civilization level leaves the cache alone. A level forbidden to annex still refreshes it.
4. Cultural identity runs before citizen reassignment. When `CityTurnInputs::population` is bound, growth already applies worker and religion changes before border expansion. The later assignment pass uses the same city's citizen records. Leaving the binding empty delegates this second pass to `assign_citizens`. When `identity` is bound, the same [loyalty](identity.md) balance feeds production and growth. Activation reads the updated religious majority, changes loyalty and copies the pending recipient to the player's city record. The player manager checks that record after visiting the cities. The host applies the actual transfer.
5. Combat visits district IDs in order, skipping unresolved IDs. Positive urban defenses supersede building hit points. Free Cities use the free city at this location. The fallback sums owned buildings even if pillaged. Districts require positive garrison hit points to gain those outer defenses. An eligible district replaces its remaining attacks with the city's count. Other districts retain their values.
6. The city clears the project production flag, then recalculates required power. Only major owners contribute unpillaged buildings, the current production project and modifier demand. The separate project power override can qualify the city as fully powered despite a positive shortage.

XP2 resets required power **before** sampling the initial shortage. Thus repeated activations in deficit can each send event `0xd210fbfb`. A game signal runs after rebuilding sources and before recording the first positive supply. Its subscribers can change the final shortage. Leaving the signal unset models the missing game branch. Supply an empty callable for a game without subscribers.

## Border choice and randomness

XP2 stores two different counts in city culture. The territory count
at offset `0x0c` increases during annexation at `0x2880820` and decreases
for the previous city at `0x28808e5`. The culture count at `0x10` increases
at `0x2880457` after annexation returns. Only the latter feeds the next
culture cost at `0x28804e8`. Founding, gold purchases and city swaps
therefore leave that cost unchanged. The current city record stores both
counts and restores them directly into the live city.

`World::CultureBorders(city)` binds the gameplay RNG, ownership, candidate
query and annexation to that city's world. Supply the capability, level and
cost parameters before activation. `GameCore::City::Culture::GetTurnsLeft` uses the
stored Q8 amount and the city's current yield before the expansion modifier.
It returns −1 for a nonpositive rate and consumes no RNG.

`GetBuyablePlotList` walks signed map deltas with the first coordinate outermost. Unowned plots must touch a plot held by this player and purchased by this city. Visible resources bypass the water and outer ring penalties. Their own discount applies only within three tiles. A camp adds the ring cost. Other improvements, wonders, current owner yields and adjacent unowned resources and wonders contribute to the signed score. An adjacent unowned wonder within three tiles earns one additional discount across all such neighbors. The lowest score wins, retaining ties and repeated wrapped visits in encounter order.

`GameCore::City::Placement::BuyablePlots` supplies the live map and city to the same ranking loop as isolated `CulturePlot` rows. Bind [plot yields](plot_yield.md) before founding. The eight `plot_influence` defaults follow the stock `PLOT_INFLUENCE_*` entries in `Base/assets/gameplay/data/globalparameters.xml`. The improvement builder in `grants.entry` supplies the camp index when present. Otherwise supply `barbarian_camp` if the map has camps.

XP2 checks the plot owner and then the purchasing city ID at `0x28822c7`–`0x288233c`. A signed positive base score gates the first resource query at `0x2881fbe`. The owner's resource rules evaluate the actual plot resource, independent of the remembered resource layer. Each eligible visit calls `GetYield` in definition order with the expanding player and natural-only disabled at `0x28820b0`. The later neighbor pass reads only unowned neighbors' resources and wonders. Supply the player slot, current resource unlocks, definitions and any yield services reached by those plots.

`GetNextBuyablePlot` uses the supplied gameplay stream. A nonempty list consumes one draw with a 16-bit bound, including a singleton. A valid unowned cached plot bypasses the first selection. If it cannot be used, expansion recomputes the list after paying culture. Culture stays spent if no plot exists. The final refresh asks again after any annexation. The Granary test uses isolated rows. The [founding checks](../tests/GameCore/City/Founding.cpp) exercise live queries, including a newly eligible third-ring plot and repeated wrapped visits. The [capture fixture](melee_operations.md) checks the final claims and gameplay RNG against recorded endpoints.

## Evidence and limits

* Local inventory edges, demangled disassembly of the pinned Linux library and the prior research in `c6-re/docs/linux-granary-growth.md`, `docs/linux-culture-annexation.md`, `evidence/linux/granary-turn-source.asm`, `evidence/linux/city-capture-buyable-contract.json` and `evidence/linux/city-power-activation.json` establish the control flow and arithmetic.
* The two-round Granary check uses the reported food progression 3839 → 767 → 1535 Q8, population 1 → 2 → 2, housing 6 → 8 and first overflow 1023 Q8. The next Monument order and border data are test inputs. The live [city yields](city_yield.md) give four production, then five after the second worker joins. The production rates derive from synthetic terrain and a two-production Palace. Both construction plots come from the city center. The citizen manager assigns the initial worker at founding and a second worker during growth. Both use [plot yields](plot_yield.md) calculated from synthetic terrain and a city center. A synthetic bonus of 128 Q8 faith per citizen contributes 128 then 256 Q8. Unused Great People points from the first round add another 128 Q8 on the second activation. The Palace and citizens supply science and culture before growth each round. Actual religion callbacks change unaffiliated followers from one to two and pressure from 12800 to 25600 Q8. The treasury goes from 2560 to 6144 Q8 using five gold from the Palace and a synthetic city bonus of two to reproduce the recorded final 1792 Q8 income in both rounds. See [religion](religion.md) and [treasury](treasury.md) for the underlying observations. The district, power, transfer and RNG assertions exercise synthetic cases. A second-turn modifier of −150 loyalty forces a collapse. The identity manager chooses the Free Cities player and the player manager dispatches the transfer after power recalculation. This batch ran C++ unit tests only. No original engine or full turn differential ran.
* A [governor](governors.md) assigned before the first activation grants eight pressure immediately. With the synthetic two-turn establishment time, the second activation attaches both 15 percent bonuses after science and culture have been collected. The loyalty test keeps this pressure active during the forced collapse.
* Use the supported order types and the [production](production.md) and [growth](growth.md) components within their supported subsets. Territory mutations, loyalty, district lookups, yield and visibility inputs, definition joins, power supply and event subscribers require external state. Player upkeep runs through the bound managers with synthetic defaults for unrelated inputs. There is no new CLI or snapshot format.

## City combat state and effects

The [city combat records](functions/city_combat_state.tsv) extend the state restored in step 5. Linux XP2 `0x2871b60` clears the strength modifiers, protection, hit point bonus and range on the bound city. The city instance initializes its separate attack allowance. An attacks-per-turn effect changes that allowance and then adjusts the city center's remaining count, which has a zero floor. Other districts pick up the new allowance during restoration. The district range effect edits a city-wide modifier and fails when the district has no city.

The host resolves effect arguments. Numeric arguments default to zero and round down from signed Q8 using `0x1fccdb0`. Urban defenses replace the player value. Removal stores one if the original argument rounded to zero and zero otherwise. Bind the same player building production to the city queue and to the player's city rules. Free Cities still use the supplied local defense value. Siege protection takes a boolean and removal stores its inverse. Each write recomputes the center's status through the siege manager, even when the protection flag stays the same. The manager needs the current city's roster entry, a center district and the usual siege queries.

With `MeleeContext::cities` bound, attack and defense query the working city on the defender's plot. The friendly bonus includes the city's owner, friendly teams and its suzerain. Positive religious strength excludes both city bonuses. The anti-air modifier uses the target plot's owning city. Supply the two plot coordinates, world and relation queries. The inner and outer strength values are available to callers. District base defense strength calculation remains external.

Evidence comes from `c6-re/docs/linux-city-range-attack-notification.md`, the Linux XP2 inventory and disassembly of the pinned build, including the additional exports at `0x2343800` and `0x23cfe20`. The direct C++ checks use synthetic cities, plots and relation callbacks. No original engine comparison was run for these effects.
