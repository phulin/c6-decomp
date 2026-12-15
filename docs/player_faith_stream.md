# Player religion and Great Person point saves

The [22 operators](functions/player_faith_stream.tsv) follow the pinned
Linux XP2 streams at `0x2b5d1a0` and `0x2b5d3d0` for Religion and
`0x2b10cb0` and `0x2b10e80` for GreatPeoplePoints. Bind either component
independently in `Simulation::Initialization::PlayerRecords`. Omitted components still
use the player callback.

* `religion_stream` borrows the live player religion, world faith and
  pantheon slot, technology graph and definition catalogs. The player
  religion component owns both same-religion wall attack counters.
  Version 20 saves ally adoption as a signed word. The reader leaves
  existing worship modifiers in place before version 9 and preserves
  strength by religion before version 16. It resizes the promotion class
  array and defaults its entries to zero before version 20.
* `great_people_points_stream` borrows the points component, owner,
  plot definitions and class and yield hashes. The reader resolves the
  saved ID against the supplied owner, calls Initialize and fills the
  arrays directly without gameplay signals. Versions 1 and 2 store
  whole totals. The writer uses version 13 and raw Q8 totals before free
  points. Nonempty resource modifiers require the owner's plot player.

Supply dense definition tables in collection order. Unknown array keys
are consumed and skipped. Unknown scalar references resolve to -1.
The earlier `c6-re/docs/linux-player-great-people-points.md` describes a
yield hash in the resource modifier. The calls at `0x2b10b4c` and
`0x2b10ba7` instead lead to signed yield ordinals at `0x2d4fb70` and
`0x2d4fba0`. The two yield arrays do use hashes.

## Verification

`check_player_faith_stream` tests the version branches, nested entries,
shared state, owner checks, truncations and unchanged gameplay RNG.
Short reads can leave earlier field writes in place. Binding checks and
exceptions for missing storage are local safeguards. Native archive
bookkeeping and complete player loading remain outside this comparison.

Run the offline check with the supplied research workspace.

```sh
python3 tests/player_faith_stream.py /home/phulin/c6-re
```

Both canonical saves matched all 43 pairs of player components, 72,014
bytes total. The driver uses recorded owner boundaries, synthetic indices
for scalar references and table order from the first player. These saves
contain nonempty belief and worship entries. The three trailing points
vectors have synthetic coverage only. The first player's historical
Religion 15 and GreatPeoplePoints 12 records (544 bytes) also produced
the matching 832 current bytes with 25 prior strength entries set to zero.
These offline checks establish saved bytes and selected decoded values.
No native load or RNG comparison ran.
