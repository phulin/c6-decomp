# Player espionage saves

The [24 native addresses](functions/player_spy_stream.tsv) cover the Linux XP2
[component and record streams](../src/c6/initialization/player_spy_stream.cpp), promotion
vectors, mission results and operation references. The version word at
`0x2f5dfe0` is 17. The writer at `0x2af04c0` and the reader at
`0x2af0580` run between culture and religion in the player stream.

Bind [PlayerRecords](../include/c6/initialization/player_stream.hpp) through `spy_stream`.
[PlayerSpyStream](../include/c6/initialization/player_spy_stream.hpp) borrows the player's
[espionage state](espionage.md), the corresponding captivity list, the
unit command codec for promotions and the operation definitions used for
missions. The caller supplies the same objects used at activation and in
spy operations. The player stream checks the owner and any attached parent
and upkeep pointers before the prefix. Captivity has no separate owner ID
to validate. Leaving the binding empty delegates to the component callback.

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

## Verification

[Direct checks](../tests/c6/initialization/player_spy_stream.cpp) cover versions 1 through 17,
independent child versions, byte order, invalid references, short streams,
failed writes, binding mismatches and unchanged gameplay RNG. A synthetic
activation expires a source and returns a spy with a pending choice. The
version 13 case has no saved unit ID and draws twice from a two-entry
promotion pool on return. No draws occur during serialization.

Run the archive comparison after building `check_player_spy_stream`.

```sh
python3 tests/player_spy_stream.py /home/phulin/c6-re
```

The [offline check](../tests/player_spy_stream.py) reads stream and owner
trace digests from `c6-re/evidence/linux/player-espionage.json`. Each of the
two canonical archives matched 43 components and 31,380 bytes. Their
espionage records are identical. Each has 18 prisoners, 47 off-map spies,
six source cities and 595 mission records. Nonempty yield lists have
synthetic coverage only. Hashes gathered from the records receive synthetic
collection indices for this comparison.

The historical version 15 save provided 31,036 bytes across 43 inferred
components. Writing these as version 17 reproduced the 31,380 current
bytes. The historical cuts use player order, the current capacity and
prisoner count, expected size without the two empty yield lists and the
following Religion version. Only player zero has a separately checked cut
at offsets 4952038 through 4952530 exclusive. This checks migration
against recorded bytes. Native load behavior, RNG and archive bookkeeping
were not measured.
