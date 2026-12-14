
#if 0 // XP2 scaffold
// GameCore::Definition::NodeDefinition
// XP2 pending 0x2240fb0
GameCore::Definition::NodeDefinition::NodeDefinition() {
    /* XP2 assembly
    0x2240fb0: push   r15
    0x2240fb2: push   r14
    0x2240fb4: push   rbx
    0x2240fb5: mov    rbx,rdi
    0x2240fb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240fbd: mov    rax,QWORD PTR [rip+0x18cb984]        # 3b0c948 <vtable for GameCore::Definition::NodeDefinition+0xe63a0>
    0x2240fc4: add    rax,0x10
    0x2240fc8: mov    QWORD PTR [rbx],rax
    0x2240fcb: lea    r14,[rbx+0x28]
    0x2240fcf: mov    rdi,r14
    0x2240fd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240fd7: lea    rdi,[rbx+0x30]
    0x2240fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240fe0: pop    rbx
    0x2240fe1: pop    r14
    0x2240fe3: pop    r15
    0x2240fe5: ret
    0x2240fe6: mov    r15,rax
    0x2240fe9: mov    rdi,r14
    0x2240fec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240ff1: jmp    2240ff6
    0x2240ff3: mov    r15,rax
    0x2240ff6: mov    rdi,rbx
    0x2240ff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240ffe: mov    rdi,r15
    0x2241001: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2240fb0";
}
// XP2 pending 0x227e6f0
GameCore::Definition::NodeDefinition::~NodeDefinition() {
    /* XP2 assembly
    0x227e6f0: push   rbx
    0x227e6f1: mov    rbx,rdi
    0x227e6f4: mov    rax,QWORD PTR [rip+0x188e24d]        # 3b0c948 <vtable for GameCore::Definition::NodeDefinition+0xe63a0>
    0x227e6fb: add    rax,0x10
    0x227e6ff: mov    QWORD PTR [rbx],rax
    0x227e702: lea    rdi,[rbx+0x30]
    0x227e706: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e70b: lea    rdi,[rbx+0x28]
    0x227e70f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e714: mov    rdi,rbx
    0x227e717: pop    rbx
    0x227e718: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e6f0";
}
// XP2 pending 0x227e720
GameCore::Definition::NodeDefinition::~NodeDefinition() {
    /* XP2 assembly
    0x227e720: push   rbx
    0x227e721: mov    rbx,rdi
    0x227e724: call   1f90eb0 <GameCore::Definition::NodeDefinition::~NodeDefinition()@plt>
    0x227e729: mov    rdi,rbx
    0x227e72c: pop    rbx
    0x227e72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e720";
}
// XP2 pending 0x2241010
void GameCore::Definition::NodeDefinition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241010: mov    DWORD PTR [rdi+0x10],esi
    0x2241013: ret
    */
    throw "TODO: reconstruct 0x2241010";
}
// XP2 pending 0x26ef090
uint32 GameCore::Definition::NodeDefinition::GetCollectionIndex() const {
    /* XP2 assembly
    0x26ef090: mov    eax,DWORD PTR [rdi+0x14]
    0x26ef093: ret
    */
    throw "TODO: reconstruct 0x26ef090";
}
// XP2 pending 0x22edca0
void GameCore::Definition::NodeDefinition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22edca0: mov    DWORD PTR [rdi+0x14],esi
    0x22edca3: ret
    */
    throw "TODO: reconstruct 0x22edca0";
}
// XP2 pending 0x22ee1d0
uint32 GameCore::Definition::NodeDefinition::GetTypeHash() const {
    /* XP2 assembly
    0x22ee1d0: mov    eax,DWORD PTR [rdi+0x18]
    0x22ee1d3: ret
    */
    throw "TODO: reconstruct 0x22ee1d0";
}
// XP2 pending 0x231d370
const char * GameCore::Definition::NodeDefinition::GetTypeName() const {
    /* XP2 assembly
    0x231d370: add    rdi,0x30
    0x231d374: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d370";
}
// XP2 pending 0x2204770
void GameCore::Definition::NodeDefinition::SetDescription(const char * description) {
    /* XP2 assembly
    0x2204770: add    rdi,0x28
    0x2204774: test   rsi,rsi
    0x2204777: je     220477e
    0x2204779: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220477e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2204770";
}
// XP2 pending 0x2241020
void GameCore::Definition::NodeDefinition::SetNodeId(int32 nodeId) {
    /* XP2 assembly
    0x2241020: mov    DWORD PTR [rdi+0x1c],esi
    0x2241023: ret
    */
    throw "TODO: reconstruct 0x2241020";
}
// XP2 pending 0x26b8600
const char * GameCore::Definition::NodeDefinition::GetNodeType() const {
    /* XP2 assembly
    0x26b8600: add    rdi,0x30
    0x26b8604: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26b8600";
}
// XP2 pending 0x2204790
void GameCore::Definition::NodeDefinition::SetNodeType(const char * nodeType) {
    /* XP2 assembly
    0x2204790: push   r14
    0x2204792: push   rbx
    0x2204793: push   rax
    0x2204794: mov    rbx,rsi
    0x2204797: mov    r14,rdi
    0x220479a: lea    rdi,[r14+0x30]
    0x220479e: test   rbx,rbx
    0x22047a1: je     22047b5
    0x22047a3: mov    rsi,rbx
    0x22047a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22047ab: mov    rdi,rbx
    0x22047ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22047b3: jmp    22047bc
    0x22047b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22047ba: xor    eax,eax
    0x22047bc: mov    DWORD PTR [r14+0x18],eax
    0x22047c0: add    rsp,0x8
    0x22047c4: pop    rbx
    0x22047c5: pop    r14
    0x22047c7: ret
    */
    throw "TODO: reconstruct 0x2204790";
}
// XP2 pending 0x2241030
void GameCore::Definition::NodeDefinition::SetShapeId(int32 shapeId) {
    /* XP2 assembly
    0x2241030: mov    DWORD PTR [rdi+0x20],esi
    0x2241033: ret
    */
    throw "TODO: reconstruct 0x2241030";
}
// XP2 pending 0x231d340
void GameCore::Definition::NodeDefinition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d340: push   r14
    0x231d342: push   rbx
    0x231d343: push   rax
    0x231d344: mov    r14,rsi
    0x231d347: mov    rbx,rdi
    0x231d34a: call   1f4ef90 <GameCore::Definition::NodeDefinition::GetTypeName() const@plt>
    0x231d34f: mov    rdi,rbx
    0x231d352: mov    rsi,r14
    0x231d355: mov    rdx,rax
    0x231d358: add    rsp,0x8
    0x231d35c: pop    rbx
    0x231d35d: pop    r14
    0x231d35f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NodeDefinitionCollectionBuilder
