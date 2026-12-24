# City purchases

`CityCommandManager::MakeUnit` and `MakeBuilding` resolve handler hash
`0x58dbb288` through the [city command registry](city_commands.md), then replace the request parameters.
These are the overloads with explicit plot and currency. District requests
use a decoded district node. Plot indices stand for resolved coordinates.
The [city command request layer](city_command_requests.md) handles the
XP1 parameter block used by XP2, including messages with omitted fields.

The manager requires an active
owner with strategic commands allowed. A paused human fails. Preview
bypasses all three gates. The separate `Start` entry trusts its caller
and obtains a fresh quote. Its local boolean indicates successful creation.
The native handler has no equivalent success guarantee. A failed creation
can leave stock, population, money and event changes in place.

## Base and XP1 handlers

The XP2 module also contains the earlier purchase implementations. The
registered command runs XP2.

| Entry | Behavior |
|---|---|
| `CanStartBase` at `0x281cd00` | Accepts units, buildings and plots. Checks strategic access for units after placement. |
| `StartBase` at `0x281d010` | Pays the population cost down to one regardless of the settler waiver. After attempting building creation, rechecks the current building front even on failure. An illegal front is popped before CheckProduction and the purchase report. |
| `CanStartXP1` at `0x2820a60` | Checks districts against gold permission, zoning, pillage and treasury. For other kinds it delegates to CanStartBase. |
| `StartXP1` at `0x2820bd0` | Adds gold districts and honors the settler waiver. Building creation performs its own queue checks. |

Base and XP1 unit admission use the resource access check at
`0x2bcc450`. Otherwise
add unreserved owned and imported amounts. The stock minima in
`Base/assets/gameplay/data/globalparameters.xml` are two anywhere and
one with a completed district of the unit's military domain. A pillaged
district still counts. Full access with one strategic resource requires a
positive amount. A failure can name the first district in the owner's
definition order that passes CanEverZone and has the right military domain.
Direct Start calls to these handlers skip XP2's resource debits.

## Validation and costs

* In XP2 CanStart at `0x2704ff0`, a unit preview returns the shared
  [training preview](production.md#unit-eligibility). Both preview and
  execution call CanTrain with the final flag set.
  This skips the normal stock check at `0x285201e`. After placement, the
  purchase check looks at unreserved owned stock for a major owner with a
  strategic requirement and an XP2 row, unless waived. Saved progress
  gives no exemption here. Formation class 2 bypasses the currency ban.
  Placement and ban failure still allow an affordability query.
* For other
  units the XP2 hero placement predicate always returns false. Combat units
  try matching military districts in order. Both can fall back to the
  center. Domain zero requires a separate center permission.
* Buildings run CanConstruct then reject pillage, including in preview.
  Gold districts require the city purchase flag and pass CanZone before a
  separate pillage check. Faith districts require a matching established
  governor with a positive grant count. Preview bypasses payment checks.
* Supply `CityCommandResults` to receive the production diagnostic map
  and any purchase messages under `0x87150719`. Placement failure can
  precede a resource shortage or a currency ban. A shortage returns before
  the ban. Positive stock reports the shortfall, zero or negative stock
  reports the full cost. Arguments use definition indices for resource
  and district names. Training, construction and zoning pass their own
  diagnostics through the same map.
* Compare whole gold to the new quote, including the unit's formation.
* For decoded values other than gold and faith, units skip the affordability
  and ban checks and buildings check faith. Both charge faith on Start
  using the requested yield for pricing. XP2 rejects an unrecognized
  district currency on admission. Calling Start directly still takes
  the XP1 gold path for any non-faith district.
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

## City modifiers and faith permissions

The city's yield view reads the same
per-citizen gold amount. Only positive amounts add income.

### City lifetime

The pinned XP2 city constructor at `0x2892010` constructs the Gold archive
field, then initializes it between districts and growth. The Gold constructor
sets a null parent and creates six empty vectors. Destruction releases the vectors in reverse order. The separate
`Gold::DoFoundCity` returns immediately. The placement sequence at
`0x28bd1c0` skips this hook.

Assignment copies the parent, unit and building discounts, unit and building
faith counts, district discounts, terrain modifiers and the four scalar
fields. Local treasury and yield inputs stay with the receiver. Archive
reset at `0x28acce0` assigns a temporary and destroys it. This clears the
parent and all vectors. XP2 leaves the temporary's scalar bytes unwritten,
and assignment copies that tail from offset `0x98`.

Transfer at `0x28ba390` destroys the source and creates the recipient.
Purchased plots are restored separately. The recipient keeps its freshly
initialized Gold and any effects applied there. Reusing a freed slot also
constructs fresh state.

These observations come from the pinned ELF and local purchase research.

### Applying modifiers

A specific unit or building uses the owner's
replacement. Unit lists keep up to 32 entries in each argument array and
reuse the first amount for missing positions. A missing amount list fails.
Global unit discounts require a non-null domain even when the effect uses
an empty domain or `DOMAIN_ALL`. Class 2 requires `IncludeCivilian`.

Tag and building grants use signed reference counts. A positive count
enables the corresponding query. With Heroes mode active, unit tag grants
skip heroes on both application and removal. District grants require a
resolved prerequisite. XP2's
command admission does not insert an additional general faith-grant check.

Evidence for these additions comes from the pinned Linux
XP2 instructions and their resolved calls.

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
The shared prerequisite search at `0x28853c0` scans the live districts
in city order for the first completed match or replacement. With a live
command context, completion reaches the local owner's base report.

Gold districts use XP1. Faith districts execute directly in XP2. Both
try the saved zoning plot for an absent coordinate. An unresolved plot
or definition exits before payment. Once charged, both call CreateDistrict
at 100 percent and report even on failure. The partial-progress branch
of CreateDistrict at `0x285c971` divides the whole cost times 100 by the
percentage. That branch is tested separately from purchases.

## Buying land

Set `plot_purchase_enabled` from capability
`0x44f5fe2a`. The world's `annex_with_gold` set holds civilization levels with
permission. The stock full civilization level is enabled by default.

An invalid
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
to a multiple of five.

XP2 delegates plot execution to XP1. It checks the coordinate and positive
price before `Treasury::CanAffordPlot` looks up the city and quotes it
again. The first quote determines the debit. The treasury report and signal
precede annexation. The city purchase report and game signal follow worker
reallocation. A bad target or insufficient funds still reaches base command
completion. The affordability comparison alone can accept a quote of −1.

## Evidence

The pinned Linux XP2 module matches SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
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

The archived `city-plot-purchase.jsonl` records 12 choices, first index 591
at (19, 13), a quote of 50, and successful admission at zero gold with
failed affordability. That probe never called Start. The funded purchase
changed the owner from −1 to 0 and the balance from 256000 to 243200 Q8.
The next quote was −1 with both admission and affordability true. Phase
4 and 5 snapshots show the gameplay RNG unchanged at seed 3017048674,
601 calls, zero resets and locks, synchronous byte 1.

Localization uses diagnostic keys and arguments.
