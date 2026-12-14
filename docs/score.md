# Player scores

The [function records](functions/score.tsv) cover the activation cache, category
and line calculations, statistics, scenario values, trade capacity and era
score changes. The Linux XP2 turn manager dispatches its opening signal and
then calls `CalculateScore(false)` at `0x2ba0ba2` before the barbarian check.

## Supplying player state

Keep one `GameCore::Player::Scoring` per player. The referenced `Simulation::Score::Player` must stay
at a stable address. Refresh its borrowed spans when the backing collections
change. Pass the game turn and the native force flag to `CalculateScore`.
A normal call in the cached turn returns immediately. Recalculation zeros
the total, stamps the turn and accumulates each category into the cache.
`GetScore` uses that cache only in the matching turn. On other turns it
sums independently without changing either field. Individual line and
category queries always read the live inputs.

`StandardCategories` supplies the base game weights with the XP2 changes
from `Base/assets/gameplay/data/scoring.xml` and
`DLC/expansion2/data/expansion1_scoring.xml`. The caller can supply different
categories in collection order, with each category's lines in reference
order. The stock definitions require both culture pointers and the technology
manager. The income line additionally requires the treasury and its live
inputs. Missing required managers throw when queried. Empty views represent
empty collections. Absent Great People, religion or era bindings represent
no entries. Bind the same player to religion statistics. Scoring reads beliefs
directly from the player’s founded religion.

* Only strictly positive category and line weights cause a raw score query.
  Each line product is computed in single precision and truncated toward
  zero before adding. The category product uses a second such conversion.
  Integer sums wrap to 32 bits.
* The first matching flag in `GetRawScore` determines the value. A non-major
  skips the era flag and continues testing the remaining flags. The XP2
  routine never consults the line's cost-scaling flag. Civic and technology
  counts include repeats. The income line floors each signed Q8 amount
  separately before subtracting maintenance.
* The owned city views use [population](growth.md) and
  [building presence](production.md) directly. A pillaged wonder contributes
  to both building and wonder counts. District scoring visits each definition
  requiring population and counts completed districts, including pillaged
  ones and the player's replacement type. A matching replacement can count
  again under its own definition.
* The [Great People timeline](plot_yield.md) supplies all classes for the
  player. The [religion](religion.md) conversion count uses foreign cities
  following the player's founded religion. No majority fallback applies.
* The era manager keeps current and previous point vectors separate.
  `ChangeEraScore` writes the selected current bucket, then reports the
  delta, including zero. A positive award to a human can request a quest
  notification. The jump table at `0x2f38e80` selects types 1–6, 8–17
  and 20. The caller handles reporting, player lookup and notification
  delivery. Triggering awards and advancing eras are external. Score queries
  and mutations make no direct random draws.

## Evidence

The implementation follows the pinned Linux XP2 disassembly and the
activation edge in the local inventory. The research archive also contains
`evidence/linux/major-wonder-source/change-era-score.asm`. Logging,
localization and serialization are outside this component.

An offline check of the archived Linux logs under
`artifacts/stock-city-state-opening-scores.T5NPdR/userdata` matched all
13 categories and totals for the 43 rows shared by `Player_Stats.csv` and
`Game_PlayerScores.csv`. Player order gives IDs 0–19, with Free Cities at
62. The archive has no corresponding statistics row for player 63.
The check supplied the logged era points, city counts, population, technology
and civic counts. It assumed one ordinary building per new city, no specialty
districts and no other bonuses. This checks opening totals under those
assumptions. It cannot verify how era points or buildings were earned.
`TestOpening` retains the turn 1 and 2 player 2 example. The other tests
use synthetic state, including the notification switch, cache order, time
of rounding and rejected era updates. No live engine comparison was run.