// XP2 pending 0x22047d0
GameCore::Definition::NodeDefinition * GameCore::Definition::NodeDefinitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22047d0: push   r14
    0x22047d2: push   rbx
    0x22047d3: push   rax
    0x22047d4: mov    r14,rdi
    0x22047d7: mov    edi,0x38
    0x22047dc: call   1e72570 <operator new(unsigned long)@plt>
    0x22047e1: mov    rbx,rax
    0x22047e4: xorps  xmm0,xmm0
    0x22047e7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22047eb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22047ef: movaps XMMWORD PTR [rbx],xmm0
    0x22047f2: mov    QWORD PTR [rbx+0x30],0x0
    0x22047fa: mov    rdi,rbx
    0x22047fd: call   1ed7d10 <GameCore::Definition::NodeDefinition::NodeDefinition()@plt>
    0x2204802: mov    rax,QWORD PTR [r14]
    0x2204805: xor    esi,esi
    0x2204807: mov    rdi,r14
    0x220480a: call   QWORD PTR [rax+0xf8]
    0x2204810: mov    rdi,rbx
    0x2204813: mov    esi,eax
    0x2204815: call   1ea40c0 <GameCore::Definition::NodeDefinition::SetDatabaseRowId(int)@plt>
    0x220481a: mov    rax,QWORD PTR [r14]
    0x220481d: mov    esi,0x1
    0x2204822: mov    rdi,r14
    0x2204825: call   QWORD PTR [rax+0xe8]
    0x220482b: mov    rdi,rbx
    0x220482e: mov    rsi,rax
    0x2204831: call   1f72cf0 <GameCore::Definition::NodeDefinition::SetDescription(char const*)@plt>
    0x2204836: mov    rax,QWORD PTR [r14]
    0x2204839: mov    esi,0x2
    0x220483e: mov    rdi,r14
    0x2204841: call   QWORD PTR [rax+0xf8]
    0x2204847: mov    rdi,rbx
    0x220484a: mov    esi,eax
    0x220484c: call   1fad9f0 <GameCore::Definition::NodeDefinition::SetNodeId(int)@plt>
    0x2204851: mov    rax,QWORD PTR [r14]
    0x2204854: mov    esi,0x3
    0x2204859: mov    rdi,r14
    0x220485c: call   QWORD PTR [rax+0xe8]
    0x2204862: mov    rdi,rbx
    0x2204865: mov    rsi,rax
    0x2204868: call   1e66650 <GameCore::Definition::NodeDefinition::SetNodeType(char const*)@plt>
    0x220486d: mov    rax,QWORD PTR [r14]
    0x2204870: mov    esi,0x4
    0x2204875: mov    rdi,r14
    0x2204878: call   QWORD PTR [rax+0xf8]
    0x220487e: mov    rdi,rbx
    0x2204881: mov    esi,eax
    0x2204883: call   1f58d20 <GameCore::Definition::NodeDefinition::SetShapeId(int)@plt>
    0x2204888: mov    rax,rbx
    0x220488b: add    rsp,0x8
    0x220488f: pop    rbx
    0x2204890: pop    r14
    0x2204892: ret
    0x2204893: mov    r14,rax
    0x2204896: mov    rdi,rbx
    0x2204899: call   1e79f60 <operator delete(void*)@plt>
    0x220489e: mov    rdi,r14
    0x22048a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22047d0";
}
// XP2 pending 0x22048b0
const char * GameCore::Definition::NodeDefinitionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22048b0: lea    rax,[rip+0xc3a2a3]        # 2e3eb5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8f3a>
    0x22048b7: ret
    */
    throw "TODO: reconstruct 0x22048b0";
}
// XP2 pending 0x22048c0
const char * GameCore::Definition::NodeDefinitionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22048c0: lea    rax,[rip+0xc3a2b8]        # 2e3eb7f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8f5f>
    0x22048c7: ret
    */
    throw "TODO: reconstruct 0x22048c0";
}
#endif // XP2 scaffold
