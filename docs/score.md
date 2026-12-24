# Player scores

The Linux XP2 turn manager dispatches its opening signal and
then calls `CalculateScore(false)` at `0x2ba0ba2` before the barbarian check.

## Supplying player state

A normal call in the cached turn returns immediately. Recalculation zeros
the total, stamps the turn and accumulates each category into the cache.
`GetScore` uses that cache only in the matching turn. On other turns it
sums independently without changing either field.

The stock definitions require both culture pointers and the technology
manager. Missing required managers throw when queried. Empty views represent
empty collections. Scoring reads beliefs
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
* The [religion](religion.md) conversion count uses foreign cities
  following the player's founded religion. No majority fallback applies.
* The era manager keeps current and previous point vectors separate.
  `ChangeEraScore` writes the selected current bucket, then reports the
  delta, including zero. A positive award to a human can request a quest
  notification. The jump table at `0x2f38e80` selects types 1–6, 8–17
  and 20. Score queries
  and mutations make no direct random draws.

## Evidence

The research archive also contains
`evidence/linux/major-wonder-source/change-era-score.asm`.

An offline check of the archived Linux logs under
`artifacts/stock-city-state-opening-scores.T5NPdR/userdata` matched all
13 categories and totals for the 43 rows shared by `Player_Stats.csv` and
`Game_PlayerScores.csv`. Player order gives IDs 0–19, with Free Cities at
62. The archive has no corresponding statistics row for player 63.
`TestOpening` retains the turn 1 and 2 player 2 example.
