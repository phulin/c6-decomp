# City and player tourism

Use `tourism::Player::GetTourism()` for current player output in signed Q8. The
[function records](functions/tourism.tsv) list the Linux XP2 addresses and
direct tests. This statistic is independent of [cumulative tourism against
each major](civics.md) and the stored alliance amount in player culture.

## Player calculation

At `0x2b83350`, each city contributes its whole tourism converted to Q8.
The player skips cities pending deletion. A zero sum bypasses diplomacy.
Otherwise `0x2aab450` resolves the cultural alliance, converts the percentage
to a Q8 factor, then multiplies each **allied city** by that factor, including
cities pending deletion. This avoids a recursive player calculation. The
player converts the resulting Q8 sum to a Q8 percentage of its own base and
applies it through `GameAttribute::Value`.

For a base of 7 and allied cities producing 2 and 3, a multiplier of 10
gives 25 ticks per allied unit and 125 ticks in total. The percentage becomes
1,785 ticks. Applying it to the base yields 124 extra ticks for a final 1,916.

## City calculation

`0x28809c0` adds two whole amounts. Each receives the owner's tourism
modifier and truncates separately. Percentage products in the city path
wrap to signed 32 bits before division toward zero.

* `0x28809e0` compares the holy city's recycled ID with the current city's
  ID. It applies the religious modifier to the holy-city parameter and adds
  religious Great Works.
* `0x2880ac0` adds other Great Works, wonders, improvements, features,
  districts, free power and parks. Positive park and improvement percentages
  apply at their own stages. Plot queries visit the radius-three hexspace
  and require the same owner and city ID. Improvement sources use appeal
  or the difference between full and natural plot yield.
* `0x2867710` uses the owner's era chronology. A civic takes precedence over
  a technology. With neither prerequisite the starting chronology is one.
  Disabling the advanced-era rule also bypasses the wonder modifier.
* `0x2867210` tracks creator hashes within each building row before the
  religious filter. Unthemed art by a repeated creator uses the first slot
  rule's non-unique amount. Relics, artifacts, writing, music, hero works
  and products bypass this test. The larger of the sum of theming multipliers
  and the player's replacement enters the modifier for themed works.

## Live culture and plot recording

The city constructor calls `CityCulture::Initialize` at `0x2892ed9`. The
component borrows the city and resolves the current owner at each player
lookup. Border expansion calls `GetCultureYield` when no explicit callback
is bound. Supply the city's yield view for this path. The result retains
the full signed Q8 value.

Bind `civics::TourismCity::live` to the same tourism view for recording and
for tourism against other majors. It takes precedence over the supplied
amounts, era, rate and recording callback. The owner must be the active
major. The enhanced rate applies to a positive whole amount if the target
reaches the minimum era's chronology. The city stores the two settings
together. Removing the effect resets them to −1 and zero.

`City::RecordTourism` at `0x28810d0` writes the owner's plot history in
the following order. Each addition applies the player's percentage and
truncates separately, including consecutive additions at one plot.

1. Districts contribute positive flat changes. A district with
   `allows_holy_city` in the owner's holy city adds the religiously
   modified holy-city amount in a second call.
2. Eligible improvements record the same amount as the improvement
   calculation. Even a zero result can create a plot record.
3. A positive per-feature rate applies on each owned feature.
4. Great Works combine both religious groups within each building and
   record a positive sum at its location.
5. Each owned, unpillaged wonder records its output at its location.

The player records national parks after all cities. District adjacency
and green power contribute to city output only. For a synthetic building,
the [turn test](../tests/tourism.cpp) banks 39 culture, records 5 tourism
and applies 7 tourism to a major that meets the era threshold.

## Great Work queries and player modifiers

`Player::HasSlotForGreatWork` checks cities in order with
`Buildings::CanAddGreatWork`. Failed searches preserve the caller's city
and building outputs. `GetGreatWorksInCity` appends valid work indices
in slot order without clearing the output. The [slot query](functions/relics.tsv)
skips missing object names. A present name resolving to object −1 still
passes the unfiltered query. Supply both values for incomplete rules.

The player object setters change the first matching row, ignore type −1
and never create new rows. The player-wide tourism and yield replacements,
selected building and automatic theming thresholds overwrite previous
values. City tourism supplies the owner's live settings for theme checks
unless the caller supplies an explicit `relics::AutoTheme` override.

Bind `CityYields::great_work_source` to a stable tourism view with live
slots and shared definitions. Populate `Work::yields` with resolved
yield rows. A yield of −1 represents a missing reference. The duplicate
creator penalty for yields uses `Building::non_unique_person_yield`.
At `0x2866cd0` only matching yield rows participate in creator tracking.
After adding the rows, each work receives the first positive flat change
for its object and yield even if the base was zero. Positive scaling
factors compound in order, starting at 100 and truncating each signed
32-bit product divided by 100. The per-work result truncates again before
addition. A themed building applies the larger of its summed yield
multipliers and the player's replacement to the running building total.
Unbound yield views retain their supplied whole amounts.

The [effects](functions/tourism_effects.tsv) take resolved collection
indices, booleans and signed Q8 arguments. `AsInt` at `0x1fccdb0` uses an
arithmetic right shift. Any nonzero whole yield change clears its scaling
factor. A positive field appends a row. Otherwise negative inputs erase
every exact inverse pair with the same object and yield. Zeroes do nothing.
Removing player-wide replacements and automatic theming thresholds writes
the negated amount. Extra slots are permanent. The per-work grant calls
the player's yield handler once and returns false after the grant.

`AdjustCityTourism::Bind` dispatches through `modifiers::Effect` with a
borrowed city on a `CityObject`. The host provides effect registration,
resolved arguments, live subject views and the player building replacement
table. Park adjustments use the existing national park manager.

## Diplomatic favor

`PlayerCulture::GetTourismIntoFavorCalculated` at `0x2a7c7b0` returns
zero without querying player statistics when no ratios exist. Otherwise
it takes `Player::GetTourism()` once. Each ordered pair multiplies the
running Q8 amount by favor and divides by tourism. Narrow the product and
quotient separately and floor only the final result. For seven tourism,
dividing by three and then multiplying by three gives 1,791 ticks, or six
favor. Equal pairs stack. Removal discards all exact matches. The simulator
rejects a divisor that converts to zero Q8 before the native integer divide.

At `0x2a7cb20`, each positive building rate contributes once per unpillaged
copy, including in cities pending deletion. Supply a dense definition count
and city views for the same player. The [test](../tests/tourism.cpp)
binds both components to the [Congress](congress.md) player. A second query
checks that changed tourism and pillage state immediately affect the total.

## Bindings and evidence

Supply city views in player-manager order and refresh them after roster
changes. Each view borrows a `found_city::Record` and shared tourism rules.
The queue's delayed death flag represents the city's flag. Bind the world's
plot yields, religion roster, grants and era definitions. Bind district yield
views in city order, national parks, Great Work collections and tourism
columns as needed. Missing optional sources contribute zero. The cultural
alliance uses `deals::Treaties` and a valid-player lookup. The calculation
omits localized tracking labels and consumes no gameplay RNG.

The tests use synthetic state and instruction-derived expectations from the
pinned Linux XP2 library. A read-only query of the local
`c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite`
catalog verified the holy-city default of 8, wonder base of 2, enabled
advanced-era rule and cultural alliance hash `0x40c39831`. No engine replay
or live tourism comparison was performed.
