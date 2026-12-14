#include "GameCore/Definition/RandomAgendaEraTag.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2207fb0
void RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x2207fb0: add    rdi,0x18
    0x2207fb4: test   rsi,rsi
    0x2207fb7: je     2207fbe
    0x2207fb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207fbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207fb0);
}

// XP2 pending 0x2207fd0
void RandomAgendaEraTag::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x2207fd0: add    rdi,0x20
    0x2207fd4: test   rsi,rsi
    0x2207fd7: je     2207fde
    0x2207fd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207fde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207fd0);
}

// Linux XP2 RVA 0x2244650
RandomAgendaEraTag::RandomAgendaEraTag() = default;

// XP2 pending 0x22446b0
void RandomAgendaEraTag::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22446b0: mov    DWORD PTR [rdi+0x10],esi
    0x22446b3: ret
    */
    xp2::unimplemented(0x22446b0);
}

// Linux XP2 RVA 0x227f1c0
// Linux XP2 RVA 0x227f1f0
RandomAgendaEraTag::~RandomAgendaEraTag() = default;

// XP2 pending 0x22f74b0
void RandomAgendaEraTag::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f74b0: mov    DWORD PTR [rdi+0x14],esi
    0x22f74b3: ret
    */
    xp2::unimplemented(0x22f74b0);
}

// XP2 pending 0x231d950
void RandomAgendaEraTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d950: ret
    */
    xp2::unimplemented(0x231d950);
}

} // namespace GameCore::Definition
