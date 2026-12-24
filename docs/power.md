# Power from strategic resources

Preserve player iterator order after any city transfers.

The stockpile and [climate manager](unit_activation.md) share resource indices. Power always uses the network's climate
manager. Both calls use usage 0.

## Order and arithmetic

1. Each city clears temporary power and zeroes the amounts on its incoming and outgoing
   records, retaining their keys. An active
   project can satisfy a city even with a numerical shortage.
2. Positive-output fuels with positive unreserved owned stock are sorted once. Compare
   output, unreserved stock, current Q8 accumulation and resource index, all descending.
   Traverse matching buildings in definition order and their unpillaged copies in city order.
   Each plant needs a plot and a district, including plants with zero regional range.
3. Visit other cities in
   roster order, testing distance from the target center to the plant plot. Carry surplus
   between these calls only.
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
`0xeb589825` every ten turns. The initial last notification turn is zero.

## Evidence

The Linux research in `c6-re/evidence/linux/city-power-activation.json` and
`iron-mine-source/annotations.json` identifies the surrounding recalculation and
stockpile paths. The [function records](functions/power.tsv) use the pinned Linux XP2
library's demangled disassembly and local inventory call edges. Division and ceiling
follow `0x1fe55e0` and `0x20de330`. The notification default comes from `0x28be590`. A zero adjusted output
would reach a native integer division by zero. Component IDs use a 16-bit owner sentinel and
a 32-bit object sentinel. The component validity address is shared with blocking.

## Live sources and cache snapshots

The plot query at
`0x28bed00` requires a positive percentage modifier and scales only the first
matching coordinate in Q8, including a depleted row. The predicate at
`0x28bfc30` compares coordinates without validating the plot or checking source
type. The tourism calculation calls this function at `0x2a7ac79`.

The cache preserves raw source amounts.
Its plot queries skip invalid locations, combine free rows by location, and
combine generated rows by location and fuel while retaining the first recipient.

GNU objdump comparisons of native and local object code checked the sequence
of getter, clear, construction and insertion calls in Fill, vector construction,
unwind and destruction order, and the city copy and move overloads in generated
rows. The five reflection defaults initialize Q8 fields, coordinates and city
IDs where present. They leave scalar tags, counts and flags for Fill to write.
These checks establish selected field and call ordering only.
