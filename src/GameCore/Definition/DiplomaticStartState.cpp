#include "GameCore/Definition/DiplomaticStartState.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f32b0
void DiplomaticStartState::SetDiplomaticStateType(const char * diplomaticStateType) {
    /* XP2 assembly
    0x21f32b0: add    rdi,0x18
    0x21f32b4: test   rsi,rsi
    0x21f32b7: je     21f32be
    0x21f32b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f32b0);
}

// XP2 pending 0x21f32d0
void DiplomaticStartState::SetOpponentCivLevel(const char * opponentCivLevel) {
    /* XP2 assembly
    0x21f32d0: add    rdi,0x20
    0x21f32d4: test   rsi,rsi
    0x21f32d7: je     21f32de
    0x21f32d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f32d0);
}

// XP2 pending 0x21f32f0
void DiplomaticStartState::SetPlayerCivLevel(const char * playerCivLevel) {
    /* XP2 assembly
    0x21f32f0: add    rdi,0x28
    0x21f32f4: test   rsi,rsi
    0x21f32f7: je     21f32fe
    0x21f32f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f32fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f32f0);
}

// Linux XP2 RVA 0x222c650
DiplomaticStartState::DiplomaticStartState() = default;

// Linux XP2 RVA 0x227a7e0
// Linux XP2 RVA 0x227a820
DiplomaticStartState::~DiplomaticStartState() = default;

// XP2 pending 0x231b8a0
void DiplomaticStartState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b8a0: ret
    */
    xp2::unimplemented(0x231b8a0);
}

} // namespace GameCore::Definition
