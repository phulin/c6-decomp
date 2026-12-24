# ArgumentProcessor definition lookups

The [48 specializations](addresses.tsv) resolve to three methods in
`GameEffects_ArgumentProcessing.h` at DWARF lines 84, 124 and 142.
Each imported listing matched the pinned GNU objdump cache. Substituting
the concrete row type, dropping call addresses while retaining symbols
and replacing local jump destinations with instruction positions gave
one instruction sequence per method. Inspect a representative of each with

```sh
python3 tools/xp2.py 0x2425220 0x20dd760 0x241fb30
```

XP2
iterates the pointer vector through const begin and end. The separate
hash index plays no role. The stored collection index may differ from
the position. A successful hash lookup zero-extends a 32-bit field and
a miss returns the entire 64-bit default.

XP2 assumes at most 32 total matches.

The WMD (0x20df410) and HeroClass (0x20df860) index lookups each match
all 74 instructions of District (0x20dd760) after normalizing the row type,
call addresses and local jumps.

The Resource index lookup (0x20dfe20) also matches all 74 normalized
District instructions. DWARF places it on ArgumentProcessor at line 124.
CityGrantRandomResourceProduct calls it at 0x235ee2d, as do the strategic
resource modifiers through the same PLT entry at 0x1f6def0.

The Governor, GreatPersonIndividual and RealismSetting name getters take
the string at offsets 0x28, 0x88 and 0x30 respectively. These offsets match
the corresponding type fields in DWARF.
