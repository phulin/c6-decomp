# Power from strategic resources

[Player resource maintenance](../src/GameCore/City/Power.cpp) resets the player's per-resource power demand,
pays [building maintenance](stockpile.md) and runs power conversion. Bind `PlayerUpkeep::power`
to a [PowerNetwork](../include/GameCore/City/Power.hpp) for the same player. Use the city's live
`CityTurnState::power`, building collection, queue and [power rules](city_turn.md) in each
`PowerCity`. Preserve player iterator order after any city transfers. Supply the map,
Building_XP2 rows joined to buildings and fuel, and a plot lookup into live
`RegionalDistrict` records. Keep borrowed objects and roster storage alive throughout maintenance.

The stockpile and [climate manager](unit_activation.md) share resource indices. Supply a
stockpile consumption row and a climate definition for each fuel, including fuels with zero CO2.
Building maintenance uses the network's climate manager unless the existing
`ResourceEffects::consume_for_building` hook is bound. Power always uses the network's climate
manager. Both calls use usage 0. Without a network, maintenance still resets demand and pays
building costs using the supplied hooks.

## Order and arithmetic

1. Each city clears temporary power and zeroes the amounts on its incoming and outgoing
   records, retaining their keys. A fully supplied roster ends the pass here. An active
   project can satisfy a city even with a numerical shortage.
2. Positive-output fuels with positive unreserved owned stock are sorted once. Compare
   output, unreserved stock, current Q8 accumulation and resource index, all descending.
   Traverse matching buildings in definition order and their unpillaged copies in city order.
   Each plant needs a plot and a district, including plants with zero regional range.
3. A plant starts with zero surplus and supplies its own city first. When the base range is
   positive, add the district's range bonus after local conversion. Visit other cities in
   roster order, testing distance from the target center to the plant plot. Carry surplus
   between these calls only. A fully supplied city passes the surplus through.
4. Apply available surplus first. Read the remaining shortage and add the **recipient's**
   assigned governor bonus to the base output per fuel. Divide in signed Q8, truncating
   before taking the ceiling. At four power per fuel, a shortage of 1025 raw Q8 gives a
   quotient of 256 raw Q8, so one fuel is requested and one raw Q8 remains missing.
5. Cap the request at current unreserved owned stock. Increase power demand by this amount,
   debit the stockpile, call climate and read the shortage again. A zero debit still reaches
   the stockpile change routine. Burning fuel leaves the separate accumulation rate unchanged.
   Climate uses the base output. The conversion result records all newly generated power,
   including unused surplus.
6. Incoming records group power by generator and resource. Outgoing records group delivered
   power and consumed fuel by recipient, resource and plant plot. Each nonzero accepted
   temporary change updates the recipient, updates the generator if found, recalculates
   the recipient's demand and then dispatches its resource signal. Free power is separately
   grouped by source type and plot.

The resource block `0x1153df52` surrounds the conversion loop even when the eligible list
is empty. A visible plant with positive consumption and generation reports the delivered
whole amount after removing its last surplus. Event `0x37fae0c3` follows the block with
the first sorted resource if there was one. Cities still short of power can send
`0xeb589825` every ten turns. The initial last notification turn is zero. Supply
`PowerNetwork::turn` for this check. Signal listeners, visibility and event delivery
are external.

## Evidence and limits

The Linux research in `c6-re/evidence/linux/city-power-activation.json` and
`iron-mine-source/annotations.json` identifies the surrounding recalculation and
stockpile paths. The [function records](functions/power.tsv) use the pinned Linux XP2
library's demangled disassembly and local inventory call edges. Division and ceiling
follow `0x1fe55e0` and `0x20de330`. The notification default comes from `0x28be590`.
The modifier accepts an externally resolved numeric Amount. A zero adjusted output
would reach a native integer division by zero. The C++ implementation throws
`std::domain_error` in that case. Component IDs use a 16-bit owner sentinel and
a 32-bit object sentinel. The component validity address is shared with blocking.

[Direct tests](../tests/GameCore/City/Power.cpp) use synthetic rules, stockpiles, governors and city
rosters. They exercise callback ordering, fractional demand, wrapped range, depleted
stock and repeated maintenance. No direct RNG call was identified in these routines.
Subscriber behavior and RNG consumption are external. No live engine comparison was run.

## Live sources and cache snapshots

The four source getters borrow the live city vectors. The plot query at
`0x28bed00` requires a positive percentage modifier and scales only the first
matching coordinate in Q8, including a depleted row. The predicate at
`0x28bfc30` compares coordinates without validating the plot or checking source
type. The surrounding tourism calculation at call site `0x2a7ac79` remains pending.

[Cache fill](../src/GameCore/Cache/City/Power.cpp) takes the same power context
as city activation. It samples totals and project flags before rebuilding each
list with positive rows in live order. The cache preserves raw source amounts.
Its plot queries skip invalid locations, combine free rows by location, and
combine generated rows by location and fuel while retaining the first recipient.
The event-stream overload of Update remains pending.

The focused power check exercises cache refresh after resetting generation,
project override, fixed-vector overflow and independent snapshot ownership.
GNU objdump comparisons of native and local object code checked the sequence
of getter, clear, construction and insertion calls in Fill, vector construction,
unwind and destruction order, and the city copy and move overloads in generated
rows. The five reflection defaults initialize Q8 fields, coordinates and city
IDs where present. They leave scalar tags, counts and flags for Fill to write.
These checks establish selected field and call ordering only. The simulator
uses existing worker city IDs and standard vectors for live rows and converts
IDs to typed city components when filling the EASTL cache.
