
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTrigger
// XP2 pending 0x222d3f0
GameCore::Definition::DiplomaticTrigger::DiplomaticTrigger() {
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
    throw "TODO: reconstruct 0x222d3f0";
}
// XP2 pending 0x227a9e0
GameCore::Definition::DiplomaticTrigger::~DiplomaticTrigger() {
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
    throw "TODO: reconstruct 0x227a9e0";
}
// XP2 pending 0x227aa10
GameCore::Definition::DiplomaticTrigger::~DiplomaticTrigger() {
    /* XP2 assembly
    0x227aa10: push   rbx
    0x227aa11: mov    rbx,rdi
    0x227aa14: call   1f44660 <GameCore::Definition::DiplomaticTrigger::~DiplomaticTrigger()@plt>
    0x227aa19: mov    rdi,rbx
    0x227aa1c: pop    rbx
    0x227aa1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227aa10";
}
// XP2 pending 0x228ca70
int32 GameCore::Definition::DiplomaticTrigger::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228ca70: mov    eax,DWORD PTR [rdi+0x10]
    0x228ca73: ret
    */
    throw "TODO: reconstruct 0x228ca70";
}
// XP2 pending 0x222d440
void GameCore::Definition::DiplomaticTrigger::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222d440: mov    DWORD PTR [rdi+0x10],esi
    0x222d443: ret
    */
    throw "TODO: reconstruct 0x222d440";
}
// XP2 pending 0x2096d50
uint32 GameCore::Definition::DiplomaticTrigger::GetCollectionIndex() const {
    /* XP2 assembly
    0x2096d50: mov    eax,DWORD PTR [rdi+0x14]
    0x2096d53: ret
    */
    throw "TODO: reconstruct 0x2096d50";
}
// XP2 pending 0x22c04f0
void GameCore::Definition::DiplomaticTrigger::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c04f0: mov    DWORD PTR [rdi+0x14],esi
    0x22c04f3: ret
    */
    throw "TODO: reconstruct 0x22c04f0";
}
// XP2 pending 0x22c0a10
uint32 GameCore::Definition::DiplomaticTrigger::GetTypeHash() const {
    /* XP2 assembly
    0x22c0a10: mov    eax,DWORD PTR [rdi+0x18]
    0x22c0a13: ret
    */
    throw "TODO: reconstruct 0x22c0a10";
}
// XP2 pending 0x231b940
const char * GameCore::Definition::DiplomaticTrigger::GetTypeName() const {
    /* XP2 assembly
    0x231b940: add    rdi,0x20
    0x231b944: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b940";
}
// XP2 pending 0x21f3c00
void GameCore::Definition::DiplomaticTrigger::SetTriggerType(const char * triggerType) {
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
    throw "TODO: reconstruct 0x21f3c00";
}
// XP2 pending 0x2097240
const GameCore::Definition::DiplomaticStateReferenceCollection & GameCore::Definition::DiplomaticTrigger::GetRequiredStateCollection() const {
    /* XP2 assembly
    0x2097240: lea    rax,[rdi+0x28]
    0x2097244: ret
    */
    throw "TODO: reconstruct 0x2097240";
}
// XP2 pending 0x228ca90
void GameCore::Definition::DiplomaticTrigger::SetRequiredStateCollection(GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection) {
    /* XP2 assembly
    0x228ca90: add    rdi,0x28
    0x228ca94: jmp    1e2ca60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    throw "TODO: reconstruct 0x228ca90";
}
// XP2 pending 0x231b910
void GameCore::Definition::DiplomaticTrigger::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231b910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggerCollectionBuilder
// XP2 pending 0x21f3c40
GameCore::Definition::DiplomaticTrigger * GameCore::Definition::DiplomaticTriggerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3c40: push   r14
    0x21f3c42: push   rbx
    0x21f3c43: push   rax
    0x21f3c44: mov    r14,rdi
    0x21f3c47: mov    edi,0x40
    0x21f3c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3c51: mov    rbx,rax
    0x21f3c54: xorps  xmm0,xmm0
    0x21f3c57: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f3c5b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f3c5f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3c63: movaps XMMWORD PTR [rbx],xmm0
    0x21f3c66: mov    rdi,rbx
    0x21f3c69: call   1f064f0 <GameCore::Definition::DiplomaticTrigger::DiplomaticTrigger()@plt>
    0x21f3c6e: mov    rax,QWORD PTR [r14]
    0x21f3c71: xor    esi,esi
    0x21f3c73: mov    rdi,r14
    0x21f3c76: call   QWORD PTR [rax+0xf8]
    0x21f3c7c: mov    rdi,rbx
    0x21f3c7f: mov    esi,eax
    0x21f3c81: call   1e2f690 <GameCore::Definition::DiplomaticTrigger::SetDatabaseRowId(int)@plt>
    0x21f3c86: mov    rax,QWORD PTR [r14]
    0x21f3c89: mov    esi,0x1
    0x21f3c8e: mov    rdi,r14
    0x21f3c91: call   QWORD PTR [rax+0xe8]
    0x21f3c97: mov    rdi,rbx
    0x21f3c9a: mov    rsi,rax
    0x21f3c9d: call   1e0beb0 <GameCore::Definition::DiplomaticTrigger::SetTriggerType(char const*)@plt>
    0x21f3ca2: mov    rax,rbx
    0x21f3ca5: add    rsp,0x8
    0x21f3ca9: pop    rbx
    0x21f3caa: pop    r14
    0x21f3cac: ret
    0x21f3cad: mov    r14,rax
    0x21f3cb0: mov    rdi,rbx
    0x21f3cb3: call   1e79f60 <operator delete(void*)@plt>
    0x21f3cb8: mov    rdi,r14
    0x21f3cbb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3c40";
}
// XP2 pending 0x21f3cc0
const char * GameCore::Definition::DiplomaticTriggerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3cc0: lea    rax,[rip+0xc457fb]        # 2e394c2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x38a2>
    0x21f3cc7: ret
    */
    throw "TODO: reconstruct 0x21f3cc0";
}
// XP2 pending 0x21f3cd0
const char * GameCore::Definition::DiplomaticTriggerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3cd0: lea    rax,[rip+0xc45813]        # 2e394ea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x38ca>
    0x21f3cd7: ret
    */
    throw "TODO: reconstruct 0x21f3cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder
// XP2 pending 0x228ca40
const char * GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ca40: lea    rax,[rip+0xbbce2d]        # 2e49874 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13c54>
    0x228ca47: ret
    */
    throw "TODO: reconstruct 0x228ca40";
}
// XP2 pending 0x228ca80
void GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection) {
    /* XP2 assembly
    0x228ca80: jmp    1e381d0 <GameCore::Definition::DiplomaticTrigger::SetRequiredStateCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    throw "TODO: reconstruct 0x228ca80";
}
#endif // XP2 scaffold
