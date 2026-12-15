# Player treasury in Gathering Storm

`GameCore::Player::Treasury::DoTaxForGold` updates one player's treasury and each supplied city's
outstanding siphoned gold. It returns the number of disband attempts. Bind
`TreasuryInputs::unit_manager` to the live [unit lifetime manager](unit_lifetime.md)
and index `units` by definition to carry them out. An explicit disband handler
takes precedence. With neither binding the attempts only contribute to the
return value.

```cpp
GameCore::Player::Treasury treasury{0};
treasury.SetGoldBalance(10 * 256);
GameCore::City::Gold cities[]{{7 * 256, 2}};
const auto disbands = treasury.DoTaxForGold({.cities = cities});
// Balance 15 gold, net income 5, income excluding trade 7, no siphon left.
```

Fields ending in `_q8`, balance, rate, interest, income, gold yield and
`GetTotalMaintenance` use signed 32-bit Q8. Individual maintenance getters
return whole gold.
A percentage of 2.5 is 640. Costs, deal amounts, siphon counters, delegations,
embassies and monopoly income use whole gold. Spans borrow live data for the
call. The treasury owns its player ID, balances, modifiers, income caches and
ordered list of deal keys. The caller supplies current city yields, building
costs, district status, formation counts, deal item lookups and other resolved
player contributions in `TreasuryInputs`. Use one entry per definition, with
counts from the applicable player stats. Live bindings can replace the costs,
district flags and unit counts as described below. Omitted inputs default to no
contribution, enabled gold and no anarchy.

Live `GameCore::City::Gold::rates` supplies the same city yield to income and siphon
calculations. Without a binding the city uses `yield_q8`. The positive park
rate branch at `0x2b9a62f` multiplies each city's whole park tourism by the
rate before the accumulated total is converted to Q8. The treasury test
uses a synthetic positive rate. Stock rules have a zero rate.
`CalculateGoldYield` exposes the base and combined percentage independently.

## Evidence and ordering

Linux `libGameCore_XP2.so` build 15296837 has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The following RVAs come from its symbols and instructions.

| Operation | Linux RVAs | Observed behavior |
|---|---|---|
| Tax | `0x2b99d30` | Capability `0x798f719c` gates the entire step. Store gross yield, subtract siphons, subtract maintenance, refresh the separate income cache, apply the net change, then handle bankruptcy. |
| Yield | `0x2b99e90`, `0x2b9a450` | Anarchy returns zero. Otherwise sum city gold, park income, beliefs, influence tokens, tributaries, incoming deals, delegations, embassies, positive permitted monopoly income, capped interest on the opening balance and the rate adjustment. Apply the combined tribute and Great People percentage once. |
| Siphons | `0x2b99ee0`, `0x2b9c880` | For positive outstanding amounts take the smaller of that amount and the city's floored yield. Subtract it from the whole city counter. This also runs in anarchy. |
| Maintenance | `0x2b9a070`, `0x2b9b400`, `0x2b9b6d0`, `0x2b9b940`, `0x2b9bc60` | Add building costs, present districts unless all pillaged, units, WMD upkeep and outgoing deals. For a positive unit cost, round formation cost before applying each discount, then multiply the positive remainder by count. A positive WMD modifier divided by 100 gives a Q8 multiplier, otherwise use one. |
| Income excluding trade | `0x2b9a0c0`, `0x2b9b140` | Recompute gross yield before the balance changes. Subtract incoming payments and add outgoing payments at face value. Ignore missing items. Appending permits duplicate keys. Removal erases every match. Both operations refresh this cache. |
| Balance and rate | `0x2b9a240`, `0x2b9a3a0`, `0x2b9ad80`, `0x2b35590`, `0x2b9ac30`, `0x2b9ad00` | Balance addition saturates. A changed Q8 balance or rate produces a player report followed by an optional whole-balance signal. Multiplication scales by 100 plus the supplied percentage and saturates. Rate and interest changes add normally, then interest is floored at zero. |
| Read access | `0x206f700`, `0x2b3d410`, `0x2b9c960`, `0x20a8d60`, `0x206f350`, `0x271a2d0` | Balance, rate, interest percentage, net income, income excluding trade and whole amenity penalty. |
| Affordability | `0x2b9b1f0`, `0x2b9b270`, `0x2b9b2f0`, `0x2b9b380` | The unit, building, plot and district checks share a signed comparison against the floored balance. A missing city fails. All four resolve the bound city and get a fresh quote. Units include the requested formation. `CanAfford` is the common comparison helper. |
| Bankruptcy | `0x2b9a280`, `0x2b9ae00` | A negative balance incurs one amenity loss plus another and a disband attempt per ten whole gold of debt after flooring the signed balance. Even −9 gold minus one Q8 unit triggers a disband. The tax routine resets negative balances to zero after penalties. A nonnegative turn clears the amenity penalty. |

### Bankruptcy and disbanding

`ApplyBankruptcyPenalties` reads the floored balance once. The two thresholds
are independent. A negative balance above the amenity line leaves the previous
penalty alone. At or below the line the penalty is one plus the signed quotient
of the excess debt and the amenity interval. Disband attempts follow the same
calculation with their own line and interval. A negative quotient suppresses
the disband loop. Every negative balance generates one notification request
(`0x6de806ec`) after all attempts, before the tax routine resets the balance.

`DisbandUnit` scans the current owner's roster in recycled slot order. Base
maintenance must exceed both zero and the discount. A strict new minimum in
either paired child count or promotion count replaces the selected ID, with
independent running minima. ID zero or a failed lookup stops the attempt.
XP2 copies the plot before calling the unit manager with delayed death and
player −1, then requests notification `0x4d7a243b` with the saved location
and unit type. The removal path unlinks paired children. The scan has no
delayed-death filter, so another attempt can select a unit already removed
from the plot until the host runs delayed cleanup. The separate
`SelectUnitToDisband` query shares the selection logic for resolved inputs.

