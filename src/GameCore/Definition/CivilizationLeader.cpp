#include "GameCore/Definition/CivilizationLeader.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21efdd0
void CivilizationLeader::SetCapitalName(const char * capitalName) {
    /* XP2 assembly
    0x21efdd0: add    rdi,0x18
    0x21efdd4: test   rsi,rsi
    0x21efdd7: je     21efdde
    0x21efdd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efdde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efdd0);
}

// XP2 pending 0x21efdf0
void CivilizationLeader::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21efdf0: add    rdi,0x20
    0x21efdf4: test   rsi,rsi
    0x21efdf7: je     21efdfe
    0x21efdf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efdfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efdf0);
}

// XP2 pending 0x21efe10
void CivilizationLeader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21efe10: add    rdi,0x28
    0x21efe14: test   rsi,rsi
    0x21efe17: je     21efe1e
    0x21efe19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efe1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efe10);
}

// Linux XP2 RVA 0x222a4b0
CivilizationLeader::CivilizationLeader() = default;

// XP2 pending 0x222a530
void CivilizationLeader::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222a530: mov    DWORD PTR [rdi+0x10],esi
    0x222a533: ret
    */
    xp2::unimplemented(0x222a530);
}

// Linux XP2 RVA 0x227a000
// Linux XP2 RVA 0x227a040
CivilizationLeader::~CivilizationLeader() = default;

// XP2 pending 0x22b8000
void CivilizationLeader::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b8000: mov    DWORD PTR [rdi+0x14],esi
    0x22b8003: ret
    */
    xp2::unimplemented(0x22b8000);
}

// XP2 pending 0x231b3c0
void CivilizationLeader::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b3c0: ret
    */
    xp2::unimplemented(0x231b3c0);
}

} // namespace GameCore::Definition
