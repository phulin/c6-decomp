#include "xp2/GameCore/Definition/DiplomaticTrigger.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2096d50
uint32_t DiplomaticTrigger::GetCollectionIndex() const {
    /* XP2 assembly
    0x2096d50: mov    eax,DWORD PTR [rdi+0x14]
    0x2096d53: ret
    */
    xp2::unimplemented(0x2096d50);
}

// XP2 pending 0x2097240
const GameCore::Definition::DiplomaticStateReferenceCollection & DiplomaticTrigger::GetRequiredStateCollection() const {
    /* XP2 assembly
    0x2097240: lea    rax,[rdi+0x28]
    0x2097244: ret
    */
    xp2::unimplemented(0x2097240);
}

// XP2 pending 0x21f3c00
void DiplomaticTrigger::SetTriggerType(const char * triggerType) {
    /* XP2 assembly
    0x21f3c00: push   r14
    0x21f3c02: push   rbx
    0x21f3c03: push   rax
    0x21f3c04: mov    rbx,rsi
    0x21f3c07: mov    r14,rdi
    0x21f3c0a: lea    rdi,[r14+0x20]
    0x21f3c0e: test   rbx,rbx
    0x21f3c11: je     21f3c25
    0x21f3c13: mov    rsi,rbx
    0x21f3c16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f3c1b: mov    rdi,rbx
    0x21f3c1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3c23: jmp    21f3c2c
    0x21f3c25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f3c2a: xor    eax,eax
    0x21f3c2c: mov    DWORD PTR [r14+0x18],eax
    0x21f3c30: add    rsp,0x8
    0x21f3c34: pop    rbx
    0x21f3c35: pop    r14
    0x21f3c37: ret
    */
    xp2::unimplemented(0x21f3c00);
}

// XP2 pending 0x222d3f0
DiplomaticTrigger::DiplomaticTrigger() {
    /* XP2 assembly
    0x222d3f0: push   r14
    0x222d3f2: push   rbx
    0x222d3f3: push   rax
    0x222d3f4: mov    rbx,rdi
    0x222d3f7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222d3fc: mov    rax,QWORD PTR [rip+0x18e7ded]        # 3b151f0 <vtable for GameCore::Definition::DiplomaticTrigger+0xf0b48>
    0x222d403: add    rax,0x10
    0x222d407: mov    QWORD PTR [rbx],rax
    0x222d40a: lea    rdi,[rbx+0x20]
    0x222d40e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222d413: add    rbx,0x28
    0x222d417: mov    rdi,rbx
    0x222d41a: add    rsp,0x8
    0x222d41e: pop    rbx
    0x222d41f: pop    r14
    0x222d421: jmp    1e2ce10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::DefinitionReferenceCollection()@plt>
    0x222d426: mov    r14,rax
    0x222d429: mov    rdi,rbx
    0x222d42c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222d431: mov    rdi,r14
    0x222d434: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222d3f0);
}

// XP2 pending 0x222d440
void DiplomaticTrigger::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222d440: mov    DWORD PTR [rdi+0x10],esi
    0x222d443: ret
    */
    xp2::unimplemented(0x222d440);
}

// XP2 pending 0x227a9e0
// XP2 pending 0x227aa10
DiplomaticTrigger::~DiplomaticTrigger() {
    /* XP2 assembly
    0x227a9e0: push   rbx
    0x227a9e1: mov    rbx,rdi
    0x227a9e4: mov    rax,QWORD PTR [rip+0x189a805]        # 3b151f0 <vtable for GameCore::Definition::DiplomaticTrigger+0xf0b48>
    0x227a9eb: add    rax,0x10
    0x227a9ef: mov    QWORD PTR [rbx],rax
    0x227a9f2: lea    rdi,[rbx+0x28]
    0x227a9f6: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x227a9fb: lea    rdi,[rbx+0x20]
    0x227a9ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227aa04: mov    rdi,rbx
    0x227aa07: pop    rbx
    0x227aa08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227aa10: push   rbx
    0x227aa11: mov    rbx,rdi
    0x227aa14: call   1f44660 <GameCore::Definition::DiplomaticTrigger::~DiplomaticTrigger()@plt>
    0x227aa19: mov    rdi,rbx
    0x227aa1c: pop    rbx
    0x227aa1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a9e0);
}

// XP2 pending 0x228ca70
int32_t DiplomaticTrigger::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228ca70: mov    eax,DWORD PTR [rdi+0x10]
    0x228ca73: ret
    */
    xp2::unimplemented(0x228ca70);
}

// XP2 pending 0x228ca90
void DiplomaticTrigger::SetRequiredStateCollection(GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection) {
    /* XP2 assembly
    0x228ca90: add    rdi,0x28
    0x228ca94: jmp    1e2ca60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    xp2::unimplemented(0x228ca90);
}

// XP2 pending 0x22c04f0
void DiplomaticTrigger::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c04f0: mov    DWORD PTR [rdi+0x14],esi
    0x22c04f3: ret
    */
    xp2::unimplemented(0x22c04f0);
}

// XP2 pending 0x22c0a10
uint32_t DiplomaticTrigger::GetTypeHash() const {
    /* XP2 assembly
    0x22c0a10: mov    eax,DWORD PTR [rdi+0x18]
    0x22c0a13: ret
    */
    xp2::unimplemented(0x22c0a10);
}

// XP2 pending 0x231b910
void DiplomaticTrigger::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b910: push   r14
    0x231b912: push   rbx
    0x231b913: push   rax
    0x231b914: mov    r14,rsi
    0x231b917: mov    rbx,rdi
    0x231b91a: call   1e19950 <GameCore::Definition::DiplomaticTrigger::GetTypeName() const@plt>
    0x231b91f: mov    rdi,rbx
    0x231b922: mov    rsi,r14
    0x231b925: mov    rdx,rax
    0x231b928: add    rsp,0x8
    0x231b92c: pop    rbx
    0x231b92d: pop    r14
    0x231b92f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b910);
}

// XP2 pending 0x231b940
const char * DiplomaticTrigger::GetTypeName() const {
    /* XP2 assembly
    0x231b940: add    rdi,0x20
    0x231b944: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b940);
}

} // namespace xp2::GameCore::Definition