### Maintenance accounting

Each calculation takes an optional `MaintenanceSteps` output. It is replaced
on each call. The zero-value checks in `0x2128a70` and `0x28b8090` suppress
empty steps. `CalculateTotalMaintenance` returns a `GameAttribute` with the
four subtotals added to its base. The first three calls always disable nested
tracking. Only the outgoing deals have nested detail. The [deal manager](deals.md)
binds the amount, duration and enactment turn. Supply `current_turn` for the
remaining-turn field, computed as duration minus current turn plus enactment
turn, with no expiration clamp. The output uses definition indices, city
positions and player IDs in place of localized names.

* Bind `GameCore::City::Gold::record` and `buildings` to read live building presence and
  pillage at `0x2868500`. Positive per-tile and per-sea-level multipliers use
  the bound climate manager's flood barrier cost directly. A bound
  `district_state` checks completion and whether all copies are pillaged.
  The city pays once per qualifying district type.
* `CalculateBuildingMaintenance` (`0x2b9be00`) and
  `CalculateDistrictMaintenance` (`0x2b9c180`) are separate queries outside
  taxation. Ordinary buildings use the player's count, which includes pillaged
  copies. For flood barriers only intact copies contribute and only a positive
  subtotal is recorded. The district query counts every intact completed copy.
  The whole-gold wrappers are at `0x2b9c120` and `0x2b9c2b0`.
* A bound `stats` replaces formation counts with
  `GetNumUnitsOfType(type, formation, false, false)`. Each tracked unit step
  carries the rounded cost, discount and count. WMD counts are supplied.
  The whole-gold wrappers at `0x2b9c310` and `0x2b9c370` shift only the final
  sum. Taxation retains the fractional part.

### Lifecycle and effects

Construction binds the player ID. `Initialize` (`0x2b99af0`) rebinds it, resets
the fields and assigns the participant archive ID using component type 36.
`Reset` (`0x2b99b90`) clears balances, income caches, penalties, discounts,
dispersal amounts and deal keys silently. Absent improvement entries read
as zero in the sparse table. `Uninitialize` (`0x2b99cf0`) clears the two
collections and invalidates the archive ID while retaining the scalar state.

The seven [effect families](../include/GameEffects/Effects/Treasury.hpp) in [the function records](functions/cities.tsv)
accept resolved arguments. Interest retains Q8 precision. Dispersal,
maintenance, upgrades and balance multiplication first floor the argument.
`AdjustMultiplyTreasury::Apply` changes the balance and returns false at
`0x234dcfc`. Removal is unsupported. Other effects reverse their original
amount through the same mutators. The host supplies effect activation,
notification delivery and game signal subscribers. The upgrade percentages
are stored separately for ordinary and levied units. Consumers with resolved
discount inputs must bind the appropriate values.

No live comparison was run for these paths. Direct tests cover synthetic
callbacks, counts and state changes. The disband test also checks the gameplay
RNG counter across two attempts and paired removal.

### Numeric rules

The Granary fixture's `rules/gameplay.sqlite` has SHA-256
`c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`.
Its `GlobalParameters` set the interest cap to 1000, the first amenity and
disband thresholds to 0 and −10, both subsequent intervals to −10, the corps
and army multipliers to 1.5 and 2, and park gold per tourism to zero. These
values are the defaults. `BankruptcyRules` allows separate thresholds and
nonzero intervals. The other constants remain fixed except for the supplied
park rate.

Ordinary arithmetic keeps the low 32 bits (`0x1fcdc10`, `0x1fceae0`,
`0x1fe4aa0`, `0x1fe5330`, `0x2128a70`). Whole extraction uses arithmetic
shift (`0x1fccdb0`). Rounding adds the high fractional bit to that result
(`0x206f400`). Attribute percentages use the signed 64-bit product divided
by 25600 toward zero before adding to the base (`0x1fe53a0`, `0x1fe7310`).
Balance saturation is separate (`0x294ae50`, `0x2b9c990`).

## Archived checks

See the [player economy stream](player_economy_stream.md) for complete Treasury
record comparisons and live player bindings.

Both checks use local original observations under `c6-re/artifacts`. The
version 10 treasury writer at `0x2b99260` places balance, income excluding trade,
amenity loss and net income at byte offsets 4, 12, 16 and 36 in the record.

* In `linux-granary-growth/native-1/action`, the player zero treasury starts at
  46971 in `before-player-0-0.bin` and 46919 in `after-player-0-0.bin`.
  The following 42 improvement hashes match the fixture's rules database.
  Balance goes from 2560 to 6144 over two turns. Both final income fields are
  1792 and the penalty is zero. The test assumes steady yield of 1792 from
  this final observation, so it checks endpoint consistency only.
* In `linux-small-city-purchase/frozen-0042aa54/source/artifacts/native-small-city-purchase-2/action`,
  `city-purchase.jsonl` independently quotes 120 for a Scout. The funded balance
  of 256000 falls to 225280. The player zero treasury starts at byte 46935 in
  `city-purchase-before-player-0-0.bin` and 46991 in
  `city-purchase-completed-player-0-0.bin`. Both income fields stay zero.
  The direct test checks affordability at zero and funded balances and the
  balance change for that quote. The broader command legality check depends on
  additional state.

The [effect checks](../tests/GameEffects/Effects/Treasury.cpp) and the remaining
[treasury checks](../tests/GameCore/Player/Treasury.cpp) use instruction-derived expectations.
