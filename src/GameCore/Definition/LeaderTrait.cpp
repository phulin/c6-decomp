#include "GameCore/Definition/LeaderTrait.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22016b0
void LeaderTrait::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x22016b0: add    rdi,0x18
    0x22016b4: test   rsi,rsi
    0x22016b7: je     22016be
    0x22016b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22016be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22016b0);
}

// XP2 pending 0x22016d0
void LeaderTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x22016d0: add    rdi,0x20
    0x22016d4: test   rsi,rsi
    0x22016d7: je     22016de
    0x22016d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22016de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22016d0);
}

// Linux XP2 RVA 0x223e040
LeaderTrait::LeaderTrait() = default;

// XP2 pending 0x223e0a0
void LeaderTrait::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223e0a0: mov    DWORD PTR [rdi+0x10],esi
    0x223e0a3: ret
    */
    xp2::unimplemented(0x223e0a0);
}

// Linux XP2 RVA 0x227dc30
// Linux XP2 RVA 0x227dc60
LeaderTrait::~LeaderTrait() = default;

// XP2 pending 0x22e32a0
void LeaderTrait::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e32a0: mov    DWORD PTR [rdi+0x14],esi
    0x22e32a3: ret
    */
    xp2::unimplemented(0x22e32a0);
}

// XP2 pending 0x231cd50
void LeaderTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cd50: ret
    */
    xp2::unimplemented(0x231cd50);
}

} // namespace GameCore::Definition
