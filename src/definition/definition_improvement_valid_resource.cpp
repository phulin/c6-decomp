
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResource
// XP2 pending 0x223ce80
GameCore::Definition::Improvement_ValidResource::Improvement_ValidResource() {
    /* XP2 assembly
    0x223ce80: push   r15
    0x223ce82: push   r14
    0x223ce84: push   rbx
    0x223ce85: mov    rbx,rdi
    0x223ce88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ce8d: mov    rax,QWORD PTR [rip+0x18d4294]        # 3b11128 <vtable for GameCore::Definition::Improvement_ValidResource+0xeb4c0>
    0x223ce94: add    rax,0x10
    0x223ce98: mov    QWORD PTR [rbx],rax
    0x223ce9b: lea    r14,[rbx+0x18]
    0x223ce9f: mov    rdi,r14
    0x223cea2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cea7: lea    rdi,[rbx+0x20]
    0x223ceab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ceb0: pop    rbx
    0x223ceb1: pop    r14
    0x223ceb3: pop    r15
    0x223ceb5: ret
    0x223ceb6: mov    r15,rax
    0x223ceb9: mov    rdi,r14
    0x223cebc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cec1: jmp    223cec6
    0x223cec3: mov    r15,rax
    0x223cec6: mov    rdi,rbx
    0x223cec9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223cece: mov    rdi,r15
    0x223ced1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ce80";
}
// XP2 pending 0x227d920
GameCore::Definition::Improvement_ValidResource::~Improvement_ValidResource() {
    /* XP2 assembly
    0x227d920: push   rbx
    0x227d921: mov    rbx,rdi
    0x227d924: mov    rax,QWORD PTR [rip+0x18937fd]        # 3b11128 <vtable for GameCore::Definition::Improvement_ValidResource+0xeb4c0>
    0x227d92b: add    rax,0x10
    0x227d92f: mov    QWORD PTR [rbx],rax
    0x227d932: lea    rdi,[rbx+0x20]
    0x227d936: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d93b: lea    rdi,[rbx+0x18]
    0x227d93f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d944: mov    rdi,rbx
    0x227d947: pop    rbx
    0x227d948: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d920";
}
// XP2 pending 0x227d950
GameCore::Definition::Improvement_ValidResource::~Improvement_ValidResource() {
    /* XP2 assembly
    0x227d950: push   rbx
    0x227d951: mov    rbx,rdi
    0x227d954: call   1eccae0 <GameCore::Definition::Improvement_ValidResource::~Improvement_ValidResource()@plt>
    0x227d959: mov    rdi,rbx
    0x227d95c: pop    rbx
    0x227d95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d950";
}
// XP2 pending 0x2298320
int32 GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2298320: mov    eax,DWORD PTR [rdi+0x10]
    0x2298323: ret
    */
    throw "TODO: reconstruct 0x2298320";
}
// XP2 pending 0x223cee0
void GameCore::Definition::Improvement_ValidResource::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223cee0: mov    DWORD PTR [rdi+0x10],esi
    0x223cee3: ret
    */
    throw "TODO: reconstruct 0x223cee0";
}
// XP2 pending 0x22e05f0
void GameCore::Definition::Improvement_ValidResource::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e05f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e05f3: ret
    */
    throw "TODO: reconstruct 0x22e05f0";
}
// XP2 pending 0x2200b40
void GameCore::Definition::Improvement_ValidResource::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200b40: add    rdi,0x18
    0x2200b44: test   rsi,rsi
    0x2200b47: je     2200b4e
    0x2200b49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200b4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200b40";
}
// XP2 pending 0x223cef0
void GameCore::Definition::Improvement_ValidResource::SetIsMustRemoveFeature(bool mustRemoveFeature) {
    /* XP2 assembly
    0x223cef0: mov    al,BYTE PTR [rdi+0x28]
    0x223cef3: and    al,0xfe
    0x223cef5: or     al,sil
    0x223cef8: mov    BYTE PTR [rdi+0x28],al
    0x223cefb: ret
    */
    throw "TODO: reconstruct 0x223cef0";
}
// XP2 pending 0x2200b60
void GameCore::Definition::Improvement_ValidResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2200b60: add    rdi,0x20
    0x2200b64: test   rsi,rsi
    0x2200b67: je     2200b6e
    0x2200b69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200b6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2200b60";
}
// XP2 pending 0x2298e90
void GameCore::Definition::Improvement_ValidResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298e90: mov    QWORD PTR [rdi+0x30],rsi
    0x2298e94: ret
    */
    throw "TODO: reconstruct 0x2298e90";
}
// XP2 pending 0x2298ec0
void GameCore::Definition::Improvement_ValidResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2298ec0: mov    QWORD PTR [rdi+0x38],rsi
    0x2298ec4: ret
    */
    throw "TODO: reconstruct 0x2298ec0";
}
// XP2 pending 0x231cb70
void GameCore::Definition::Improvement_ValidResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb70: ret
    */
    throw "TODO: reconstruct 0x231cb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResourceCollectionBuilder
// XP2 pending 0x2200b80
GameCore::Definition::Improvement_ValidResource * GameCore::Definition::Improvement_ValidResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200b80: push   r14
    0x2200b82: push   rbx
    0x2200b83: push   rax
    0x2200b84: mov    r14,rdi
    0x2200b87: mov    edi,0x40
    0x2200b8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200b91: mov    rbx,rax
    0x2200b94: xorps  xmm0,xmm0
    0x2200b97: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2200b9b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2200b9f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2200ba3: movaps XMMWORD PTR [rbx],xmm0
    0x2200ba6: mov    rdi,rbx
    0x2200ba9: call   1e9b820 <GameCore::Definition::Improvement_ValidResource::Improvement_ValidResource()@plt>
    0x2200bae: mov    rax,QWORD PTR [r14]
    0x2200bb1: xor    esi,esi
    0x2200bb3: mov    rdi,r14
    0x2200bb6: call   QWORD PTR [rax+0xf8]
    0x2200bbc: mov    rdi,rbx
    0x2200bbf: mov    esi,eax
    0x2200bc1: call   1ea9ae0 <GameCore::Definition::Improvement_ValidResource::SetDatabaseRowId(int)@plt>
    0x2200bc6: mov    rax,QWORD PTR [r14]
    0x2200bc9: mov    esi,0x1
    0x2200bce: mov    rdi,r14
    0x2200bd1: call   QWORD PTR [rax+0xe8]
    0x2200bd7: mov    rdi,rbx
    0x2200bda: mov    rsi,rax
    0x2200bdd: call   1e2b850 <GameCore::Definition::Improvement_ValidResource::SetImprovementType(char const*)@plt>
    0x2200be2: mov    rax,QWORD PTR [r14]
    0x2200be5: mov    esi,0x2
    0x2200bea: mov    rdi,r14
    0x2200bed: call   QWORD PTR [rax+0xf0]
    0x2200bf3: movzx  esi,al
    0x2200bf6: mov    rdi,rbx
    0x2200bf9: call   1f90ab0 <GameCore::Definition::Improvement_ValidResource::SetIsMustRemoveFeature(bool)@plt>
    0x2200bfe: mov    rax,QWORD PTR [r14]
    0x2200c01: mov    esi,0x3
    0x2200c06: mov    rdi,r14
    0x2200c09: call   QWORD PTR [rax+0xe8]
    0x2200c0f: mov    rdi,rbx
    0x2200c12: mov    rsi,rax
    0x2200c15: call   1f07240 <GameCore::Definition::Improvement_ValidResource::SetResourceType(char const*)@plt>
    0x2200c1a: mov    rax,rbx
    0x2200c1d: add    rsp,0x8
    0x2200c21: pop    rbx
    0x2200c22: pop    r14
    0x2200c24: ret
    0x2200c25: mov    r14,rax
    0x2200c28: mov    rdi,rbx
    0x2200c2b: call   1e79f60 <operator delete(void*)@plt>
    0x2200c30: mov    rdi,r14
    0x2200c33: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200b80";
}
// XP2 pending 0x2200c40
const char * GameCore::Definition::Improvement_ValidResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200c40: lea    rax,[rip+0xc3c9e6]        # 2e3d62d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7a0d>
    0x2200c47: ret
    */
    throw "TODO: reconstruct 0x2200c40";
}
// XP2 pending 0x2200c50
const char * GameCore::Definition::Improvement_ValidResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200c50: lea    rax,[rip+0xc3ca06]        # 2e3d65d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7a3d>
    0x2200c57: ret
    */
    throw "TODO: reconstruct 0x2200c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder
// XP2 pending 0x2298e50
const char * GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298e50: lea    rax,[rip+0xbb7597]        # 2e503ee <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a7ce>
    0x2298e57: ret
    */
    throw "TODO: reconstruct 0x2298e50";
}
// XP2 pending 0x2298e80
void GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298e80: jmp    1ee29f0 <GameCore::Definition::Improvement_ValidResource::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2298e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder
// XP2 pending 0x2298ea0
const char * GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298ea0: lea    rax,[rip+0xbb75f7]        # 2e5049e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a87e>
    0x2298ea7: ret
    */
    throw "TODO: reconstruct 0x2298ea0";
}
// XP2 pending 0x2298eb0
void GameCore::Definition::Improvement_ValidResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2298eb0: jmp    1e5fa60 <GameCore::Definition::Improvement_ValidResource::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2298eb0";
}
#endif // XP2 scaffold
