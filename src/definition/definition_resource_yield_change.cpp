
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_YieldChange
// XP2 pending 0x226cf90
GameCore::Definition::Resource_YieldChange::Resource_YieldChange() {
    /* XP2 assembly
    0x226cf90: push   r15
    0x226cf92: push   r14
    0x226cf94: push   rbx
    0x226cf95: mov    rbx,rdi
    0x226cf98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cf9d: mov    rax,QWORD PTR [rip+0x189c28c]        # 3b09230 <vtable for GameCore::Definition::Resource_YieldChange+0xe1ec8>
    0x226cfa4: add    rax,0x10
    0x226cfa8: mov    QWORD PTR [rbx],rax
    0x226cfab: lea    r14,[rbx+0x20]
    0x226cfaf: mov    rdi,r14
    0x226cfb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cfb7: lea    rdi,[rbx+0x28]
    0x226cfbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cfc0: pop    rbx
    0x226cfc1: pop    r14
    0x226cfc3: pop    r15
    0x226cfc5: ret
    0x226cfc6: mov    r15,rax
    0x226cfc9: mov    rdi,r14
    0x226cfcc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226cfd1: jmp    226cfd6
    0x226cfd3: mov    r15,rax
    0x226cfd6: mov    rdi,rbx
    0x226cfd9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226cfde: mov    rdi,r15
    0x226cfe1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226cf90";
}
// XP2 pending 0x227ff80
GameCore::Definition::Resource_YieldChange::~Resource_YieldChange() {
    /* XP2 assembly
    0x227ff80: push   rbx
    0x227ff81: mov    rbx,rdi
    0x227ff84: mov    rax,QWORD PTR [rip+0x18892a5]        # 3b09230 <vtable for GameCore::Definition::Resource_YieldChange+0xe1ec8>
    0x227ff8b: add    rax,0x10
    0x227ff8f: mov    QWORD PTR [rbx],rax
    0x227ff92: lea    rdi,[rbx+0x28]
    0x227ff96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff9b: lea    rdi,[rbx+0x20]
    0x227ff9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ffa4: mov    rdi,rbx
    0x227ffa7: pop    rbx
    0x227ffa8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ff80";
}
// XP2 pending 0x227ffb0
GameCore::Definition::Resource_YieldChange::~Resource_YieldChange() {
    /* XP2 assembly
    0x227ffb0: push   rbx
    0x227ffb1: mov    rbx,rdi
    0x227ffb4: call   1e019b0 <GameCore::Definition::Resource_YieldChange::~Resource_YieldChange()@plt>
    0x227ffb9: mov    rdi,rbx
    0x227ffbc: pop    rbx
    0x227ffbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ffb0";
}
// XP2 pending 0x2320190
int32 GameCore::Definition::Resource_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320190: mov    eax,DWORD PTR [rdi+0x10]
    0x2320193: ret
    */
    throw "TODO: reconstruct 0x2320190";
}
// XP2 pending 0x226cff0
void GameCore::Definition::Resource_YieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226cff0: mov    DWORD PTR [rdi+0x10],esi
    0x226cff3: ret
    */
    throw "TODO: reconstruct 0x226cff0";
}
// XP2 pending 0x22ff6f0
void GameCore::Definition::Resource_YieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ff6f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ff6f3: ret
    */
    throw "TODO: reconstruct 0x22ff6f0";
}
// XP2 pending 0x2216720
void GameCore::Definition::Resource_YieldChange::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216720: add    rdi,0x20
    0x2216724: test   rsi,rsi
    0x2216727: je     221672e
    0x2216729: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221672e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216720";
}
// XP2 pending 0x226d000
void GameCore::Definition::Resource_YieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x226d000: mov    DWORD PTR [rdi+0x18],esi
    0x226d003: ret
    */
    throw "TODO: reconstruct 0x226d000";
}
// XP2 pending 0x2216740
void GameCore::Definition::Resource_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2216740: add    rdi,0x28
    0x2216744: test   rsi,rsi
    0x2216747: je     221674e
    0x2216749: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221674e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2216740";
}
// XP2 pending 0x23205d0
void GameCore::Definition::Resource_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23205d0: mov    QWORD PTR [rdi+0x30],rsi
    0x23205d4: ret
    */
    throw "TODO: reconstruct 0x23205d0";
}
// XP2 pending 0x231dfb0
void GameCore::Definition::Resource_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dfb0: ret
    */
    throw "TODO: reconstruct 0x231dfb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_YieldChangeCollectionBuilder
