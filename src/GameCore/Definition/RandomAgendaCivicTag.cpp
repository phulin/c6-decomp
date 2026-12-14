#include "GameCore/Definition/RandomAgendaCivicTag.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2207eb0
void RandomAgendaCivicTag::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x2207eb0: add    rdi,0x18
    0x2207eb4: test   rsi,rsi
    0x2207eb7: je     2207ebe
    0x2207eb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207ebe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207eb0);
}

// XP2 pending 0x2207ed0
void RandomAgendaCivicTag::SetCivicType(const char * civicType) {
    /* XP2 assembly
    0x2207ed0: add    rdi,0x20
    0x2207ed4: test   rsi,rsi
    0x2207ed7: je     2207ede
    0x2207ed9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207ede: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207ed0);
}

// Linux XP2 RVA 0x22445e0
RandomAgendaCivicTag::RandomAgendaCivicTag() = default;

// XP2 pending 0x2244640
void RandomAgendaCivicTag::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2244640: mov    DWORD PTR [rdi+0x10],esi
    0x2244643: ret
    */
    xp2::unimplemented(0x2244640);
}

// Linux XP2 RVA 0x227f170
// Linux XP2 RVA 0x227f1a0
RandomAgendaCivicTag::~RandomAgendaCivicTag() = default;

// XP2 pending 0x22f71b0
void RandomAgendaCivicTag::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f71b0: mov    DWORD PTR [rdi+0x14],esi
    0x22f71b3: ret
    */
    xp2::unimplemented(0x22f71b0);
}

// XP2 pending 0x231d920
void RandomAgendaCivicTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d920: ret
    */
    xp2::unimplemented(0x231d920);
}

} // namespace GameCore::Definition
