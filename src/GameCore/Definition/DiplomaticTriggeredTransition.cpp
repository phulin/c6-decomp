#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2096d20
const char * DiplomaticTriggeredTransition::GetTransitionState() const {
    /* XP2 assembly
    0x2096d20: add    rdi,0x28
    0x2096d24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2096d20);
}

// XP2 pending 0x21f3cf0
void DiplomaticTriggeredTransition::SetCivilizationLevel(const char * civilizationLevel) {
    /* XP2 assembly
    0x21f3cf0: add    rdi,0x18
    0x21f3cf4: test   rsi,rsi
    0x21f3cf7: je     21f3cfe
    0x21f3cf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3cfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f3cf0);
}

// XP2 pending 0x21f3d10
void DiplomaticTriggeredTransition::SetOpponentCivilizationLevel(const char * opponentCivilizationLevel) {
    /* XP2 assembly
    0x21f3d10: add    rdi,0x20
    0x21f3d14: test   rsi,rsi
    0x21f3d17: je     21f3d1e
    0x21f3d19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3d1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f3d10);
}

// XP2 pending 0x21f3d30
void DiplomaticTriggeredTransition::SetTransitionState(const char * transitionState) {
    /* XP2 assembly
    0x21f3d30: add    rdi,0x28
    0x21f3d34: test   rsi,rsi
    0x21f3d37: je     21f3d3e
    0x21f3d39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3d3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f3d30);
}

// XP2 pending 0x21f3d50
void DiplomaticTriggeredTransition::SetTriggerType(const char * triggerType) {
    /* XP2 assembly
    0x21f3d50: add    rdi,0x30
    0x21f3d54: test   rsi,rsi
    0x21f3d57: je     21f3d5e
    0x21f3d59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3d5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f3d50);
}

// Linux XP2 RVA 0x222d580
DiplomaticTriggeredTransition::DiplomaticTriggeredTransition() = default;

// Linux XP2 RVA 0x227aa30
// Linux XP2 RVA 0x227aa70
DiplomaticTriggeredTransition::~DiplomaticTriggeredTransition() = default;

// XP2 pending 0x231b950
void DiplomaticTriggeredTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b950: ret
    */
    xp2::unimplemented(0x231b950);
}

} // namespace GameCore::Definition
