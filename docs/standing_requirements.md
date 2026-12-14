# Player standings

The ten [requirements](functions/standing_requirements.tsv) compare the
context player with the subject. Bind live player views and the turn-start
signal through `StandingQueries`. The host resolves the definition's
numeric arguments as Q8 and supplies the yield index or military domain.
Bound [tourism](tourism.md) players supply live Q8 totals. Unbound slots
use the host query. District signals carry the resolved city.
An absent player, missing score view or invalid yield index fails locally.

A positive ratio tests whether the subject reaches the context value
multiplied by that ratio. A negative ratio exchanges the two roles.
Income requires a nonzero ratio and a positive value on the leading side.
Population allows a pair of zero values when the minimum delta is zero.

| Measurement | Minimum delta | Default ratio | Difference calculation |
|---|---:|---:|---|
| Exploration | 5 | 0 | Widen unsigned revealed counts before subtraction |
| Military strength, population | 5 | 0 | Subtract in 32 bits, then take the absolute value |
| Gold income, cached yield | 5 | 0 | Shift the Q8 difference right by eight before taking its magnitude |
| Happiness | 2 | 0 | Divide each total by its city count in Q8, then use the yield calculation |
| Pillaged tiles | 5 | 332/256 | Widen signed counts before subtraction |
| Diplomatic favor | 10 | 332/256 | Widen signed counts before subtraction |
| Diplomatic victory points | 1 | 384/256 | Convert each Q8 value to integer before subtraction |
| Tourism | 100 | 332/256 | Truncate each float for the difference and retain fractions for the ratio |

The default 1.3 floating-point argument passes through the XP2 fixed-point
float assignment at `0x1fceb70`, yielding 332/256. At `0x1fccdb0` the signed
right shift rounds negative fractions down. Consequently a yield difference
of −4.00390625 meets a minimum delta of five.

Population refreshes on city creation or population changes for any owner.
Happiness refreshes on either player's building and district events. The
other eight rules refresh on the context player's turn start. Tests use
synthetic values and event sequences checked against the pinned XP2
instructions. The archived replay lacks a direct comparison for these rules.

## Buildings, military units and Great People

The [tests](../tests/GameEffects/Requirements/Standing.cpp) bind each player's city and building records, unit statistics and Great People timeline. The context and subject share building definitions. Building completion refreshes the wonder ratio only when the low byte of the count is nonzero and the definition is a wonder. The last boolean flag is ignored. Either player's wonders count. Both wonder and Great Person comparisons reject a pair of zero counts. A positive ratio compares subject against context, and a nonpositive ratio reverses the direction. The Great Person check also requires an absolute difference of at least one by default.

Use the context player's live points component and the game Great People manager for the class check. Its query requires a spawn location. Any unit of the requested class can trigger a refresh. The comparison of earned people instead filters on unit owner. The military minimum uses context combat unit statistics. Forward creation and destruction events with the resolved owner, combat flag and Great Person class. The synthetic event views borrow these values for immediate delivery.

## Wall levels

Use shared ownership for this requirement. XP2 registers five weak callbacks. Founding, destruction, building construction, removal and pillage changes refresh the level only for the subject's city. Supply the outer defense hit points and resolved prerequisite indices in definition order.

Only definitions with positive outer defenses qualify. Count all matching buildings in the subject's cities, including pillaged buildings and types still locked for the context player. Multiply that count by the number of qualifying definitions. Divide by the number of cities times the number of definitions the context has unlocked. Civic and technology requirements both apply. XP2 computes each product in 32 bits before single-precision division. A missing denominator fails both checks. Above and below are strict, so equality also fails both.
