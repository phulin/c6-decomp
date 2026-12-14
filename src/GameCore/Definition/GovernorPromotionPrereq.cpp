#include "GameCore/Definition/GovernorPromotionPrereq.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fbde0
void GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbde0: add    rdi,0x18
    0x21fbde4: test   rsi,rsi
    0x21fbde7: je     21fbdee
    0x21fbde9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbdee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbde0);
}

// XP2 pending 0x21fbe00
void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    /* XP2 assembly
    0x21fbe00: add    rdi,0x20
    0x21fbe04: test   rsi,rsi
    0x21fbe07: je     21fbe0e
    0x21fbe09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbe0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbe00);
}

// Linux XP2 RVA 0x22372f0
GovernorPromotionPrereq::GovernorPromotionPrereq() = default;

// XP2 pending 0x2237350
void GovernorPromotionPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2237350: mov    DWORD PTR [rdi+0x10],esi
    0x2237353: ret
    */
    xp2::unimplemented(0x2237350);
}

// Linux XP2 RVA 0x227ca40
// Linux XP2 RVA 0x227ca70
GovernorPromotionPrereq::~GovernorPromotionPrereq() = default;

// XP2 pending 0x22d6ef0
void GovernorPromotionPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d6ef0: mov    DWORD PTR [rdi+0x14],esi
    0x22d6ef3: ret
    */
    xp2::unimplemented(0x22d6ef0);
}

// XP2 pending 0x231c680
void GovernorPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c680: ret
    */
    xp2::unimplemented(0x231c680);
}

} // namespace GameCore::Definition
