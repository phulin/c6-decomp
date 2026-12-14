
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Condition
// XP2 pending 0x226c4b0
GameCore::Definition::Resource_Condition::Resource_Condition() {
    /* XP2 assembly
    0x226c4b0: push   r14
    0x226c4b2: push   rbx
    0x226c4b3: push   rax
    0x226c4b4: mov    rbx,rdi
    0x226c4b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c4bc: mov    rax,QWORD PTR [rip+0x189ba1d]        # 3b07ee0 <vtable for GameCore::Definition::Resource_Condition+0xe0d78>
    0x226c4c3: add    rax,0x10
    0x226c4c7: mov    QWORD PTR [rbx],rax
    0x226c4ca: lea    rdi,[rbx+0x20]
    0x226c4ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c4d3: add    rsp,0x8
    0x226c4d7: pop    rbx
    0x226c4d8: pop    r14
    0x226c4da: ret
    0x226c4db: mov    r14,rax
    0x226c4de: mov    rdi,rbx
    0x226c4e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c4e6: mov    rdi,r14
    0x226c4e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226c4b0";
}
// XP2 pending 0x227fd80
GameCore::Definition::Resource_Condition::~Resource_Condition() {
    /* XP2 assembly
    0x227fd80: push   rbx
    0x227fd81: mov    rbx,rdi
    0x227fd84: mov    rax,QWORD PTR [rip+0x1888155]        # 3b07ee0 <vtable for GameCore::Definition::Resource_Condition+0xe0d78>
    0x227fd8b: add    rax,0x10
    0x227fd8f: mov    QWORD PTR [rbx],rax
    0x227fd92: lea    rdi,[rbx+0x20]
    0x227fd96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fd9b: mov    rdi,rbx
    0x227fd9e: pop    rbx
    0x227fd9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227fd80";
}
// XP2 pending 0x227fdb0
GameCore::Definition::Resource_Condition::~Resource_Condition() {
    /* XP2 assembly
    0x227fdb0: push   rbx
    0x227fdb1: mov    rbx,rdi
    0x227fdb4: call   1ecf730 <GameCore::Definition::Resource_Condition::~Resource_Condition()@plt>
    0x227fdb9: mov    rdi,rbx
    0x227fdbc: pop    rbx
    0x227fdbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fdb0";
}
// XP2 pending 0x2320480
int32 GameCore::Definition::Resource_Condition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320480: mov    eax,DWORD PTR [rdi+0x10]
    0x2320483: ret
    */
    throw "TODO: reconstruct 0x2320480";
}
// XP2 pending 0x226c4f0
void GameCore::Definition::Resource_Condition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226c4f0: mov    DWORD PTR [rdi+0x10],esi
    0x226c4f3: ret
    */
    throw "TODO: reconstruct 0x226c4f0";
}
// XP2 pending 0x22fd4c0
void GameCore::Definition::Resource_Condition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fd4c0: mov    DWORD PTR [rdi+0x14],esi
    0x22fd4c3: ret
    */
    throw "TODO: reconstruct 0x22fd4c0";
}
// XP2 pending 0x22fd9f0
uint32 GameCore::Definition::Resource_Condition::GetTypeHash() const {
    /* XP2 assembly
    0x22fd9f0: mov    eax,DWORD PTR [rdi+0x18]
    0x22fd9f3: ret
    */
    throw "TODO: reconstruct 0x22fd9f0";
}
// XP2 pending 0x231de00
const char * GameCore::Definition::Resource_Condition::GetTypeName() const {
    /* XP2 assembly
    0x231de00: add    rdi,0x20
    0x231de04: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231de00";
}
// XP2 pending 0x2215980
void GameCore::Definition::Resource_Condition::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2215980: push   r14
    0x2215982: push   rbx
    0x2215983: push   rax
    0x2215984: mov    rbx,rsi
    0x2215987: mov    r14,rdi
    0x221598a: lea    rdi,[r14+0x20]
    0x221598e: test   rbx,rbx
    0x2215991: je     22159a5
    0x2215993: mov    rsi,rbx
    0x2215996: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221599b: mov    rdi,rbx
    0x221599e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22159a3: jmp    22159ac
    0x22159a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22159aa: xor    eax,eax
    0x22159ac: mov    DWORD PTR [r14+0x18],eax
    0x22159b0: add    rsp,0x8
    0x22159b4: pop    rbx
    0x22159b5: pop    r14
    0x22159b7: ret
    */
    throw "TODO: reconstruct 0x2215980";
}
// XP2 pending 0x226c500
void GameCore::Definition::Resource_Condition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x226c500: mov    al,BYTE PTR [rdi+0x28]
    0x226c503: and    al,0xfe
    0x226c505: or     al,sil
    0x226c508: mov    BYTE PTR [rdi+0x28],al
    0x226c50b: ret
    */
    throw "TODO: reconstruct 0x226c500";
}
// XP2 pending 0x23204a0
void GameCore::Definition::Resource_Condition::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23204a0: mov    QWORD PTR [rdi+0x30],rsi
    0x23204a4: ret
    */
    throw "TODO: reconstruct 0x23204a0";
}
// XP2 pending 0x231ddd0
void GameCore::Definition::Resource_Condition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ddd0: push   r14
    0x231ddd2: push   rbx
    0x231ddd3: push   rax
    0x231ddd4: mov    r14,rsi
    0x231ddd7: mov    rbx,rdi
    0x231ddda: call   1ee9c80 <GameCore::Definition::Resource_Condition::GetTypeName() const@plt>
    0x231dddf: mov    rdi,rbx
    0x231dde2: mov    rsi,r14
    0x231dde5: mov    rdx,rax
    0x231dde8: add    rsp,0x8
    0x231ddec: pop    rbx
    0x231dded: pop    r14
    0x231ddef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ddd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConditionCollectionBuilder
