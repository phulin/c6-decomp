# Player espionage saves

The version word at
`0x2f5dfe0` is 17. The writer at `0x2af04c0` and the reader at
`0x2af0580` run between culture and religion in the player stream.

## Record behavior

The component stores capacity, prisoners, off-map spies, source cities,
global offense, global defense, extra boosts, mission history, counterspy
awards and target percentages in that order. Loading leaves the parent,
archive ID and subscriptions intact. Missing bonuses default to zero.
Older versions retain any list absent from the stream. A present list clears
before the count and fills in sequence. Local short-read exceptions can
leave previously applied fields and part of a new element in place.

Each nested record has its own version. Captured spies keep the single
promotion introduced in version 7 independently of the version 8 list.
Off-map spies discard the old single promotion through version 12. They
gain experience at version 12, destination owner at 13 and previous unit
ID at 14. This last field lets returning units inherit existing proposals
before testing their promotion threshold. Mission operations and promotions
use definition hashes. Player IDs, result enums and yield types are signed
ordinals. Unit type, previous ID and controller are unsigned words.

## Evidence

The historical version 15 save provided 31,036 bytes across 43 inferred
components. Writing these as version 17 reproduced the 31,380 current
bytes. The historical cuts use player order, the current capacity and
prisoner count, expected size without the two empty yield lists and the
following Religion version. Only player zero has a separately checked cut
at offsets 4952038 through 4952530 exclusive. This checks migration
against recorded bytes.
