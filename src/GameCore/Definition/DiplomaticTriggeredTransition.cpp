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

// XP2 pending 0x2096d30
const GameCore::Definition::DiplomaticState * DiplomaticTriggeredTransition::GetTransitionStateReference() const {
    /* XP2 assembly
    0x2096d30: mov    rax,QWORD PTR [rdi+0x48]
    0x2096d34: ret
    */
    xp2::unimplemented(0x2096d30);
}

// XP2 pending 0x2096d40
const GameCore::Definition::DiplomaticTrigger * DiplomaticTriggeredTransition::GetTriggerReference() const {
    /* XP2 assembly
    0x2096d40: mov    rax,QWORD PTR [rdi+0x50]
    0x2096d44: ret
    */
    xp2::unimplemented(0x2096d40);
}

// XP2 pending 0x2097210
const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetCivLevelReference() const {
    /* XP2 assembly
    0x2097210: mov    rax,QWORD PTR [rdi+0x38]
    0x2097214: ret
    */
    xp2::unimplemented(0x2097210);
}

// XP2 pending 0x2097230
const GameCore::Definition::CivilizationLevel * DiplomaticTriggeredTransition::GetOpponentCivLevelReference() const {
    /* XP2 assembly
    0x2097230: mov    rax,QWORD PTR [rdi+0x40]
    0x2097234: ret
    */
    xp2::unimplemented(0x2097230);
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

// XP2 pending 0x222d610
void DiplomaticTriggeredTransition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222d610: mov    DWORD PTR [rdi+0x10],esi
    0x222d613: ret
    */
    xp2::unimplemented(0x222d610);
}

// Linux XP2 RVA 0x227aa30
// Linux XP2 RVA 0x227aa70
DiplomaticTriggeredTransition::~DiplomaticTriggeredTransition() = default;

// XP2 pending 0x228cad0
int32_t DiplomaticTriggeredTransition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228cad0: mov    eax,DWORD PTR [rdi+0x10]
    0x228cad3: ret
    */
    xp2::unimplemented(0x228cad0);
}

// XP2 pending 0x228caf0
void DiplomaticTriggeredTransition::SetCivLevelReference(const GameCore::Definition::CivilizationLevel * civLevelReference) {
    /* XP2 assembly
    0x228caf0: mov    QWORD PTR [rdi+0x38],rsi
    0x228caf4: ret
    */
    xp2::unimplemented(0x228caf0);
}

// XP2 pending 0x228cb20
void DiplomaticTriggeredTransition::SetOpponentCivLevelReference(const GameCore::Definition::CivilizationLevel * opponentCivLevelReference) {
    /* XP2 assembly
    0x228cb20: mov    QWORD PTR [rdi+0x40],rsi
    0x228cb24: ret
    */
    xp2::unimplemented(0x228cb20);
}

// XP2 pending 0x228cb50
void DiplomaticTriggeredTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) {
    /* XP2 assembly
    0x228cb50: mov    QWORD PTR [rdi+0x48],rsi
    0x228cb54: ret
    */
    xp2::unimplemented(0x228cb50);
}

// XP2 pending 0x228cbd0
void DiplomaticTriggeredTransition::SetTriggerReference(const GameCore::Definition::DiplomaticTrigger * triggerReference) {
    /* XP2 assembly
    0x228cbd0: mov    QWORD PTR [rdi+0x50],rsi
    0x228cbd4: ret
    */
    xp2::unimplemented(0x228cbd0);
}

// XP2 pending 0x22c0cf0
void DiplomaticTriggeredTransition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c0cf0: mov    DWORD PTR [rdi+0x14],esi
    0x22c0cf3: ret
    */
    xp2::unimplemented(0x22c0cf0);
}

// XP2 pending 0x231b950
void DiplomaticTriggeredTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b950: ret
    */
    xp2::unimplemented(0x231b950);
}

} // namespace GameCore::Definition
