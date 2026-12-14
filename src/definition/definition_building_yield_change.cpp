
#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChange
// XP2 pending 0x2227ca0
GameCore::Definition::Building_YieldChange::Building_YieldChange() {
    /* XP2 assembly
    0x2227ca0: push   r15
    0x2227ca2: push   r14
    0x2227ca4: push   rbx
    0x2227ca5: mov    rbx,rdi
    0x2227ca8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227cad: mov    rax,QWORD PTR [rip+0x18e5bcc]        # 3b0d880 <vtable for GameCore::Definition::Building_YieldChange+0xe9a98>
    0x2227cb4: add    rax,0x10
    0x2227cb8: mov    QWORD PTR [rbx],rax
    0x2227cbb: lea    r14,[rbx+0x20]
    0x2227cbf: mov    rdi,r14
    0x2227cc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227cc7: lea    rdi,[rbx+0x28]
    0x2227ccb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227cd0: pop    rbx
    0x2227cd1: pop    r14
    0x2227cd3: pop    r15
    0x2227cd5: ret
    0x2227cd6: mov    r15,rax
    0x2227cd9: mov    rdi,r14
    0x2227cdc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227ce1: jmp    2227ce6
    0x2227ce3: mov    r15,rax
    0x2227ce6: mov    rdi,rbx
    0x2227ce9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227cee: mov    rdi,r15
    0x2227cf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227ca0";
}
// XP2 pending 0x2279720
GameCore::Definition::Building_YieldChange::~Building_YieldChange() {
    /* XP2 assembly
    0x2279720: push   rbx
    0x2279721: mov    rbx,rdi
    0x2279724: mov    rax,QWORD PTR [rip+0x1894155]        # 3b0d880 <vtable for GameCore::Definition::Building_YieldChange+0xe9a98>
    0x227972b: add    rax,0x10
    0x227972f: mov    QWORD PTR [rbx],rax
    0x2279732: lea    rdi,[rbx+0x28]
    0x2279736: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227973b: lea    rdi,[rbx+0x20]
    0x227973f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279744: mov    rdi,rbx
    0x2279747: pop    rbx
    0x2279748: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279720";
}
// XP2 pending 0x2279750
GameCore::Definition::Building_YieldChange::~Building_YieldChange() {
    /* XP2 assembly
    0x2279750: push   rbx
    0x2279751: mov    rbx,rdi
    0x2279754: call   1fb33d0 <GameCore::Definition::Building_YieldChange::~Building_YieldChange()@plt>
    0x2279759: mov    rdi,rbx
    0x227975c: pop    rbx
    0x227975d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279750";
}
// XP2 pending 0x2286a30
int32 GameCore::Definition::Building_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2286a30: mov    eax,DWORD PTR [rdi+0x10]
    0x2286a33: ret
    */
    throw "TODO: reconstruct 0x2286a30";
}
// XP2 pending 0x2227d00
void GameCore::Definition::Building_YieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2227d00: mov    DWORD PTR [rdi+0x10],esi
    0x2227d03: ret
    */
    throw "TODO: reconstruct 0x2227d00";
}
// XP2 pending 0x22b3120
void GameCore::Definition::Building_YieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b3120: mov    DWORD PTR [rdi+0x14],esi
    0x22b3123: ret
    */
    throw "TODO: reconstruct 0x22b3120";
}
// XP2 pending 0x21ee650
void GameCore::Definition::Building_YieldChange::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee650: push   r14
    0x21ee652: push   rbx
    0x21ee653: push   rax
    0x21ee654: mov    rbx,rsi
    0x21ee657: mov    r14,rdi
    0x21ee65a: lea    rdi,[r14+0x20]
    0x21ee65e: test   rbx,rbx
    0x21ee661: je     21ee675
    0x21ee663: mov    rsi,rbx
    0x21ee666: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee66b: mov    rdi,rbx
    0x21ee66e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee673: jmp    21ee67c
    0x21ee675: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee67a: xor    eax,eax
    0x21ee67c: mov    DWORD PTR [r14+0x18],eax
    0x21ee680: add    rsp,0x8
    0x21ee684: pop    rbx
    0x21ee685: pop    r14
    0x21ee687: ret
    */
    throw "TODO: reconstruct 0x21ee650";
}
// XP2 pending 0x2227d10
void GameCore::Definition::Building_YieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x2227d10: mov    DWORD PTR [rdi+0x1c],esi
    0x2227d13: ret
    */
    throw "TODO: reconstruct 0x2227d10";
}
// XP2 pending 0x21ee690
void GameCore::Definition::Building_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21ee690: add    rdi,0x28
    0x21ee694: test   rsi,rsi
    0x21ee697: je     21ee69e
    0x21ee699: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee69e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee690";
}
// XP2 pending 0x2287c10
void GameCore::Definition::Building_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c10: mov    QWORD PTR [rdi+0x30],rsi
    0x2287c14: ret
    */
    throw "TODO: reconstruct 0x2287c10";
}
// XP2 pending 0x231b0c0
void GameCore::Definition::Building_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0c0: ret
    */
    throw "TODO: reconstruct 0x231b0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeCollectionBuilder
