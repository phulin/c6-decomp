
#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCost
// XP2 pending 0x2243590
GameCore::Definition::Project_ResourceCost::Project_ResourceCost() {
    /* XP2 assembly
    0x2243590: push   r15
    0x2243592: push   r14
    0x2243594: push   rbx
    0x2243595: mov    rbx,rdi
    0x2243598: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224359d: mov    rax,QWORD PTR [rip+0x18c9dc4]        # 3b0d368 <vtable for GameCore::Definition::Project_ResourceCost+0xe6a40>
    0x22435a4: add    rax,0x10
    0x22435a8: mov    QWORD PTR [rbx],rax
    0x22435ab: lea    r14,[rbx+0x20]
    0x22435af: mov    rdi,r14
    0x22435b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22435b7: lea    rdi,[rbx+0x28]
    0x22435bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22435c0: pop    rbx
    0x22435c1: pop    r14
    0x22435c3: pop    r15
    0x22435c5: ret
    0x22435c6: mov    r15,rax
    0x22435c9: mov    rdi,r14
    0x22435cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22435d1: jmp    22435d6
    0x22435d3: mov    r15,rax
    0x22435d6: mov    rdi,rbx
    0x22435d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22435de: mov    rdi,r15
    0x22435e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243590";
}
// XP2 pending 0x227edb0
GameCore::Definition::Project_ResourceCost::~Project_ResourceCost() {
    /* XP2 assembly
    0x227edb0: push   rbx
    0x227edb1: mov    rbx,rdi
    0x227edb4: mov    rax,QWORD PTR [rip+0x188e5ad]        # 3b0d368 <vtable for GameCore::Definition::Project_ResourceCost+0xe6a40>
    0x227edbb: add    rax,0x10
    0x227edbf: mov    QWORD PTR [rbx],rax
    0x227edc2: lea    rdi,[rbx+0x28]
    0x227edc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227edcb: lea    rdi,[rbx+0x20]
    0x227edcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227edd4: mov    rdi,rbx
    0x227edd7: pop    rbx
    0x227edd8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227edb0";
}
// XP2 pending 0x227ede0
GameCore::Definition::Project_ResourceCost::~Project_ResourceCost() {
    /* XP2 assembly
    0x227ede0: push   rbx
    0x227ede1: mov    rbx,rdi
    0x227ede4: call   1e5aed0 <GameCore::Definition::Project_ResourceCost::~Project_ResourceCost()@plt>
    0x227ede9: mov    rdi,rbx
    0x227edec: pop    rbx
    0x227eded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ede0";
}
// XP2 pending 0x229b990
int32 GameCore::Definition::Project_ResourceCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229b990: mov    eax,DWORD PTR [rdi+0x10]
    0x229b993: ret
    */
    throw "TODO: reconstruct 0x229b990";
}
// XP2 pending 0x22435f0
void GameCore::Definition::Project_ResourceCost::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22435f0: mov    DWORD PTR [rdi+0x10],esi
    0x22435f3: ret
    */
    throw "TODO: reconstruct 0x22435f0";
}
// XP2 pending 0x22f2770
void GameCore::Definition::Project_ResourceCost::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f2770: mov    DWORD PTR [rdi+0x14],esi
    0x22f2773: ret
    */
    throw "TODO: reconstruct 0x22f2770";
}
// XP2 pending 0x2206dc0
void GameCore::Definition::Project_ResourceCost::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206dc0: add    rdi,0x20
    0x2206dc4: test   rsi,rsi
    0x2206dc7: je     2206dce
    0x2206dc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206dce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2206dc0";
}
// XP2 pending 0x2206de0
void GameCore::Definition::Project_ResourceCost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2206de0: add    rdi,0x28
    0x2206de4: test   rsi,rsi
    0x2206de7: je     2206dee
    0x2206de9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206dee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2206de0";
}
// XP2 pending 0x2243600
void GameCore::Definition::Project_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    /* XP2 assembly
    0x2243600: mov    DWORD PTR [rdi+0x18],esi
    0x2243603: ret
    */
    throw "TODO: reconstruct 0x2243600";
}
// XP2 pending 0x229b9b0
void GameCore::Definition::Project_ResourceCost::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b9b0: mov    QWORD PTR [rdi+0x30],rsi
    0x229b9b4: ret
    */
    throw "TODO: reconstruct 0x229b9b0";
}
// XP2 pending 0x229b9e0
void GameCore::Definition::Project_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x229b9e0: mov    QWORD PTR [rdi+0x38],rsi
    0x229b9e4: ret
    */
    throw "TODO: reconstruct 0x229b9e0";
}
// XP2 pending 0x231d610
void GameCore::Definition::Project_ResourceCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d610: ret
    */
    throw "TODO: reconstruct 0x231d610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCostCollectionBuilder
