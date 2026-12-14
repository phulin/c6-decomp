#include "GameCore/Definition/GovernorPromotionSet.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fbee0
void GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    /* XP2 assembly
    0x21fbee0: add    rdi,0x18
    0x21fbee4: test   rsi,rsi
    0x21fbee7: je     21fbeee
    0x21fbee9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbeee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbee0);
}

// XP2 pending 0x21fbf00
void GovernorPromotionSet::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fbf00: add    rdi,0x20
    0x21fbf04: test   rsi,rsi
    0x21fbf07: je     21fbf0e
    0x21fbf09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbf0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbf00);
}

// Linux XP2 RVA 0x2237360
GovernorPromotionSet::GovernorPromotionSet() = default;

// XP2 pending 0x22373c0
void GovernorPromotionSet::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22373c0: mov    DWORD PTR [rdi+0x10],esi
    0x22373c3: ret
    */
    xp2::unimplemented(0x22373c0);
}

// Linux XP2 RVA 0x227ca90
// Linux XP2 RVA 0x227cac0
GovernorPromotionSet::~GovernorPromotionSet() = default;

// XP2 pending 0x22d71f0
void GovernorPromotionSet::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d71f0: mov    DWORD PTR [rdi+0x14],esi
    0x22d71f3: ret
    */
    xp2::unimplemented(0x22d71f0);
}

// XP2 pending 0x231c6b0
void GovernorPromotionSet::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c6b0: ret
    */
    xp2::unimplemented(0x231c6b0);
}

} // namespace GameCore::Definition
