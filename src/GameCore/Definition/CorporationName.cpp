#include "GameCore/Definition/CorporationName.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f1a30
void CorporationName::SetNameType(const char * nameType) {
    /* XP2 assembly
    0x21f1a30: add    rdi,0x20
    0x21f1a34: test   rsi,rsi
    0x21f1a37: je     21f1a3e
    0x21f1a39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1a3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f1a30);
}

// XP2 pending 0x21f1a50
void CorporationName::SetTextKey(const char * textKey) {
    /* XP2 assembly
    0x21f1a50: add    rdi,0x28
    0x21f1a54: test   rsi,rsi
    0x21f1a57: je     21f1a5e
    0x21f1a59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1a5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f1a50);
}

// Linux XP2 RVA 0x222b4a0
CorporationName::CorporationName() = default;

// XP2 pending 0x222b500
void CorporationName::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b500: mov    DWORD PTR [rdi+0x10],esi
    0x222b503: ret
    */
    xp2::unimplemented(0x222b500);
}

// XP2 pending 0x222b510
void CorporationName::SetID(int32_t iD) {
    /* XP2 assembly
    0x222b510: mov    DWORD PTR [rdi+0x18],esi
    0x222b513: ret
    */
    xp2::unimplemented(0x222b510);
}

// Linux XP2 RVA 0x227a420
// Linux XP2 RVA 0x227a450
CorporationName::~CorporationName() = default;

// XP2 pending 0x22bafa0
void CorporationName::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bafa0: mov    DWORD PTR [rdi+0x14],esi
    0x22bafa3: ret
    */
    xp2::unimplemented(0x22bafa0);
}

// XP2 pending 0x231b5d0
void CorporationName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b5d0: ret
    */
    xp2::unimplemented(0x231b5d0);
}

} // namespace GameCore::Definition
