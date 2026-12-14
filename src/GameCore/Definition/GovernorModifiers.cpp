#include "GameCore/Definition/GovernorModifiers.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fb840
void GovernorModifiers::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb840: add    rdi,0x18
    0x21fb844: test   rsi,rsi
    0x21fb847: je     21fb84e
    0x21fb849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb84e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb840);
}

// XP2 pending 0x21fb860
void GovernorModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21fb860: add    rdi,0x20
    0x21fb864: test   rsi,rsi
    0x21fb867: je     21fb86e
    0x21fb869: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb86e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb860);
}

// Linux XP2 RVA 0x2236c60
GovernorModifiers::GovernorModifiers() = default;

// XP2 pending 0x2236cc0
void GovernorModifiers::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236cc0: mov    DWORD PTR [rdi+0x10],esi
    0x2236cc3: ret
    */
    xp2::unimplemented(0x2236cc0);
}

// Linux XP2 RVA 0x227c8a0
// Linux XP2 RVA 0x227c8d0
GovernorModifiers::~GovernorModifiers() = default;

// XP2 pending 0x22d58b0
void GovernorModifiers::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d58b0: mov    DWORD PTR [rdi+0x14],esi
    0x22d58b3: ret
    */
    xp2::unimplemented(0x22d58b0);
}

// XP2 pending 0x231c5c0
void GovernorModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c5c0: ret
    */
    xp2::unimplemented(0x231c5c0);
}

} // namespace GameCore::Definition
