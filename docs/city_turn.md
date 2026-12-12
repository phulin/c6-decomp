# City activation

The [function records](functions/city_turn.tsv) follow Linux XP2 build 15296837. The player manager at `0x2ba0b60` calls the city's `0x28c8f50` during first activation. The test binds the existing `ActivationEffects::ActivateCity` to `CityTurnManager`, then checks when the player manager transfers a city and runs resource maintenance. A detached city manager returns immediately.

## Ordered state changes

1. The build queue applies salvage and production to the front order. `BuildingCompletion` supplies the live building collection, era and economic rules.
2. The local `ResolveGrowth` adapter refreshes ownership, pillage and creation era on copies of the building definitions. Growth sees the new queue and buildings, the current power balance and the workers assigned at that point. Food, housing and amenities use the existing growth queries. The adapter requires one row per building and rejects a catalog length mismatch before production.
3. Border expansion consumes culture at most once. The cost raises the signed product of the prior acquisition count and multiplier to the supplied single-precision exponent in double precision. XP2 truncates before adding the first cost and adjusting for speed. A missing civilization level leaves the cache alone. A level forbidden to annex still refreshes it.
4. Cultural identity and citizen assignment run synchronously through supplied managers. A transfer decision remains on the player's city record for the later player pass.
5. Combat visits district IDs in order, skipping unresolved IDs. Positive urban defenses supersede building hit points. Free Cities use the free city at this location. The fallback sums owned buildings even if pillaged. Districts require positive garrison hit points to gain those outer defenses. An eligible district replaces its remaining attacks with the city's count. Other districts retain their values.
6. The city clears the project production flag, then recalculates required power. Only major owners contribute unpillaged buildings, the current production project and modifier demand. The separate project power override can qualify the city as fully powered despite a positive shortage.

XP2 resets required power **before** sampling the initial shortage. Thus repeated activations in deficit can each send event `0xd210fbfb`. A game signal runs after rebuilding sources and before recording the first positive supply. Its subscribers can change the final shortage. Leaving the signal unset models the missing game branch. Supply an empty callable for a game without subscribers.

## Border choice and randomness

`GetBuyablePlotList` walks signed map deltas with the first coordinate outermost. Unowned plots must touch a plot held by this player and purchased by this city. Visible resources bypass the water and outer ring penalties. Their own discount applies only within three tiles. A camp adds the ring cost. Other improvements, wonders, current owner yields and adjacent unowned resources and wonders contribute to the signed score. An adjacent unowned wonder within three tiles earns one additional discount across all such neighbors. The lowest score wins, retaining ties and repeated wrapped visits in encounter order.

`GetNextBuyablePlot` uses the supplied gameplay stream. A nonempty list consumes one draw with a 16-bit bound, including a singleton. A valid unowned cached plot bypasses the first selection. If it cannot be used, expansion recomputes the list after paying culture. Culture stays spent if no plot exists. The final refresh asks again after any annexation. Bind the list callback to the current map and plot data. The Granary test demonstrates this binding.

## Evidence and limits

* Local inventory edges, demangled disassembly of the pinned Linux library and the prior research in `c6-re/docs/linux-granary-growth.md`, `docs/linux-culture-annexation.md`, `evidence/linux/granary-turn-source.asm`, `evidence/linux/city-capture-buyable-contract.json` and `evidence/linux/city-power-activation.json` establish the control flow and arithmetic.
* The two-round Granary check uses the reported food progression 3839 → 767 → 1535 Q8, population 1 → 2 → 2, housing 6 → 8 and first overflow 1023 Q8. The next Monument order, production rates, worker choices, plot food and border data are test inputs. The district, power, transfer and RNG assertions exercise synthetic cases. This batch ran C++ unit tests only. No original engine or full turn differential ran.
* Use prevalidated orders and the [production](production.md) and [growth](growth.md) components within their supported subsets. Territory mutations, loyalty, population effects, district lookups, yield and visibility inputs, definition joins, power supply and event subscribers require external state. The player loop in the test supplies inert unrelated managers. There is no new CLI or snapshot format.