// XP2 pending 0x21ee6b0
GameCore::Definition::Building_YieldChange * GameCore::Definition::Building_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee6b0: push   r14
    0x21ee6b2: push   rbx
    0x21ee6b3: push   rax
    0x21ee6b4: mov    r14,rdi
    0x21ee6b7: mov    edi,0x38
    0x21ee6bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee6c1: mov    rbx,rax
    0x21ee6c4: xorps  xmm0,xmm0
    0x21ee6c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee6cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee6cf: movaps XMMWORD PTR [rbx],xmm0
    0x21ee6d2: mov    QWORD PTR [rbx+0x30],0x0
    0x21ee6da: mov    rdi,rbx
    0x21ee6dd: call   1f30310 <GameCore::Definition::Building_YieldChange::Building_YieldChange()@plt>
    0x21ee6e2: mov    rax,QWORD PTR [r14]
    0x21ee6e5: xor    esi,esi
    0x21ee6e7: mov    rdi,r14
    0x21ee6ea: call   QWORD PTR [rax+0xf8]
    0x21ee6f0: mov    rdi,rbx
    0x21ee6f3: mov    esi,eax
    0x21ee6f5: call   1f1f060 <GameCore::Definition::Building_YieldChange::SetDatabaseRowId(int)@plt>
    0x21ee6fa: mov    rax,QWORD PTR [r14]
    0x21ee6fd: mov    esi,0x1
    0x21ee702: mov    rdi,r14
    0x21ee705: call   QWORD PTR [rax+0xe8]
    0x21ee70b: mov    rdi,rbx
    0x21ee70e: mov    rsi,rax
    0x21ee711: call   1fa8490 <GameCore::Definition::Building_YieldChange::SetBuildingType(char const*)@plt>
    0x21ee716: mov    rax,QWORD PTR [r14]
    0x21ee719: mov    esi,0x2
    0x21ee71e: mov    rdi,r14
    0x21ee721: call   QWORD PTR [rax+0xf8]
    0x21ee727: mov    rdi,rbx
    0x21ee72a: mov    esi,eax
    0x21ee72c: call   1e6e840 <GameCore::Definition::Building_YieldChange::SetYieldChange(int)@plt>
    0x21ee731: mov    rax,QWORD PTR [r14]
    0x21ee734: mov    esi,0x3
    0x21ee739: mov    rdi,r14
    0x21ee73c: call   QWORD PTR [rax+0xe8]
    0x21ee742: mov    rdi,rbx
    0x21ee745: mov    rsi,rax
    0x21ee748: call   1e19b70 <GameCore::Definition::Building_YieldChange::SetYieldType(char const*)@plt>
    0x21ee74d: mov    rax,rbx
    0x21ee750: add    rsp,0x8
    0x21ee754: pop    rbx
    0x21ee755: pop    r14
    0x21ee757: ret
    0x21ee758: mov    r14,rax
    0x21ee75b: mov    rdi,rbx
    0x21ee75e: call   1e79f60 <operator delete(void*)@plt>
    0x21ee763: mov    rdi,r14
    0x21ee766: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee6b0";
}
// XP2 pending 0x21ee770
const char * GameCore::Definition::Building_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee770: lea    rax,[rip+0xc49370]        # 2e37ae7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ec7>
    0x21ee777: ret
    */
    throw "TODO: reconstruct 0x21ee770";
}
// XP2 pending 0x21ee780
const char * GameCore::Definition::Building_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee780: lea    rax,[rip+0xc4938b]        # 2e37b12 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ef2>
    0x21ee787: ret
    */
    throw "TODO: reconstruct 0x21ee780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x2287bd0
const char * GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287bd0: lea    rax,[rip+0xbbf9e6]        # 2e475bd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1199d>
    0x2287bd7: ret
    */
    throw "TODO: reconstruct 0x2287bd0";
}
// XP2 pending 0x2287c00
void GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChange * building_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c00: jmp    1f841f0 <GameCore::Definition::Building_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2287c00";
}
#endif // XP2 scaffold