// XP2 pending 0x22159c0
GameCore::Definition::Resource_Condition * GameCore::Definition::Resource_ConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22159c0: push   r14
    0x22159c2: push   rbx
    0x22159c3: push   rax
    0x22159c4: mov    r14,rdi
    0x22159c7: mov    edi,0x38
    0x22159cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22159d1: mov    rbx,rax
    0x22159d4: xorps  xmm0,xmm0
    0x22159d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22159db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22159df: movaps XMMWORD PTR [rbx],xmm0
    0x22159e2: mov    QWORD PTR [rbx+0x30],0x0
    0x22159ea: mov    rdi,rbx
    0x22159ed: call   1f96b90 <GameCore::Definition::Resource_Condition::Resource_Condition()@plt>
    0x22159f2: mov    rax,QWORD PTR [r14]
    0x22159f5: xor    esi,esi
    0x22159f7: mov    rdi,r14
    0x22159fa: call   QWORD PTR [rax+0xf8]
    0x2215a00: mov    rdi,rbx
    0x2215a03: mov    esi,eax
    0x2215a05: call   1e8d7a0 <GameCore::Definition::Resource_Condition::SetDatabaseRowId(int)@plt>
    0x2215a0a: mov    rax,QWORD PTR [r14]
    0x2215a0d: mov    esi,0x1
    0x2215a12: mov    rdi,r14
    0x2215a15: call   QWORD PTR [rax+0xe8]
    0x2215a1b: mov    rdi,rbx
    0x2215a1e: mov    rsi,rax
    0x2215a21: call   1e808b0 <GameCore::Definition::Resource_Condition::SetResourceType(char const*)@plt>
    0x2215a26: mov    rax,QWORD PTR [r14]
    0x2215a29: mov    esi,0x2
    0x2215a2e: mov    rdi,r14
    0x2215a31: call   QWORD PTR [rax+0xf0]
    0x2215a37: movzx  esi,al
    0x2215a3a: mov    rdi,rbx
    0x2215a3d: call   1f9f650 <GameCore::Definition::Resource_Condition::SetIsUnlocksFromEffect(bool)@plt>
    0x2215a42: mov    rax,rbx
    0x2215a45: add    rsp,0x8
    0x2215a49: pop    rbx
    0x2215a4a: pop    r14
    0x2215a4c: ret
    0x2215a4d: mov    r14,rax
    0x2215a50: mov    rdi,rbx
    0x2215a53: call   1e79f60 <operator delete(void*)@plt>
    0x2215a58: mov    rdi,r14
    0x2215a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22159c0";
}
// XP2 pending 0x2215a60
const char * GameCore::Definition::Resource_ConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215a60: lea    rax,[rip+0xc2afab]        # 2e40a12 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xadf2>
    0x2215a67: ret
    */
    throw "TODO: reconstruct 0x2215a60";
}
// XP2 pending 0x2215a70
const char * GameCore::Definition::Resource_ConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215a70: lea    rax,[rip+0xc2afc4]        # 2e40a3b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xae1b>
    0x2215a77: ret
    */
    throw "TODO: reconstruct 0x2215a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder
// XP2 pending 0x2320470
const char * GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320470: lea    rax,[rip+0xb34472]        # 2e548e9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ecc9>
    0x2320477: ret
    */
    throw "TODO: reconstruct 0x2320470";
}
// XP2 pending 0x2320490
void GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2320490: jmp    1eeefe0 <GameCore::Definition::Resource_Condition::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2320490";
}
#endif // XP2 scaffold
