
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChange
// XP2 pending 0x223d630
GameCore::Definition::Improvement_YieldChange::Improvement_YieldChange() {
    /* XP2 assembly
    0x223d630: push   r15
    0x223d632: push   r14
    0x223d634: push   rbx
    0x223d635: mov    rbx,rdi
    0x223d638: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d63d: mov    rax,QWORD PTR [rip+0x18c9a9c]        # 3b070e0 <vtable for GameCore::Definition::Improvement_YieldChange+0xe13b8>
    0x223d644: add    rax,0x10
    0x223d648: mov    QWORD PTR [rbx],rax
    0x223d64b: lea    r14,[rbx+0x20]
    0x223d64f: mov    rdi,r14
    0x223d652: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d657: lea    rdi,[rbx+0x28]
    0x223d65b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d660: pop    rbx
    0x223d661: pop    r14
    0x223d663: pop    r15
    0x223d665: ret
    0x223d666: mov    r15,rax
    0x223d669: mov    rdi,r14
    0x223d66c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223d671: jmp    223d676
    0x223d673: mov    r15,rax
    0x223d676: mov    rdi,rbx
    0x223d679: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d67e: mov    rdi,r15
    0x223d681: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d630";
}
// XP2 pending 0x227da20
GameCore::Definition::Improvement_YieldChange::~Improvement_YieldChange() {
    /* XP2 assembly
    0x227da20: push   rbx
    0x227da21: mov    rbx,rdi
    0x227da24: mov    rax,QWORD PTR [rip+0x18896b5]        # 3b070e0 <vtable for GameCore::Definition::Improvement_YieldChange+0xe13b8>
    0x227da2b: add    rax,0x10
    0x227da2f: mov    QWORD PTR [rbx],rax
    0x227da32: lea    rdi,[rbx+0x28]
    0x227da36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227da3b: lea    rdi,[rbx+0x20]
    0x227da3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227da44: mov    rdi,rbx
    0x227da47: pop    rbx
    0x227da48: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227da20";
}
// XP2 pending 0x227da50
GameCore::Definition::Improvement_YieldChange::~Improvement_YieldChange() {
    /* XP2 assembly
    0x227da50: push   rbx
    0x227da51: mov    rbx,rdi
    0x227da54: call   1f7caf0 <GameCore::Definition::Improvement_YieldChange::~Improvement_YieldChange()@plt>
    0x227da59: mov    rdi,rbx
    0x227da5c: pop    rbx
    0x227da5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227da50";
}
// XP2 pending 0x22986d0
int32 GameCore::Definition::Improvement_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22986d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22986d3: ret
    */
    throw "TODO: reconstruct 0x22986d0";
}
// XP2 pending 0x223d690
void GameCore::Definition::Improvement_YieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223d690: mov    DWORD PTR [rdi+0x10],esi
    0x223d693: ret
    */
    throw "TODO: reconstruct 0x223d690";
}
// XP2 pending 0x22e1420
void GameCore::Definition::Improvement_YieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e1420: mov    DWORD PTR [rdi+0x14],esi
    0x22e1423: ret
    */
    throw "TODO: reconstruct 0x22e1420";
}
// XP2 pending 0x2201050
void GameCore::Definition::Improvement_YieldChange::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2201050: add    rdi,0x20
    0x2201054: test   rsi,rsi
    0x2201057: je     220105e
    0x2201059: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220105e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201050";
}
// XP2 pending 0x223d6a0
void GameCore::Definition::Improvement_YieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x223d6a0: mov    DWORD PTR [rdi+0x18],esi
    0x223d6a3: ret
    */
    throw "TODO: reconstruct 0x223d6a0";
}
// XP2 pending 0x2201070
void GameCore::Definition::Improvement_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2201070: add    rdi,0x28
    0x2201074: test   rsi,rsi
    0x2201077: je     220107e
    0x2201079: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220107e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201070";
}
// XP2 pending 0x2299000
void GameCore::Definition::Improvement_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2299000: mov    QWORD PTR [rdi+0x30],rsi
    0x2299004: ret
    */
    throw "TODO: reconstruct 0x2299000";
}
// XP2 pending 0x2299030
void GameCore::Definition::Improvement_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2299030: mov    QWORD PTR [rdi+0x38],rsi
    0x2299034: ret
    */
    throw "TODO: reconstruct 0x2299030";
}
// XP2 pending 0x231cbf0
void GameCore::Definition::Improvement_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cbf0: ret
    */
    throw "TODO: reconstruct 0x231cbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChangeCollectionBuilder
// XP2 pending 0x2201090
GameCore::Definition::Improvement_YieldChange * GameCore::Definition::Improvement_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201090: push   r14
    0x2201092: push   rbx
    0x2201093: push   rax
    0x2201094: mov    r14,rdi
    0x2201097: mov    edi,0x40
    0x220109c: call   1e72570 <operator new(unsigned long)@plt>
    0x22010a1: mov    rbx,rax
    0x22010a4: xorps  xmm0,xmm0
    0x22010a7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22010ab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22010af: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22010b3: movaps XMMWORD PTR [rbx],xmm0
    0x22010b6: mov    rdi,rbx
    0x22010b9: call   1ee3140 <GameCore::Definition::Improvement_YieldChange::Improvement_YieldChange()@plt>
    0x22010be: mov    rax,QWORD PTR [r14]
    0x22010c1: xor    esi,esi
    0x22010c3: mov    rdi,r14
    0x22010c6: call   QWORD PTR [rax+0xf8]
    0x22010cc: mov    rdi,rbx
    0x22010cf: mov    esi,eax
    0x22010d1: call   1f1bd00 <GameCore::Definition::Improvement_YieldChange::SetDatabaseRowId(int)@plt>
    0x22010d6: mov    rax,QWORD PTR [r14]
    0x22010d9: mov    esi,0x1
    0x22010de: mov    rdi,r14
    0x22010e1: call   QWORD PTR [rax+0xe8]
    0x22010e7: mov    rdi,rbx
    0x22010ea: mov    rsi,rax
    0x22010ed: call   1e46680 <GameCore::Definition::Improvement_YieldChange::SetImprovementType(char const*)@plt>
    0x22010f2: mov    rax,QWORD PTR [r14]
    0x22010f5: mov    esi,0x2
    0x22010fa: mov    rdi,r14
    0x22010fd: call   QWORD PTR [rax+0xf8]
    0x2201103: mov    rdi,rbx
    0x2201106: mov    esi,eax
    0x2201108: call   1f8a530 <GameCore::Definition::Improvement_YieldChange::SetYieldChange(int)@plt>
    0x220110d: mov    rax,QWORD PTR [r14]
    0x2201110: mov    esi,0x3
    0x2201115: mov    rdi,r14
    0x2201118: call   QWORD PTR [rax+0xe8]
    0x220111e: mov    rdi,rbx
    0x2201121: mov    rsi,rax
    0x2201124: call   1ebe290 <GameCore::Definition::Improvement_YieldChange::SetYieldType(char const*)@plt>
    0x2201129: mov    rax,rbx
    0x220112c: add    rsp,0x8
    0x2201130: pop    rbx
    0x2201131: pop    r14
    0x2201133: ret
    0x2201134: mov    r14,rax
    0x2201137: mov    rdi,rbx
    0x220113a: call   1e79f60 <operator delete(void*)@plt>
    0x220113f: mov    rdi,r14
    0x2201142: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201090";
}
// XP2 pending 0x2201150
const char * GameCore::Definition::Improvement_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201150: lea    rax,[rip+0xc3c6d0]        # 2e3d827 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7c07>
    0x2201157: ret
    */
    throw "TODO: reconstruct 0x2201150";
}
// XP2 pending 0x2201160
const char * GameCore::Definition::Improvement_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201160: lea    rax,[rip+0xc3c6ee]        # 2e3d855 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7c35>
    0x2201167: ret
    */
    throw "TODO: reconstruct 0x2201160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder
// XP2 pending 0x2298fc0
const char * GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298fc0: lea    rax,[rip+0xbb7818]        # 2e507df <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1abbf>
    0x2298fc7: ret
    */
    throw "TODO: reconstruct 0x2298fc0";
}
// XP2 pending 0x2298ff0
void GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298ff0: jmp    1e2a5c0 <GameCore::Definition::Improvement_YieldChange::SetImprovementReference(GameCore::Definition::Improvement const*)@plt>
    */
    throw "TODO: reconstruct 0x2298ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x2299010
const char * GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299010: lea    rax,[rip+0xbb7876]        # 2e5088d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ac6d>
    0x2299017: ret
    */
    throw "TODO: reconstruct 0x2299010";
}
// XP2 pending 0x2299020
void GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2299020: jmp    1e89c60 <GameCore::Definition::Improvement_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2299020";
}
#endif // XP2 scaffold
