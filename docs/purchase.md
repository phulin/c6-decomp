# City purchases

Bind `CityPurchase` to the existing city queue, player treasury, religion
and faith inputs. Set the city ID and center plot. Use the same owner
and resource accounts as the queue. The [function records](functions/purchase.tsv)
and [production records](functions/cities.tsv) give addresses and direct tests.

`CityCommandManager::MakeUnit` and `MakeBuilding` resolve handler hash
`0x58dbb288` through the [city command registry](city_commands.md), then replace the request parameters.
These are the overloads with explicit plot and currency. District requests
use a decoded district node. Plot indices stand for resolved coordinates.

Call `Execute` to check and start a command. The manager requires an active
owner with strategic commands allowed. A paused human fails. Preview
bypasses all three gates. The separate `Start` entry trusts its caller
and obtains a fresh quote. Its local boolean indicates successful creation.
The native handler has no equivalent success guarantee. A failed creation
can leave stock, population, money and event changes in place.

## Validation and costs

* In XP2 CanStart at `0x2704ff0`, a unit preview returns the shared
  [training preview](production.md#unit-eligibility). Both preview and
  execution call CanTrain with the final flag set.
  This skips the normal stock check at `0x285201e`. After placement, the
  purchase check looks at unreserved owned stock for a major owner with a
  strategic requirement and an XP2 row, unless waived. Saved progress
  gives no exemption here. Formation class 2 bypasses the currency ban.
  Placement and ban failure still allow an affordability query.
* Bind [city unit creation](training.md) to read live residents and formation
  classes, allocate the unit and finish its movement. Without this binding,
  for ordinary nonstackable units supply the ordered residents of the
  placement layer and the pairwise blocking query. Religious units and
  applicable heroes try the last qualifying holy district. Combat units
  try matching military districts in order. Both can fall back to the
  center. Domain zero requires a separate center permission.
* Buildings run CanConstruct then reject pillage, including in preview.
  Gold districts require the city purchase flag and pass CanZone before a
  separate pillage check. Faith districts require a matching established
  governor with a positive grant count. They run CanZone without the
  separate check. Preview bypasses payment checks.
* The stock global parameters set both purchase multipliers to 2 and the
  final divisor to 5. Units use the player cost cache, formation discounts
  and favored production yield. A nonzero combined purchase discount
  applies even if negative. A favored currency applies its own Q8
  discount afterward. Favored production instead divides the quote by
  the remaining Q8 factor. At a production discount of at least one it
  reverts to the converted single-unit player cost. Class 2 skips these
  favored-yield rules.
* Buildings convert the definition cost before adjusting for game speed.
  The founder discount applies to buildings enabled by the city's majority
  religion. Districts convert the cached player cost. Both categories
  apply only positive combined discounts. The minimum discounted value
  of one precedes final rounding, so a quote can reach zero.

## Execution order

XP2 Start at `0x27057e0` debits unit resources and reports climate usage 3
even if admission waived the stock check. It applies the per-unit
population change only when the result is at least two. Buildings pay
each matching speed-adjusted resource cost in definition order, with
climate usage 0. Neither debit releases a queue reservation.

XP1 Start at `0x2820bd0` then charges gold or faith. Units pay their
optional population cost down to a minimum population of one. The city
creation callback receives the requested formation. Success can finish
moves before reporting the unit purchase. Failure still reaches the base
handler. Buildings use their prerequisite district plot. Direct creation
removes matching queued orders without salvage and can invalidate a
different front. The building report follows the creation attempt.

Gold districts use XP1. Faith districts execute directly in XP2. Both
try the saved zoning plot for an absent coordinate. An unresolved plot
or definition exits before payment. Once charged, both call CreateDistrict
at 100 percent and report even on failure. The partial-progress branch
of CreateDistrict at `0x285c971` divides the whole cost times 100 by the
percentage. That branch is tested separately from purchases.

## Buying land

Bind `CityPurchase::territory` to the [founding world](found_city.md), with
the same owner, city ID, queue and treasury. Supply the initialized technology
and civic graphs and their player acquisition flags. Empty definition lists
count as 100 percent completion. Set `plot_purchase_enabled` from capability
`0x44f5fe2a`. The world's `annex_with_gold` set holds civilization levels with
permission. The stock full civilization level is enabled by default.

`MakePlot` constructs kind 4 with the original coordinate. An invalid
coordinate is distinct from a missing command. For both preview and execution,
CanStart checks the capability, level and existence of **any** eligible plot.
Its optional result vector carries the ordered indices for key `0x7341ab55`
and remains unchanged on failure. City indices 1 through 36 cover the three
rings. A candidate must neighbor a tile purchased by this particular city
and have a positive quote. A quote by itself only requires adjacency to the
player, even through a different city.

The stock quote rejects owned and out-of-range tiles with −1. The bypass
argument skips the adjacency requirement alone. Distance times 100 divided
by 2 gives the influence factor. Multiply by the base cost of 50, divide
by 100, then run economic model 1 with parameter 500 and the larger of the
two research completion percentages. Speed scaling precedes rounding down
to a multiple of five. Apply the city and terrain percentages separately,
truncating after each. Neither modifier has a minimum clamp.

XP2 delegates plot execution to XP1. It checks the coordinate and positive
price before `Treasury::CanAffordPlot` looks up the city and quotes it
again. The first quote determines the debit. The treasury report and signal
precede annexation. The city purchase report and game signal follow worker
reallocation. A bad target or insufficient funds still reaches base command
completion. The affordability comparison alone can accept a quote of −1.

## Evidence and limits

The pinned Linux XP2 module matches SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
Sources include the disassembly, inventory edges, stock global parameters,
and the supplied `c6-re/evidence/linux/city-purchase-source` research.
The archived probes use `native/linux/city_purchase_batch.h`.

`CheckRecordedPurchases` compares selected fields against
`city-purchase-native-50818.json` and `building-purchase-native-14259.json`
under `c6-re/evidence/linux`. Both probes explicitly reset an initial 10 gold
to zero, checked legality without executing, funded the city owner's
treasury with 1,000 gold and executed once at (18, 11).

| Item | Quote | Zero / funded / selected / after CanStart | Final balance Q8 |
| --- | ---: | --- | ---: |
| Scout 20, formation 0 | 120 | false / true / true / false | 225280 |
| Monument 0 | 240 | false / true / true / false | 194560 |

The tests supply the initial city, costs, occupancy, Scout creation and
blocking rule. They do not compare complete serialized states. The phase
4 and 5 snapshots under `artifacts/linux-small-city-purchase` show unchanged
fields for the four recorded RNG owners in each case. The command code
draws no RNG directly. Callback draws and complete RNG coverage remain
unverified. No engine process ran for these checks.

The plot test in `tests/found_city.cpp` uses case 63283 under
`c6-re/artifacts/linux-small-city-plot-purchase/native-small-city-plot-purchase-2/action`.
The archived `city-plot-purchase.jsonl` records 12 choices, first index 591
at (19, 13), a quote of 50, and successful admission at zero gold with
failed affordability. That probe never called Start. The funded purchase
changed the owner from −1 to 0 and the balance from 256000 to 243200 Q8.
The next quote was −1 with both admission and affordability true. Phase
4 and 5 snapshots show the gameplay RNG unchanged at seed 3017048674,
601 calls, zero resets and locks, synchronous byte 1. The test checks these
fields with a supplied starting state. The worker yields, terrain, callback
ordering and executed rejection cases are synthetic. See the native probe
`native/linux/city_plot_purchase_batch.h`, the ELF call edges and
`docs/linux-city-plot-purchase.md` in the research workspace.

Faith, districts, failures after payment and modifier variants have
synthetic tests only. Remaining limits include other currencies, wire
decoding, diagnostics beyond the plot list, partial production
eligibility and placement, governor effect application, special unit
initialization, climate and event subscribers. The host supplies those callees
and the local base-handler completion event.
