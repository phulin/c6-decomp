# XP2 eastl::VectorBase

Original specialization sites, retained for comparison with the shared template.

## Linux x86-64 layout

XP2 stores `mpBegin`, `mpEnd`, `mpCapacity` and `mAllocator` at offsets
0, 8, 16 and 24 in `VectorBase<int, eastl::allocator>` (DWARF DIE
`0x00231a1f`). The empty allocator occupies one byte before tail padding.
The [standalone EASTL 3.27.01 import](../../../cmake/EASTL.cmake) uses
`compressed_pair` for capacity and allocator, eliminating the final eight
bytes. The first fields after the vector, `m_uiCount` and
`iEraScorePerTechBoost` respectively, move from offset 32 to 24 in the
two enclosing types below. Matching sizes alone do not establish ABI parity.

| Type | XP2 bytes | Standalone bytes | XP2 DWARF DIE |
| --- | ---: | ---: | --- |
| `eastl::allocator` | 1 | 1 | `0x0022cb0b` |
| `eastl::vector<int>` | 32 | 24 | `0x002313ea` |
| `eastl::vector<int>::size_type` | 4 | 8 | `0x00231b46` → `0x0022837e` (`uint32_t`) |
| `RecycledIDContainer<GameCore::Unit::Instance, 8, 16>` | 72 | 64 | `0x000b1aca` |
| `GameCore::GameEras::Reflection::PlayerScores1` | 120 | 112 | `0x04a77b7e` |
| `eastl::string` | 32 | 24 | `0x000734cf` |
| `eastl::list<GameCore::Cache::Game::Gossip::OccurenceString>` | 24 | 24 | `0x04b427ed` |
| `eastl::fixed_vector<int, 64>` | 296 | 296 | `0x0bfaacc4` |

Use `llvm-dwarfdump-18 --debug-info=0x00231a1f --show-children --recurse-depth=1`
on the [pinned XP2 library](../../../HANDOFF.md), substituting each DIE above.
For standalone `sizeof` probes after CMake configuration, compile with
`g++ -std=c++20 -DNDEBUG -Iinclude @target/cpp/eastl-probe-flags.txt`.
Include the EASTL container headers, `RecycledIDContainer.hpp` and
`GameCore/GameEras/Reflection/PlayerScores1.hpp`. A forward declaration
of `GameCore::Cache::Game::Gossip::OccurenceString` suffices for the list.

## `eastl::VectorBase<GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const::PotentialPark, eastl::allocator>::GetNewCapacity(unsigned int)`

`src/GameCore/Unit/RockBand.cpp`

~~~cpp
// Linux XP2 RVA 0x2a075e0
Hash ParkCandidates::GetNewCapacity(Hash previous) {
    return previous ? previous * 2 : 1;
}
~~~

## `eastl::VectorBase<GameCore::Player::Culture::CanFillAllPolicySlots() const::PolicySlotFillInfo, eastl::fixed_vector_allocator<16ul, 6ul, 4ul, 0ul, true, eastl::allocator> >::GetNewCapacity(unsigned int)`

`src/GameCore/Player/Culture/Policies.cpp`

~~~cpp
// Linux XP2 RVA 0x2a7d300
std::uint32_t SlotFillBuffer::GetNewCapacity(std::uint32_t current) {
    return current ? 2u * current : 1u;
}
~~~
