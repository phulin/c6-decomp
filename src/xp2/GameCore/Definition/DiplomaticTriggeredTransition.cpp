#include "xp2/GameCore/Definition/DiplomaticTriggeredTransition.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x222d580
DiplomaticTriggeredTransition::DiplomaticTriggeredTransition() {
    /* XP2 assembly
    0x222d580: push   r15
    0x222d582: push   r14
    0x222d584: push   r13
    0x222d586: push   r12
    0x222d588: push   rbx
    0x222d589: mov    rbx,rdi
    0x222d58c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222d591: mov    rax,QWORD PTR [rip+0x18e7800]        # 3b14d98 <vtable for GameCore::Definition::DiplomaticTriggeredTransition+0xf06b0>
    0x222d598: add    rax,0x10
    0x222d59c: mov    QWORD PTR [rbx],rax
    0x222d59f: lea    r14,[rbx+0x18]
    0x222d5a3: mov    rdi,r14
    0x222d5a6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d5ab: lea    r15,[rbx+0x20]
    0x222d5af: mov    rdi,r15
    0x222d5b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d5b7: lea    r13,[rbx+0x28]
    0x222d5bb: mov    rdi,r13
    0x222d5be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d5c3: lea    rdi,[rbx+0x30]
    0x222d5c7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d5cc: pop    rbx
    0x222d5cd: pop    r12
    0x222d5cf: pop    r13
    0x222d5d1: pop    r14
    0x222d5d3: pop    r15
    0x222d5d5: ret
    0x222d5d6: mov    r12,rax
    0x222d5d9: mov    rdi,r13
    0x222d5dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222d5e1: jmp    222d5e6
    0x222d5e3: mov    r12,rax
    0x222d5e6: mov    rdi,r15
    0x222d5e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222d5ee: jmp    222d5f3
    0x222d5f0: mov    r12,rax
    0x222d5f3: mov    rdi,r14
    0x222d5f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222d5fb: jmp    222d600
    0x222d5fd: mov    r12,rax
    0x222d600: mov    rdi,rbx
    0x222d603: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222d608: mov    rdi,r12
    0x222d60b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222d580);
}

// XP2 pending 0x222d610
void DiplomaticTriggeredTransition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222d610: mov    DWORD PTR [rdi+0x10],esi
    0x222d613: ret
    */
    xp2::unimplemented(0x222d610);
}

// XP2 pending 0x227aa30
// XP2 pending 0x227aa70
DiplomaticTriggeredTransition::~DiplomaticTriggeredTransition() {
    /* XP2 assembly
    0x227aa30: push   rbx
    0x227aa31: mov    rbx,rdi
    0x227aa34: mov    rax,QWORD PTR [rip+0x189a35d]        # 3b14d98 <vtable for GameCore::Definition::DiplomaticTriggeredTransition+0xf06b0>
    0x227aa3b: add    rax,0x10
    0x227aa3f: mov    QWORD PTR [rbx],rax
    0x227aa42: lea    rdi,[rbx+0x30]
    0x227aa46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aa4b: lea    rdi,[rbx+0x28]
    0x227aa4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aa54: lea    rdi,[rbx+0x20]
    0x227aa58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aa5d: lea    rdi,[rbx+0x18]
    0x227aa61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aa66: mov    rdi,rbx
    0x227aa69: pop    rbx
    0x227aa6a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227aa70: push   rbx
    0x227aa71: mov    rbx,rdi
    0x227aa74: call   1f97170 <GameCore::Definition::DiplomaticTriggeredTransition::~DiplomaticTriggeredTransition()@plt>
    0x227aa79: mov    rdi,rbx
    0x227aa7c: pop    rbx
    0x227aa7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227aa30);
}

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

} // namespace xp2::GameCore::Definition
