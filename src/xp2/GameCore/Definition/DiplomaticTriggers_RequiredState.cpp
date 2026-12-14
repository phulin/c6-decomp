#include "xp2/GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x222da20
DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState() {
    /* XP2 assembly
    0x222da20: push   r15
    0x222da22: push   r14
    0x222da24: push   rbx
    0x222da25: mov    rbx,rdi
    0x222da28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222da2d: mov    rax,QWORD PTR [rip+0x18dee84]        # 3b0c8b8 <vtable for GameCore::Definition::DiplomaticTriggers_RequiredState+0xe8190>
    0x222da34: add    rax,0x10
    0x222da38: mov    QWORD PTR [rbx],rax
    0x222da3b: lea    r14,[rbx+0x18]
    0x222da3f: mov    rdi,r14
    0x222da42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222da47: lea    rdi,[rbx+0x20]
    0x222da4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222da50: pop    rbx
    0x222da51: pop    r14
    0x222da53: pop    r15
    0x222da55: ret
    0x222da56: mov    r15,rax
    0x222da59: mov    rdi,r14
    0x222da5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222da61: jmp    222da66
    0x222da63: mov    r15,rax
    0x222da66: mov    rdi,rbx
    0x222da69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222da6e: mov    rdi,r15
    0x222da71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222da20);
}

// XP2 pending 0x222da80
void DiplomaticTriggers_RequiredState::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222da80: mov    DWORD PTR [rdi+0x10],esi
    0x222da83: ret
    */
    xp2::unimplemented(0x222da80);
}

// XP2 pending 0x227aa90
// XP2 pending 0x227aac0
DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() {
    /* XP2 assembly
    0x227aa90: push   rbx
    0x227aa91: mov    rbx,rdi
    0x227aa94: mov    rax,QWORD PTR [rip+0x1891e1d]        # 3b0c8b8 <vtable for GameCore::Definition::DiplomaticTriggers_RequiredState+0xe8190>
    0x227aa9b: add    rax,0x10
    0x227aa9f: mov    QWORD PTR [rbx],rax
    0x227aaa2: lea    rdi,[rbx+0x20]
    0x227aaa6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aaab: lea    rdi,[rbx+0x18]
    0x227aaaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aab4: mov    rdi,rbx
    0x227aab7: pop    rbx
    0x227aab8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227aac0: push   rbx
    0x227aac1: mov    rbx,rdi
    0x227aac4: call   1f0c100 <GameCore::Definition::DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState()@plt>
    0x227aac9: mov    rdi,rbx
    0x227aacc: pop    rbx
    0x227aacd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227aa90);
}

// XP2 pending 0x228cc10
int32_t DiplomaticTriggers_RequiredState::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228cc10: mov    eax,DWORD PTR [rdi+0x10]
    0x228cc13: ret
    */
    xp2::unimplemented(0x228cc10);
}

// XP2 pending 0x228cc30
void DiplomaticTriggers_RequiredState::SetStateReference(const GameCore::Definition::DiplomaticState * stateReference) {
    /* XP2 assembly
    0x228cc30: mov    QWORD PTR [rdi+0x28],rsi
    0x228cc34: ret
    */
    xp2::unimplemented(0x228cc30);
}

// XP2 pending 0x22c0ff0
void DiplomaticTriggers_RequiredState::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c0ff0: mov    DWORD PTR [rdi+0x14],esi
    0x22c0ff3: ret
    */
    xp2::unimplemented(0x22c0ff0);
}

// XP2 pending 0x231b960
void DiplomaticTriggers_RequiredState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b960: ret
    */
    xp2::unimplemented(0x231b960);
}

} // namespace xp2::GameCore::Definition
