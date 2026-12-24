# City activation

The [function records](functions/city_turn.tsv) follow Linux XP2 build 15296837. The player manager at `0x2ba0b60` calls the city's `0x28c8f50` during first activation. A detached city manager returns immediately.

See [city save records](city_stream.md) for the XP2 reload path and the two archived Granary activation comparisons.

## Ordered state changes

1. The build queue applies salvage and production to the front order.
2. Growth sees the new queue and buildings, the current power balance and the workers assigned at that point. Food, housing and amenities use the existing growth queries. Explicit plot food takes precedence. After population changes, the [growth notification checks](growth.md#growth-notifications) refresh housing and amenities in order before border expansion.
3. Border expansion consumes culture at most once. XP2 truncates before adding the first cost and adjusting for speed. A missing civilization level leaves the cache alone. A level forbidden to annex still refreshes it.
4. Cultural identity runs before citizen reassignment. The later assignment pass uses the same city's citizen records. When `identity` is bound, the same [loyalty](identity.md) balance feeds production and growth. Activation reads the updated religious majority, changes loyalty and copies the pending recipient to the player's city record. The player manager checks that record after visiting the cities.
5. Combat visits district IDs in order, skipping unresolved IDs. Positive urban defenses supersede building hit points. Free Cities use the free city at this location. The fallback sums owned buildings even if pillaged. Districts require positive garrison hit points to gain those outer defenses. An eligible district replaces its remaining attacks with the city's count. Other districts retain their values.
6. The city clears the project production flag, then recalculates required power. Only major owners contribute unpillaged buildings, the current production project and modifier demand. The separate project power override can qualify the city as fully powered despite a positive shortage.

XP2 resets required power **before** sampling the initial shortage. Thus repeated activations in deficit can each send event `0xd210fbfb`.

## Border choice and randomness

XP2 stores two different counts in city culture. The territory count
at offset `0x0c` increases during annexation at `0x2880820` and decreases
for the previous city at `0x28808e5`. The culture count at `0x10` increases
at `0x2880457` after annexation returns. Only the latter feeds the next
culture cost at `0x28804e8`. Founding, gold purchases and city swaps
therefore leave that cost unchanged. The current city record stores both
counts and restores them directly into the live city.

`GameCore::City::Culture::GetTurnsLeft` uses the
stored Q8 amount and the city's current yield before the expansion modifier.
It returns −1 for a nonpositive rate and consumes no RNG.

`GetBuyablePlotList` walks signed map deltas with the first coordinate outermost. Unowned plots must touch a plot held by this player and purchased by this city. Visible resources bypass the water and outer ring penalties. Their own discount applies only within three tiles. A camp adds the ring cost. Other improvements, wonders, current owner yields and adjacent unowned resources and wonders contribute to the signed score. An adjacent unowned wonder within three tiles earns one additional discount across all such neighbors. The lowest score wins, retaining ties and repeated wrapped visits in encounter order.

The eight `plot_influence` defaults follow the stock `PLOT_INFLUENCE_*` entries in `Base/assets/gameplay/data/globalparameters.xml`.

XP2 checks the plot owner and then the purchasing city ID at `0x28822c7`–`0x288233c`. A signed positive base score gates the first resource query at `0x2881fbe`. The owner's resource rules evaluate the actual plot resource, independent of the remembered resource layer. Each eligible visit calls `GetYield` in definition order with the expanding player and natural-only disabled at `0x28820b0`. The later neighbor pass reads only unowned neighbors' resources and wonders.

A nonempty list consumes one draw with a 16-bit bound, including a singleton. A valid unowned cached plot bypasses the first selection. If it cannot be used, expansion recomputes the list after paying culture. Culture stays spent if no plot exists. The final refresh asks again after any annexation.

## Evidence

* Local inventory edges, demangled disassembly of the pinned Linux library and the prior research in `c6-re/docs/linux-granary-growth.md`, `docs/linux-culture-annexation.md`, `evidence/linux/granary-turn-source.asm`, `evidence/linux/city-capture-buyable-contract.json` and `evidence/linux/city-power-activation.json` establish the control flow and arithmetic.
* The live [city yields](city_yield.md) give four production, then five after the second worker joins. The citizen manager assigns the initial worker at founding and a second worker during growth. Unused Great People points from the first round add another 128 Q8 on the second activation. Actual religion callbacks change unaffiliated followers from one to two and pressure from 12800 to 25600 Q8. See [religion](religion.md) and [treasury](treasury.md) for the underlying observations. The identity manager chooses the Free Cities player and the player manager dispatches the transfer after power recalculation.
* A [governor](governors.md) assigned before the first activation grants eight pressure immediately. The loyalty test keeps this pressure active during the forced collapse.

## City combat state and effects

The [city combat records](functions/city_combat_state.tsv) extend the state restored in step 5. Linux XP2 `0x2871b60` clears the strength modifiers, protection, hit point bonus and range on the bound city. The city instance initializes its separate attack allowance. An attacks-per-turn effect changes that allowance and then adjusts the city center's remaining count, which has a zero floor. Other districts pick up the new allowance during restoration. The district range effect edits a city-wide modifier and fails when the district has no city.

Numeric arguments default to zero and round down from signed Q8 using `0x1fccdb0`. Urban defenses replace the player value. Removal stores one if the original argument rounded to zero and zero otherwise. Siege protection takes a boolean and removal stores its inverse. Each write recomputes the center's status through the siege manager, even when the protection flag stays the same. The manager needs the current city's roster entry, a center district and the usual siege queries.

The friendly bonus includes the city's owner, friendly teams and its suzerain. Positive religious strength excludes both city bonuses. The anti-air modifier uses the target plot's owning city. The inner and outer strength values are available to callers.

Evidence comes from `c6-re/docs/linux-city-range-attack-notification.md`, the Linux XP2 inventory and disassembly of the pinned build, including the additional exports at `0x2343800` and `0x23cfe20`.
