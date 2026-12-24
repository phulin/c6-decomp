# Resource placement and discovery

The [function records](functions/resource_reveal.tsv) cover Linux XP2 placement,
per-player visibility and the technology and civic listeners. The control flow
comes from the pinned Linux library in HANDOFF.md. Related native evidence is
in `c6-re/artifacts/linux-source/technology-resource-*.json` and
`c6-re/native/linux/small_fixture_technology_setup.h`.

## Event order

Plot adjacency,
builder adjacency and improvement boosts then read the same signed 16-bit
resource layer.

* A player must be valid, alive and have discovered the plot. Observer 1000
  bypasses the roster and research checks. A normal player's layer receives
  the filtered resource. Signal +0x12c0 receives the raw type after the write,
  even on an unchanged or still-hidden resource. The return value tests whether
  a local update report is due. The initial sight state and the resource read
  after synchronous listeners determine the report arguments.
* The mutable viewer must be the player in the matching yield slot. Normal completion and previous-era grants dispatch both
  acquisition handlers at their respective global signal sites. These follow
  the existing boost listener.
  Missing prerequisites are represented by -1. A free grant updates the
  viewer's unlock vector once.
* Each eligible definition emits ResourceUnlocked (+0x1290) before scanning
  the map in index order. For matching deposits the scan calls UpdateRevealedAt
  and reads the sight state again. A discovered plot gets refresh mask 4.
  An extractable plot credits the full deposit quantity to the builder
  player's stock, including for accumulating types. ResourceDiscovered
  (+0x12a8) follows, then a notification request for an owned plot.
  Calling the scan again can credit a deposit again.
* Placement accepts removal immediately. Replacement only relaxes occupancy. Any neighboring NoResource feature vetoes
  placement. A feature on the target selects the string and hash lookup.
  Only bare tiles use the valid terrain collection.

## Archived observations

| Native action directory | Setup | New player 0 layer entries | Owned after activation | Rate Q8 |
|---|---|---|---:|---:|
| linux-technology-resource/native-2/action | Animal Husbandry, fogged unowned Plains | Horses 42 at 369 and 456 | 0 | 0 |
| linux-owned-resource/native-4/action | Bronze Working, owned Grass Hills Mine | Iron 43 at 412 and 500 | 3 | 512 |

The setup records in `setup-turn0/technology-resource-setup.json` identify the
primary plot, placement result, technology, cost and visibility. The map
inputs use the 44×26 archived plot order. Terrain hashes locate the 1,144
records beginning at byte 125712 of each `before-map--1-0.bin`. Resource
hash and count follow at offsets 15 and 19. The discovery bytes at 907
and sight counts at 2075 distinguish the two discovered deposits from the
unexplored ones. The resource layer header at 6671 has hash 0xd180288f,
slot 2, size 1144 and width 44. The player
resource ownership and rate arrays begin at 36542 and 37586 in each
`after-player-0-0.bin`, using the hash and vector format in
`c6-re/docs/linux-player-resources.md`. The one Iron credited during
revelation is an intermediate result inferred from the call sequence.
The later Mine activation adds two.

The offsets are specific to these captures. The roster omits
scratch player 64.
