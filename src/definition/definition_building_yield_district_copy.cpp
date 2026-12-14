
#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopy
// XP2 pending 0x2227fa0
GameCore::Definition::Building_YieldDistrictCopy::Building_YieldDistrictCopy() {
    /* XP2 assembly
    0x2227fa0: push   r15
    0x2227fa2: push   r14
    0x2227fa4: push   r12
    0x2227fa6: push   rbx
    0x2227fa7: push   rax
    0x2227fa8: mov    rbx,rdi
    0x2227fab: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227fb0: mov    rax,QWORD PTR [rip+0x18e4cc1]        # 3b0cc78 <vtable for GameCore::Definition::Building_YieldDistrictCopy+0xe8e10>
    0x2227fb7: add    rax,0x10
    0x2227fbb: mov    QWORD PTR [rbx],rax
    0x2227fbe: lea    r14,[rbx+0x18]
    0x2227fc2: mov    rdi,r14
    0x2227fc5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227fca: lea    r12,[rbx+0x20]
    0x2227fce: mov    rdi,r12
    0x2227fd1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227fd6: lea    rdi,[rbx+0x28]
    0x2227fda: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227fdf: add    rsp,0x8
    0x2227fe3: pop    rbx
    0x2227fe4: pop    r12
    0x2227fe6: pop    r14
    0x2227fe8: pop    r15
    0x2227fea: ret
    0x2227feb: mov    r15,rax
    0x2227fee: mov    rdi,r12
    0x2227ff1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227ff6: jmp    2227ffb
    0x2227ff8: mov    r15,rax
    0x2227ffb: mov    rdi,r14
    0x2227ffe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2228003: jmp    2228008
    0x2228005: mov    r15,rax
    0x2228008: mov    rdi,rbx
    0x222800b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2228010: mov    rdi,r15
    0x2228013: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227fa0";
}
// XP2 pending 0x22797c0
GameCore::Definition::Building_YieldDistrictCopy::~Building_YieldDistrictCopy() {
    /* XP2 assembly
    0x22797c0: push   rbx
    0x22797c1: mov    rbx,rdi
    0x22797c4: mov    rax,QWORD PTR [rip+0x18934ad]        # 3b0cc78 <vtable for GameCore::Definition::Building_YieldDistrictCopy+0xe8e10>
    0x22797cb: add    rax,0x10
    0x22797cf: mov    QWORD PTR [rbx],rax
    0x22797d2: lea    rdi,[rbx+0x28]
    0x22797d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22797db: lea    rdi,[rbx+0x20]
    0x22797df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22797e4: lea    rdi,[rbx+0x18]
    0x22797e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22797ed: mov    rdi,rbx
    0x22797f0: pop    rbx
    0x22797f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22797c0";
}
// XP2 pending 0x2279800
GameCore::Definition::Building_YieldDistrictCopy::~Building_YieldDistrictCopy() {
    /* XP2 assembly
    0x2279800: push   rbx
    0x2279801: mov    rbx,rdi
    0x2279804: call   1ebda50 <GameCore::Definition::Building_YieldDistrictCopy::~Building_YieldDistrictCopy()@plt>
    0x2279809: mov    rdi,rbx
    0x227980c: pop    rbx
    0x227980d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279800";
}
// XP2 pending 0x2286db0
int32 GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2286db0: mov    eax,DWORD PTR [rdi+0x10]
    0x2286db3: ret
    */
    throw "TODO: reconstruct 0x2286db0";
}
// XP2 pending 0x2228020
void GameCore::Definition::Building_YieldDistrictCopy::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2228020: mov    DWORD PTR [rdi+0x10],esi
    0x2228023: ret
    */
    throw "TODO: reconstruct 0x2228020";
}
// XP2 pending 0x22b3720
void GameCore::Definition::Building_YieldDistrictCopy::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b3720: mov    DWORD PTR [rdi+0x14],esi
    0x22b3723: ret
    */
    throw "TODO: reconstruct 0x22b3720";
}
// XP2 pending 0x21ee8f0
void GameCore::Definition::Building_YieldDistrictCopy::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee8f0: add    rdi,0x18
    0x21ee8f4: test   rsi,rsi
    0x21ee8f7: je     21ee8fe
    0x21ee8f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee8fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee8f0";
}
// XP2 pending 0x21ee910
void GameCore::Definition::Building_YieldDistrictCopy::SetNewYieldType(const char * newYieldType) {
    /* XP2 assembly
    0x21ee910: add    rdi,0x20
    0x21ee914: test   rsi,rsi
    0x21ee917: je     21ee91e
    0x21ee919: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee91e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee910";
}
// XP2 pending 0x21ee930
void GameCore::Definition::Building_YieldDistrictCopy::SetOldYieldType(const char * oldYieldType) {
    /* XP2 assembly
    0x21ee930: add    rdi,0x28
    0x21ee934: test   rsi,rsi
    0x21ee937: je     21ee93e
    0x21ee939: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee93e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee930";
}
// XP2 pending 0x2287cc0
void GameCore::Definition::Building_YieldDistrictCopy::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287cc0: mov    QWORD PTR [rdi+0x30],rsi
    0x2287cc4: ret
    */
    throw "TODO: reconstruct 0x2287cc0";
}
// XP2 pending 0x2287cf0
void GameCore::Definition::Building_YieldDistrictCopy::SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference) {
    /* XP2 assembly
    0x2287cf0: mov    QWORD PTR [rdi+0x38],rsi
    0x2287cf4: ret
    */
    throw "TODO: reconstruct 0x2287cf0";
}
// XP2 pending 0x2287d20
void GameCore::Definition::Building_YieldDistrictCopy::SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference) {
    /* XP2 assembly
    0x2287d20: mov    QWORD PTR [rdi+0x40],rsi
    0x2287d24: ret
    */
    throw "TODO: reconstruct 0x2287d20";
}
// XP2 pending 0x231b0e0
void GameCore::Definition::Building_YieldDistrictCopy::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0e0: ret
    */
    throw "TODO: reconstruct 0x231b0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder
