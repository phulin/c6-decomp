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