// XP2 pending 0x2216760
GameCore::Definition::Resource_YieldChange * GameCore::Definition::Resource_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216760: push   r14
    0x2216762: push   rbx
    0x2216763: push   rax
    0x2216764: mov    r14,rdi
    0x2216767: mov    edi,0x38
    0x221676c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216771: mov    rbx,rax
    0x2216774: xorps  xmm0,xmm0
    0x2216777: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221677b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221677f: movaps XMMWORD PTR [rbx],xmm0
    0x2216782: mov    QWORD PTR [rbx+0x30],0x0
    0x221678a: mov    rdi,rbx
    0x221678d: call   1e02160 <GameCore::Definition::Resource_YieldChange::Resource_YieldChange()@plt>
    0x2216792: mov    rax,QWORD PTR [r14]
    0x2216795: xor    esi,esi
    0x2216797: mov    rdi,r14
    0x221679a: call   QWORD PTR [rax+0xf8]
    0x22167a0: mov    rdi,rbx
    0x22167a3: mov    esi,eax
    0x22167a5: call   1e544d0 <GameCore::Definition::Resource_YieldChange::SetDatabaseRowId(int)@plt>
    0x22167aa: mov    rax,QWORD PTR [r14]
    0x22167ad: mov    esi,0x1
    0x22167b2: mov    rdi,r14
    0x22167b5: call   QWORD PTR [rax+0xe8]
    0x22167bb: mov    rdi,rbx
    0x22167be: mov    rsi,rax
    0x22167c1: call   1f36d70 <GameCore::Definition::Resource_YieldChange::SetResourceType(char const*)@plt>
    0x22167c6: mov    rax,QWORD PTR [r14]
    0x22167c9: mov    esi,0x2
    0x22167ce: mov    rdi,r14
    0x22167d1: call   QWORD PTR [rax+0xf8]
    0x22167d7: mov    rdi,rbx
    0x22167da: mov    esi,eax
    0x22167dc: call   1f0c670 <GameCore::Definition::Resource_YieldChange::SetYieldChange(int)@plt>
    0x22167e1: mov    rax,QWORD PTR [r14]
    0x22167e4: mov    esi,0x3
    0x22167e9: mov    rdi,r14
    0x22167ec: call   QWORD PTR [rax+0xe8]
    0x22167f2: mov    rdi,rbx
    0x22167f5: mov    rsi,rax
    0x22167f8: call   1eb6910 <GameCore::Definition::Resource_YieldChange::SetYieldType(char const*)@plt>
    0x22167fd: mov    rax,rbx
    0x2216800: add    rsp,0x8
    0x2216804: pop    rbx
    0x2216805: pop    r14
    0x2216807: ret
    0x2216808: mov    r14,rax
    0x221680b: mov    rdi,rbx
    0x221680e: call   1e79f60 <operator delete(void*)@plt>
    0x2216813: mov    rdi,r14
    0x2216816: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216760";
}
// XP2 pending 0x2216820
const char * GameCore::Definition::Resource_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216820: lea    rax,[rip+0xc2a6a9]        # 2e40ed0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb2b0>
    0x2216827: ret
    */
    throw "TODO: reconstruct 0x2216820";
}
// XP2 pending 0x2216830
const char * GameCore::Definition::Resource_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216830: lea    rax,[rip+0xc2a6c4]        # 2e40efb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb2db>
    0x2216837: ret
    */
    throw "TODO: reconstruct 0x2216830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x23205b0
const char * GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23205b0: lea    rax,[rip+0xb346ec]        # 2e54ca3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f083>
    0x23205b7: ret
    */
    throw "TODO: reconstruct 0x23205b0";
}
// XP2 pending 0x23205c0
void GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_YieldChange * resource_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23205c0: jmp    1f3e800 <GameCore::Definition::Resource_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x23205c0";
}
#endif // XP2 scaffold
