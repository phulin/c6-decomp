#include "GameCore/Definition/diplomatic_state.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2096fd0
const char * DiplomaticState::GetStateType() const {
    /* XP2 assembly
    0x2096fd0: add    rdi,0x30
    0x2096fd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2096fd0);
}

// XP2 pending 0x21f3420
void DiplomaticState::SetName(const char * name) {
    /* XP2 assembly
    0x21f3420: add    rdi,0x28
    0x21f3424: test   rsi,rsi
    0x21f3427: je     21f342e
    0x21f3429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f342e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f3420);
}

// XP2 pending 0x21f3440
void DiplomaticState::SetStateType(const char * stateType) {
    /* XP2 assembly
    0x21f3440: push   r14
    0x21f3442: push   rbx
    0x21f3443: push   rax
    0x21f3444: mov    rbx,rsi
    0x21f3447: mov    r14,rdi
    0x21f344a: lea    rdi,[r14+0x30]
    0x21f344e: test   rbx,rbx
    0x21f3451: je     21f3465
    0x21f3453: mov    rsi,rbx
    0x21f3456: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f345b: mov    rdi,rbx
    0x21f345e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3463: jmp    21f346c
    0x21f3465: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f346a: xor    eax,eax
    0x21f346c: mov    DWORD PTR [r14+0x18],eax
    0x21f3470: add    rsp,0x8
    0x21f3474: pop    rbx
    0x21f3475: pop    r14
    0x21f3477: ret
    */
    ::xp2::unimplemented(0x21f3440);
}

// XP2 pending 0x222c9e0
void DiplomaticState::Construct() {
    /* XP2 assembly
    0x222c9e0: push   r15
    0x222c9e2: push   r14
    0x222c9e4: push   rbx
    0x222c9e5: mov    rbx,rdi
    0x222c9e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c9ed: mov    rax,QWORD PTR [rip+0x18dcd9c]        # 3b09790 <vtable for GameCore::Definition::DiplomaticState+0xe51a8>
    0x222c9f4: add    rax,0x10
    0x222c9f8: mov    QWORD PTR [rbx],rax
    0x222c9fb: lea    r14,[rbx+0x28]
    0x222c9ff: mov    rdi,r14
    0x222ca02: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ca07: lea    rdi,[rbx+0x30]
    0x222ca0b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ca10: lea    rdi,[rbx+0x38]
    0x222ca14: call   1eebb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionReferenceCollection()@plt>
    0x222ca19: lea    rdi,[rbx+0x50]
    0x222ca1d: call   1ea9550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::DefinitionReferenceCollection()@plt>
    0x222ca22: add    rbx,0x68
    0x222ca26: mov    rdi,rbx
    0x222ca29: pop    rbx
    0x222ca2a: pop    r14
    0x222ca2c: pop    r15
    0x222ca2e: jmp    1eebb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::DefinitionReferenceCollection()@plt>
    0x222ca33: mov    r15,rax
    0x222ca36: mov    rdi,r14
    0x222ca39: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222ca3e: jmp    222ca43
    0x222ca40: mov    r15,rax
    0x222ca43: mov    rdi,rbx
    0x222ca46: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222ca4b: mov    rdi,r15
    0x222ca4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222c9e0);
}

// XP2 pending 0x227a860
// XP2 pending 0x227a8b0
void DiplomaticState::Destruct() {
    /* XP2 assembly
    0x227a860: push   rbx
    0x227a861: mov    rbx,rdi
    0x227a864: mov    rax,QWORD PTR [rip+0x188ef25]        # 3b09790 <vtable for GameCore::Definition::DiplomaticState+0xe51a8>
    0x227a86b: add    rax,0x10
    0x227a86f: mov    QWORD PTR [rbx],rax
    0x227a872: lea    rdi,[rbx+0x68]
    0x227a876: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x227a87b: lea    rdi,[rbx+0x50]
    0x227a87f: call   1edc2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::~DefinitionReferenceCollection()@plt>
    0x227a884: lea    rdi,[rbx+0x38]
    0x227a888: call   1f9c990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::~DefinitionReferenceCollection()@plt>
    0x227a88d: lea    rdi,[rbx+0x30]
    0x227a891: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a896: lea    rdi,[rbx+0x28]
    0x227a89a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a89f: mov    rdi,rbx
    0x227a8a2: pop    rbx
    0x227a8a3: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a8b0: push   rbx
    0x227a8b1: mov    rbx,rdi
    0x227a8b4: call   1f78730 <GameCore::Definition::DiplomaticState::~DiplomaticState()@plt>
    0x227a8b9: mov    rdi,rbx
    0x227a8bc: pop    rbx
    0x227a8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a860);
}

// XP2 pending 0x231b8b0
void DiplomaticState::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b8b0: push   r14
    0x231b8b2: push   rbx
    0x231b8b3: push   rax
    0x231b8b4: mov    r14,rsi
    0x231b8b7: mov    rbx,rdi
    0x231b8ba: call   1e95210 <GameCore::Definition::DiplomaticState::GetTypeName() const@plt>
    0x231b8bf: mov    rdi,rbx
    0x231b8c2: mov    rsi,r14
    0x231b8c5: mov    rdx,rax
    0x231b8c8: add    rsp,0x8
    0x231b8cc: pop    rbx
    0x231b8cd: pop    r14
    0x231b8cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b8b0);
}

// XP2 pending 0x231b8e0
const char * DiplomaticState::GetTypeName() const {
    /* XP2 assembly
    0x231b8e0: add    rdi,0x30
    0x231b8e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b8e0);
}

// XP2 pending 0x295c680
const char * DiplomaticState::GetName() const {
    /* XP2 assembly
    0x295c680: add    rdi,0x28
    0x295c684: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295c680);
}

} // namespace GameCore::Definition
