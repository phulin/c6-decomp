#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f3eb0
void DiplomaticTriggers_RequiredState::SetRequiredState(const char * requiredState) {
    /* XP2 assembly
    0x21f3eb0: add    rdi,0x18
    0x21f3eb4: test   rsi,rsi
    0x21f3eb7: je     21f3ebe
    0x21f3eb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3ebe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f3eb0);
}

// XP2 pending 0x21f3ed0
void DiplomaticTriggers_RequiredState::SetTriggerType(const char * triggerType) {
    /* XP2 assembly
    0x21f3ed0: add    rdi,0x20
    0x21f3ed4: test   rsi,rsi
    0x21f3ed7: je     21f3ede
    0x21f3ed9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3ede: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f3ed0);
}

// Linux XP2 RVA 0x222da20
DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState() = default;

// Linux XP2 RVA 0x227aa90
// Linux XP2 RVA 0x227aac0
DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() = default;

// XP2 pending 0x231b960
void DiplomaticTriggers_RequiredState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b960: ret
    */
    xp2::unimplemented(0x231b960);
}

} // namespace GameCore::Definition