// XP2 pending 0x2206e00
GameCore::Definition::Project_ResourceCost * GameCore::Definition::Project_ResourceCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206e00: push   r14
    0x2206e02: push   rbx
    0x2206e03: push   rax
    0x2206e04: mov    r14,rdi
    0x2206e07: mov    edi,0x40
    0x2206e0c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206e11: mov    rbx,rax
    0x2206e14: xorps  xmm0,xmm0
    0x2206e17: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2206e1b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2206e1f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206e23: movaps XMMWORD PTR [rbx],xmm0
    0x2206e26: mov    rdi,rbx
    0x2206e29: call   1e4cb50 <GameCore::Definition::Project_ResourceCost::Project_ResourceCost()@plt>
    0x2206e2e: mov    rax,QWORD PTR [r14]
    0x2206e31: xor    esi,esi
    0x2206e33: mov    rdi,r14
    0x2206e36: call   QWORD PTR [rax+0xf8]
    0x2206e3c: mov    rdi,rbx
    0x2206e3f: mov    esi,eax
    0x2206e41: call   1f8a330 <GameCore::Definition::Project_ResourceCost::SetDatabaseRowId(int)@plt>
    0x2206e46: mov    rax,QWORD PTR [r14]
    0x2206e49: mov    esi,0x1
    0x2206e4e: mov    rdi,r14
    0x2206e51: call   QWORD PTR [rax+0xe8]
    0x2206e57: mov    rdi,rbx
    0x2206e5a: mov    rsi,rax
    0x2206e5d: call   1f7aab0 <GameCore::Definition::Project_ResourceCost::SetProjectType(char const*)@plt>
    0x2206e62: mov    rax,QWORD PTR [r14]
    0x2206e65: mov    esi,0x2
    0x2206e6a: mov    rdi,r14
    0x2206e6d: call   QWORD PTR [rax+0xe8]
    0x2206e73: mov    rdi,rbx
    0x2206e76: mov    rsi,rax
    0x2206e79: call   1f739d0 <GameCore::Definition::Project_ResourceCost::SetResourceType(char const*)@plt>
    0x2206e7e: mov    rax,QWORD PTR [r14]
    0x2206e81: mov    esi,0x3
    0x2206e86: mov    rdi,r14
    0x2206e89: call   QWORD PTR [rax+0xf8]
    0x2206e8f: mov    rdi,rbx
    0x2206e92: mov    esi,eax
    0x2206e94: call   1e71b20 <GameCore::Definition::Project_ResourceCost::SetStartProductionCost(int)@plt>
    0x2206e99: mov    rax,rbx
    0x2206e9c: add    rsp,0x8
    0x2206ea0: pop    rbx
    0x2206ea1: pop    r14
    0x2206ea3: ret
    0x2206ea4: mov    r14,rax
    0x2206ea7: mov    rdi,rbx
    0x2206eaa: call   1e79f60 <operator delete(void*)@plt>
    0x2206eaf: mov    rdi,r14
    0x2206eb2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206e00";
}
// XP2 pending 0x2206ec0
const char * GameCore::Definition::Project_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206ec0: lea    rax,[rip+0xc38619]        # 2e3f4e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x98c0>
    0x2206ec7: ret
    */
    throw "TODO: reconstruct 0x2206ec0";
}
// XP2 pending 0x2206ed0
const char * GameCore::Definition::Project_ResourceCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206ed0: lea    rax,[rip+0xc38634]        # 2e3f50b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x98eb>
    0x2206ed7: ret
    */
    throw "TODO: reconstruct 0x2206ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder
// XP2 pending 0x229b960
const char * GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b960: lea    rax,[rip+0xbb7672]        # 2e52fd9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d3b9>
    0x229b967: ret
    */
    throw "TODO: reconstruct 0x229b960";
}
// XP2 pending 0x229b9a0
void GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b9a0: jmp    1f0de80 <GameCore::Definition::Project_ResourceCost::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    throw "TODO: reconstruct 0x229b9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder
// XP2 pending 0x229b9c0
const char * GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b9c0: lea    rax,[rip+0xbb76b1]        # 2e53078 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d458>
    0x229b9c7: ret
    */
    throw "TODO: reconstruct 0x229b9c0";
}
// XP2 pending 0x229b9d0
void GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x229b9d0: jmp    1edd0a0 <GameCore::Definition::Project_ResourceCost::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x229b9d0";
}
#endif // XP2 scaffold
