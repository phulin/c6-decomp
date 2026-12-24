# Player religion and Great Person point saves

The [22 operators](functions/player_faith_stream.tsv) follow the pinned
Linux XP2 streams at `0x2b5d1a0` and `0x2b5d3d0` for Religion and
`0x2b10cb0` and `0x2b10e80` for GreatPeoplePoints.

* The player
  religion component owns both same-religion wall attack counters.
  Version 20 saves ally adoption as a signed word. The reader leaves
  existing worship modifiers in place before version 9 and preserves
  strength by religion before version 16. It resizes the promotion class
  array and defaults its entries to zero before version 20.
* Versions 1 and 2 store
  whole totals. The writer uses version 13 and raw Q8 totals before free
  points. Nonempty resource modifiers require the owner's plot player.

The earlier `c6-re/docs/linux-player-great-people-points.md` describes a
yield hash in the resource modifier. The calls at `0x2b10b4c` and
`0x2b10ba7` instead lead to signed yield ordinals at `0x2d4fb70` and
`0x2d4fba0`. The two yield arrays do use hashes.

## Evidence

Short reads can leave earlier field writes in place.

Both canonical saves matched all 43 pairs of player components, 72,014
bytes total.
No native load or RNG comparison ran.
