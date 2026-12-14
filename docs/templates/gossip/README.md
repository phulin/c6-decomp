# Gossip occurrences

[OccurrenceInstance](../../../include/GameCore/Game/Gossip/OccurrenceInstance.hpp)
uses the XP2 DWARF payload type and unsigned GossipTypes argument. Each of the
66 classes has a public Occurrence base at offset zero, data followed by
m_eOtherPlayer, and the same two constructors. The template arguments,
DataType alias, fields and factories appear at lines 174–203. The payload
fields come from Game_Gossip_OccurrenceHandlers.h.

The 661 DWARF methods with RVAs matched the original inline listings and
the pinned symbol and GNU objdump caches. A script checked each owner,
enum value, base and member offset, constructor call, allocation size,
stream payload type and GetOtherPlayer load against DWARF. Grouping by
instruction sequence after replacing the verified type, enum argument,
RIP-relative references and local branch destinations left 26 implemented
[groups](archetypes.tsv) covering [590 addresses](addresses.tsv). The
factory variants differ in object size and exception cleanup. Plot and
rock concert constructors also call the payload constructor. A separate
destructor occurs only for the band name. Factory results use unique_ptr
and a virtual base destructor for ownership. std::string and Simulation::PlotCoord
provide the corresponding member lifetimes. This changes the ABI. As in
the listings, callers must fill primitive payload fields before using them.

The other-player result is taken from the payload for both agenda kinds
and ten OtherPlayerData kinds. Trade renege, attack launched and war
preparation return -1 even with that payload. No getter loads the trailing
member. The 61 trivial AI handlers return immediately. The [pending
groups](pending.tsv) retain all 66 localization bodies in 40 typed overloads
and five AI handlers for diplomacy, espionage and stats. A grouped pending
call reports the first RVA. All listings remain in the source.

[Payload streams](../../../include/GameCore/Game/Gossip/OccurrenceData.hpp)
follow the base type hash, game turn and viewed player. The 60 serialization
operators at 0x29b5d30 through 0x29b6c20 use version 6 from .rodata at
0x2f3f670. Hashes are supplied in definition index order. Only this version
is supported. Read errors preserve completed fields. At 0x29b5e30 XP2 writes
the government at offset 4 before offset 0, while 0x29b5e80 reads into
offset 0 before offset 4. The simulator preserves that asymmetry.

The [focused check](../../../tests/GameCore/Game/Gossip/OccurrenceInstance.cpp)
constructs all 66 pairs, checks visibility, exercises every trivial AI
handler and verifies synthetic binary records including the reversed
government order and short input. It does not establish a native runtime
comparison, startup registration, or manager delivery. Inspect examples with

```sh
python3 tools/xp2.py 0x29c3b00 0x29c8950 0x29cc080 0x29b7030 0x29b5e30 0x29b5e80
```