// XP2 pending 0x2287c80
const char * GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287c80: lea    rax,[rip+0xbbfa76]        # 2e476fd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11add>
    0x2287c87: ret
    */
    throw "TODO: reconstruct 0x2287c80";
}
// XP2 pending 0x2287cb0
void GameCore::Definition::Building_YieldDistrictCopyBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287cb0: jmp    1f61570 <GameCore::Definition::Building_YieldDistrictCopy::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder
// XP2 pending 0x21ee950
GameCore::Definition::Building_YieldDistrictCopy * GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee950: push   r14
    0x21ee952: push   rbx
    0x21ee953: push   rax
    0x21ee954: mov    r14,rdi
    0x21ee957: mov    edi,0x48
    0x21ee95c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee961: mov    rbx,rax
    0x21ee964: xorps  xmm0,xmm0
    0x21ee967: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21ee96b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee96f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee973: movaps XMMWORD PTR [rbx],xmm0
    0x21ee976: mov    QWORD PTR [rbx+0x40],0x0
    0x21ee97e: mov    rdi,rbx
    0x21ee981: call   1f41e10 <GameCore::Definition::Building_YieldDistrictCopy::Building_YieldDistrictCopy()@plt>
    0x21ee986: mov    rax,QWORD PTR [r14]
    0x21ee989: xor    esi,esi
    0x21ee98b: mov    rdi,r14
    0x21ee98e: call   QWORD PTR [rax+0xf8]
    0x21ee994: mov    rdi,rbx
    0x21ee997: mov    esi,eax
    0x21ee999: call   1fab0a0 <GameCore::Definition::Building_YieldDistrictCopy::SetDatabaseRowId(int)@plt>
    0x21ee99e: mov    rax,QWORD PTR [r14]
    0x21ee9a1: mov    esi,0x1
    0x21ee9a6: mov    rdi,r14
    0x21ee9a9: call   QWORD PTR [rax+0xe8]
    0x21ee9af: mov    rdi,rbx
    0x21ee9b2: mov    rsi,rax
    0x21ee9b5: call   1e73080 <GameCore::Definition::Building_YieldDistrictCopy::SetBuildingType(char const*)@plt>
    0x21ee9ba: mov    rax,QWORD PTR [r14]
    0x21ee9bd: mov    esi,0x2
    0x21ee9c2: mov    rdi,r14
    0x21ee9c5: call   QWORD PTR [rax+0xe8]
    0x21ee9cb: mov    rdi,rbx
    0x21ee9ce: mov    rsi,rax
    0x21ee9d1: call   1e23350 <GameCore::Definition::Building_YieldDistrictCopy::SetNewYieldType(char const*)@plt>
    0x21ee9d6: mov    rax,QWORD PTR [r14]
    0x21ee9d9: mov    esi,0x3
    0x21ee9de: mov    rdi,r14
    0x21ee9e1: call   QWORD PTR [rax+0xe8]
    0x21ee9e7: mov    rdi,rbx
    0x21ee9ea: mov    rsi,rax
    0x21ee9ed: call   1ef9890 <GameCore::Definition::Building_YieldDistrictCopy::SetOldYieldType(char const*)@plt>
    0x21ee9f2: mov    rax,rbx
    0x21ee9f5: add    rsp,0x8
    0x21ee9f9: pop    rbx
    0x21ee9fa: pop    r14
    0x21ee9fc: ret
    0x21ee9fd: mov    r14,rax
    0x21eea00: mov    rdi,rbx
    0x21eea03: call   1e79f60 <operator delete(void*)@plt>
    0x21eea08: mov    rdi,r14
    0x21eea0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee950";
}
// XP2 pending 0x21eea10
const char * GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eea10: lea    rax,[rip+0xc491fc]        # 2e37c13 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ff3>
    0x21eea17: ret
    */
    throw "TODO: reconstruct 0x21eea10";
}
// XP2 pending 0x21eea20
const char * GameCore::Definition::Building_YieldDistrictCopyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eea20: lea    rax,[rip+0xc4921e]        # 2e37c45 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2025>
    0x21eea27: ret
    */
    throw "TODO: reconstruct 0x21eea20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder
// XP2 pending 0x2287cd0
const char * GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287cd0: lea    rax,[rip+0xbbfacf]        # 2e477a6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11b86>
    0x2287cd7: ret
    */
    throw "TODO: reconstruct 0x2287cd0";
}
// XP2 pending 0x2287ce0
void GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * newYieldTypeReference) {
    /* XP2 assembly
    0x2287ce0: jmp    1e4da10 <GameCore::Definition::Building_YieldDistrictCopy::SetNewYieldTypeReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2287ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder
// XP2 pending 0x2287d00
const char * GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287d00: lea    rax,[rip+0xbbfb42]        # 2e47849 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11c29>
    0x2287d07: ret
    */
    throw "TODO: reconstruct 0x2287d00";
}
// XP2 pending 0x2287d10
void GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference) {
    /* XP2 assembly
    0x2287d10: jmp    1fad1d0 <GameCore::Definition::Building_YieldDistrictCopy::SetOldYieldTypeReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2287d10";
}
#endif // XP2 scaffold
