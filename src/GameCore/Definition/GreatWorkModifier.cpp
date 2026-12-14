#include "GameCore/Definition/GreatWorkModifier.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fd960
void GreatWorkModifier::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fd960: add    rdi,0x18
    0x21fd964: test   rsi,rsi
    0x21fd967: je     21fd96e
    0x21fd969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fd960);
}

// XP2 pending 0x21fd980
void GreatWorkModifier::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21fd980: add    rdi,0x20
    0x21fd984: test   rsi,rsi
    0x21fd987: je     21fd98e
    0x21fd989: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd98e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fd980);
}

// Linux XP2 RVA 0x2238f20
GreatWorkModifier::GreatWorkModifier() = default;

// XP2 pending 0x2238f80
void GreatWorkModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2238f80: mov    DWORD PTR [rdi+0x10],esi
    0x2238f83: ret
    */
    xp2::unimplemented(0x2238f80);
}

// Linux XP2 RVA 0x227ce80
// Linux XP2 RVA 0x227ceb0
GreatWorkModifier::~GreatWorkModifier() = default;

// XP2 pending 0x22da6b0
void GreatWorkModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22da6b0: mov    DWORD PTR [rdi+0x14],esi
    0x22da6b3: ret
    */
    xp2::unimplemented(0x22da6b0);
}

// XP2 pending 0x231c880
void GreatWorkModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c880: ret
    */
    xp2::unimplemented(0x231c880);
}

} // namespace GameCore::Definition
