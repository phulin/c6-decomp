# City and player tourism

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
  rule's non-unique amount. The larger of the sum of theming multipliers
  and the player's replacement enters the modifier for themed works.

## Culture lifetime

The pinned XP2 constructor at `0x287fd90`
starts unbound with next plot and minimum era set to −1. The other counters, percentages
and expansion flag start at zero. The city constructs this component at
`0x28929e8` and binds its parent at `0x2892ed9`. Annexation edits that
parent for citizen reassignment and the annexation signal. A missing
parent causes a local exception.

The component owns the ordered tourism modifiers and Great Work yields,
including duplicates. Tourism views share the city's rates and rows.
The Great Person activation bonus and loyalty bonus per Great Work
also live in culture.
The version 17 [city stream](city_stream.md) at `0x287f9e0` establishes
the field mapping, including both plot counters. It omits the parent.

Assignment at `0x28b0c50` copies the parent even when the destination
already has one. The parent assignment at `0x285f0f0` copies a borrowed
pointer. The two vector assignments at `0x28833c0` and `0x2883ba0`
copy elements in order and skip self-assignment. Destruction releases Great Work rows
first, then tourism rows. The native parent destructor has no effects.

The direct assignment call at `0x28b09f2` belongs to archive reset.
It assigns a new temporary.

## Green energy

`GameCore::City::Culture` holds one green tourism percentage. The constructor comparison
in `c6-re/tools/linux/city_constructor_compare.rs` lists this field alongside
the other tourism rates. The pinned XP2 instructions at `0x242b350` and
`0x28830b0` add to and read the same signed 32-bit field. At `0x2881060`
a nonpositive rate skips the city lookup. Otherwise culture asks its
current parent for [free power](power.md), including the free power
percentage.
Only positive whole power contributes. The product with the green rate
wraps to 32 bits before division by 100 toward zero. Neither temporary
power nor unmet demand enters this calculation.

The [effect](functions/tourism_effects.tsv)
reads `Amount` as signed Q8 with a zero fallback and shifts right by eight.
Apply adds the resulting percentage. Remove subtracts it once. The
[city effect](functions/attachment_effects.tsv) looks up the subject's city
on each call. City and district objects expose the interface here. Missing
interfaces and stale records reject both calls.

## Live culture and plot recording

The component resolves the current owner at each player lookup.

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
and green power contribute to city output only.

## Great Work queries and player modifiers

`Player::HasSlotForGreatWork` checks cities in order with
`Buildings::CanAddGreatWork`. `GetGreatWorksInCity` appends valid work indices
in slot order without clearing the output. The [slot query](functions/relics.tsv)
skips missing object names.

The player object setters change the first matching row, ignore type −1
and never create new rows. The player-wide tourism and yield replacements,
selected building and automatic theming thresholds overwrite previous
values.

At `0x2866cd0` only matching yield rows participate in creator tracking.
After adding the rows, each work receives the first positive flat change
for its object and yield even if the base was zero. Positive scaling
factors compound in order, starting at 100 and truncating each signed
32-bit product divided by 100. The per-work result truncates again before
addition. A themed building applies the larger of its summed yield
multipliers and the player's replacement to the running building total.

The [Great Work effects](functions/tourism_effects.tsv) read arguments through
`ArgumentProcessor`. City effects resolve Great Work objects, slots and
the city yield change type through XP2 hash switches. The player effects
resolve Great Work object names directly against the definition collection. `AsInt` at `0x1fccdb0` uses an
arithmetic right shift. Any nonzero whole yield change clears its scaling
factor. A positive field appends a row. Otherwise negative inputs erase
every exact inverse pair with the same object and yield. Zeroes do nothing.
Removing player-wide replacements and automatic theming thresholds writes
the negated amount. Extra slots are permanent. The per-work grant calls
the player's yield handler once and returns false after the grant.

`AdjustCityTourism` queries `ICityInterface` on every Apply and Remove,
then passes the modifier ID to the city's culture component. A negative
rate removes every row matching that ID, improvement, Great Work object
and both flags. The [registered effects](effect_interface.md#tourism-and-rock-band-dispatch)
use the current owner's building replacements and the slots shared with
production and city transfer. Park adjustments use the existing national
park manager.

## Diplomatic favor

`GameCore::Player::Culture::GetTourismIntoFavorCalculated` at `0x2a7c7b0` returns
zero without querying player statistics when no ratios exist. Otherwise
it takes `Player::GetTourism()` once. Each ordered pair multiplies the
running Q8 amount by favor and divides by tourism. Narrow the product and
quotient separately and floor only the final result. For seven tourism,
dividing by three and then multiplying by three gives 1,791 ticks, or six
favor. Equal pairs stack. Removal discards all exact matches.

At `0x2a7cb20`, each positive building rate contributes once per unpillaged
copy, including in cities pending deletion.

## Evidence

A read-only query of the local
`c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite`
catalog verified the holy-city default of 8, wonder base of 2, enabled
advanced-era rule and cultural alliance hash `0x40c39831`.
