# GameEffects factory registration

[Registry](../../../include/GameEffects/Registry.hpp) and
[AutoRegister](../../../include/GameEffects/AutoRegister.hpp) come from
`GameEffects_Registry.h` lines 16–39 in the pinned XP2 DWARF. The private
aliases name a unique owner and a vector of these owners. Each base interface
gets a single mutable vector, initialized on first access and destroyed at exit.

All 2,316 entries in [addresses.tsv](addresses.tsv) matched the cached GNU
objdump listings in the original scaffolds. Each symbol was checked against its
DWARF method. Each of the 1,156 constructor tail jumps names the matching
`Registry<BaseTypeT>::Register<T>()`. The factory's public base at offset zero
and allocation size agree with DWARF for every pair. Normalizing relocations,
concrete names and local branch targets by instruction index left the five
groups in [archetypes.tsv](archetypes.tsv). To inspect examples, run

```sh
python3 tools/xp2.py 0x241b1d0 0x241b4f0 0x243f760 0x243de00 0x244cd30
```

The 59 collection and 771 effect registrations allocate 40 and 16 bytes
respectively. Both have constructor exception cleanup. The 324 requirements
and two requirement sets zero eight bytes before construction and have no
constructor cleanup path. Value-initialization expresses this distinction
through the factory constructor. All paths get the vector before construction
and append a fresh object. The slow path takes a concrete factory pointer,
so registration passes the pointer directly to `emplace_back`. As in the
listing, a failure to grow the vector can leave the new object unowned.

[Tests](../../../tests/GameEffects/Registry.cpp) exercise the four interface
accessors and use instrumented factories to check order, duplicate instances,
constructor failure and destruction. Instantiation of every product and the
order of startup calls from other translation units remain separate work.
