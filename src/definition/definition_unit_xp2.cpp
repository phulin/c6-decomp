
#if 0 // XP2 scaffold
// GameCore::Definition::Unit_XP2
// XP2 pending 0x2277420
GameCore::Definition::Unit_XP2::Unit_XP2() {
    /* XP2 assembly
    0x2277420: push   r15
    0x2277422: push   r14
    0x2277424: push   rbx
    0x2277425: mov    rbx,rdi
    0x2277428: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227742d: mov    rax,QWORD PTR [rip+0x18a3ed4]        # 3b1b308 <vtable for GameCore::Definition::Unit_XP2+0xf3060>
    0x2277434: add    rax,0x10
    0x2277438: mov    QWORD PTR [rbx],rax
    0x227743b: lea    r14,[rbx+0x30]
    0x227743f: mov    rdi,r14
    0x2277442: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277447: lea    rdi,[rbx+0x38]
    0x227744b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277450: pop    rbx
    0x2277451: pop    r14
    0x2277453: pop    r15
    0x2277455: ret
    0x2277456: mov    r15,rax
    0x2277459: mov    rdi,r14
    0x227745c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277461: jmp    2277466
    0x2277463: mov    r15,rax
    0x2277466: mov    rdi,rbx
    0x2277469: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227746e: mov    rdi,r15
    0x2277471: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277420";
}
// XP2 pending 0x2281be0
GameCore::Definition::Unit_XP2::~Unit_XP2() {
    /* XP2 assembly
    0x2281be0: push   rbx
    0x2281be1: mov    rbx,rdi
    0x2281be4: mov    rax,QWORD PTR [rip+0x189971d]        # 3b1b308 <vtable for GameCore::Definition::Unit_XP2+0xf3060>
    0x2281beb: add    rax,0x10
    0x2281bef: mov    QWORD PTR [rbx],rax
    0x2281bf2: lea    rdi,[rbx+0x38]
    0x2281bf6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281bfb: lea    rdi,[rbx+0x30]
    0x2281bff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c04: mov    rdi,rbx
    0x2281c07: pop    rbx
    0x2281c08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281be0";
}
// XP2 pending 0x2281c10
GameCore::Definition::Unit_XP2::~Unit_XP2() {
    /* XP2 assembly
    0x2281c10: push   rbx
    0x2281c11: mov    rbx,rdi
    0x2281c14: call   1eb4dd0 <GameCore::Definition::Unit_XP2::~Unit_XP2()@plt>
    0x2281c19: mov    rdi,rbx
    0x2281c1c: pop    rbx
    0x2281c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281c10";
}
// XP2 pending 0x23257e0
int32 GameCore::Definition::Unit_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23257e0: mov    eax,DWORD PTR [rdi+0x10]
    0x23257e3: ret
    */
    throw "TODO: reconstruct 0x23257e0";
}
// XP2 pending 0x2277480
void GameCore::Definition::Unit_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277480: mov    DWORD PTR [rdi+0x10],esi
    0x2277483: ret
    */
    throw "TODO: reconstruct 0x2277480";
}
// XP2 pending 0x2311540
void GameCore::Definition::Unit_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2311540: mov    DWORD PTR [rdi+0x14],esi
    0x2311543: ret
    */
    throw "TODO: reconstruct 0x2311540";
}
// XP2 pending 0x231ee40
const char * GameCore::Definition::Unit_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ee40: add    rdi,0x30
    0x231ee44: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ee40";
}
// XP2 pending 0x26da270
bool GameCore::Definition::Unit_XP2::IsCanCauseDisasters() const {
    /* XP2 assembly
    0x26da270: mov    al,BYTE PTR [rdi+0x48]
    0x26da273: and    al,0x1
    0x26da275: ret
    */
    throw "TODO: reconstruct 0x26da270";
}
// XP2 pending 0x2277490
void GameCore::Definition::Unit_XP2::SetIsCanCauseDisasters(bool canCauseDisasters) {
    /* XP2 assembly
    0x2277490: mov    al,BYTE PTR [rdi+0x48]
    0x2277493: and    al,0xfe
    0x2277495: or     al,sil
    0x2277498: mov    BYTE PTR [rdi+0x48],al
    0x227749b: ret
    */
    throw "TODO: reconstruct 0x2277490";
}
// XP2 pending 0x22774a0
void GameCore::Definition::Unit_XP2::SetIsCanEarnExperience(bool canEarnExperience) {
    /* XP2 assembly
    0x22774a0: mov    al,BYTE PTR [rdi+0x48]
    0x22774a3: add    sil,sil
    0x22774a6: and    al,0xfd
    0x22774a8: or     al,sil
    0x22774ab: mov    BYTE PTR [rdi+0x48],al
    0x22774ae: ret
    */
    throw "TODO: reconstruct 0x22774a0";
}
// XP2 pending 0x22774b0
void GameCore::Definition::Unit_XP2::SetIsCanFormMilitaryFormation(bool canFormMilitaryFormation) {
    /* XP2 assembly
    0x22774b0: mov    al,BYTE PTR [rdi+0x48]
    0x22774b3: shl    sil,0x2
    0x22774b7: and    al,0xfb
    0x22774b9: or     al,sil
    0x22774bc: mov    BYTE PTR [rdi+0x48],al
    0x22774bf: ret
    */
    throw "TODO: reconstruct 0x22774b0";
}
// XP2 pending 0x22774c0
void GameCore::Definition::Unit_XP2::SetIsCanSacrificeUnits(bool canSacrificeUnits) {
    /* XP2 assembly
    0x22774c0: mov    al,BYTE PTR [rdi+0x48]
    0x22774c3: shl    sil,0x3
    0x22774c7: and    al,0xf7
    0x22774c9: or     al,sil
    0x22774cc: mov    BYTE PTR [rdi+0x48],al
    0x22774cf: ret
    */
    throw "TODO: reconstruct 0x22774c0";
}
// XP2 pending 0x22774d0
void GameCore::Definition::Unit_XP2::SetIsMajorCivOnly(bool majorCivOnly) {
    /* XP2 assembly
    0x22774d0: mov    al,BYTE PTR [rdi+0x48]
    0x22774d3: shl    sil,0x4
    0x22774d7: and    al,0xef
    0x22774d9: or     al,sil
    0x22774dc: mov    BYTE PTR [rdi+0x48],al
    0x22774df: ret
    */
    throw "TODO: reconstruct 0x22774d0";
}
// XP2 pending 0x22774e0
void GameCore::Definition::Unit_XP2::SetResourceCost(int32 resourceCost) {
    /* XP2 assembly
    0x22774e0: mov    DWORD PTR [rdi+0x20],esi
    0x22774e3: ret
    */
    throw "TODO: reconstruct 0x22774e0";
}
// XP2 pending 0x22774f0
void GameCore::Definition::Unit_XP2::SetResourceMaintenanceAmount(int32 resourceMaintenanceAmount) {
    /* XP2 assembly
    0x22774f0: mov    DWORD PTR [rdi+0x24],esi
    0x22774f3: ret
    */
    throw "TODO: reconstruct 0x22774f0";
}
// XP2 pending 0x221e960
void GameCore::Definition::Unit_XP2::SetResourceMaintenanceType(const char * resourceMaintenanceType) {
    /* XP2 assembly
    0x221e960: push   r15
    0x221e962: push   r14
    0x221e964: push   rbx
    0x221e965: sub    rsp,0x10
    0x221e969: mov    rbx,rsi
    0x221e96c: mov    r14,rdi
    0x221e96f: test   rbx,rbx
    0x221e972: je     221e9a4
    0x221e974: lea    r15,[rsp+0x8]
    0x221e979: mov    rdi,r15
    0x221e97c: mov    rsi,rbx
    0x221e97f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221e984: lea    rdi,[r14+0x38]
    0x221e988: mov    rsi,r15
    0x221e98b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221e990: lea    rdi,[rsp+0x8]
    0x221e995: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e99a: mov    rdi,rbx
    0x221e99d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e9a2: jmp    221e9af
    0x221e9a4: lea    rdi,[r14+0x38]
    0x221e9a8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221e9ad: xor    eax,eax
    0x221e9af: mov    DWORD PTR [r14+0x1c],eax
    0x221e9b3: add    rsp,0x10
    0x221e9b7: pop    rbx
    0x221e9b8: pop    r14
    0x221e9ba: pop    r15
    0x221e9bc: ret
    0x221e9bd: mov    rbx,rax
    0x221e9c0: lea    rdi,[rsp+0x8]
    0x221e9c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e9ca: mov    rdi,rbx
    0x221e9cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221e960";
}
// XP2 pending 0x2277500
void GameCore::Definition::Unit_XP2::SetTourismBomb(int32 tourismBomb) {
    /* XP2 assembly
    0x2277500: mov    DWORD PTR [rdi+0x28],esi
    0x2277503: ret
    */
    throw "TODO: reconstruct 0x2277500";
}
// XP2 pending 0x2277510
void GameCore::Definition::Unit_XP2::SetIsTourismBombPossible(bool tourismBombPossible) {
    /* XP2 assembly
    0x2277510: mov    al,BYTE PTR [rdi+0x48]
    0x2277513: shl    sil,0x5
    0x2277517: and    al,0xdf
    0x2277519: or     al,sil
    0x227751c: mov    BYTE PTR [rdi+0x48],al
    0x227751f: ret
    */
    throw "TODO: reconstruct 0x2277510";
}
// XP2 pending 0x221e9e0
void GameCore::Definition::Unit_XP2::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221e9e0: push   r14
    0x221e9e2: push   rbx
    0x221e9e3: push   rax
    0x221e9e4: mov    rbx,rsi
    0x221e9e7: mov    r14,rdi
    0x221e9ea: lea    rdi,[r14+0x30]
    0x221e9ee: test   rbx,rbx
    0x221e9f1: je     221ea05
    0x221e9f3: mov    rsi,rbx
    0x221e9f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e9fb: mov    rdi,rbx
    0x221e9fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ea03: jmp    221ea0c
    0x221ea05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ea0a: xor    eax,eax
    0x221ea0c: mov    DWORD PTR [r14+0x18],eax
    0x221ea10: add    rsp,0x8
    0x221ea14: pop    rbx
    0x221ea15: pop    r14
    0x221ea17: ret
    */
    throw "TODO: reconstruct 0x221e9e0";
}
// XP2 pending 0x2325800
void GameCore::Definition::Unit_XP2::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2325800: mov    QWORD PTR [rdi+0x50],rsi
    0x2325804: ret
    */
    throw "TODO: reconstruct 0x2325800";
}
// XP2 pending 0x231ee10
void GameCore::Definition::Unit_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ee10: push   r14
    0x231ee12: push   rbx
    0x231ee13: push   rax
    0x231ee14: mov    r14,rsi
    0x231ee17: mov    rbx,rdi
    0x231ee1a: call   1e24bc0 <GameCore::Definition::Unit_XP2::GetTypeName() const@plt>
    0x231ee1f: mov    rdi,rbx
    0x231ee22: mov    rsi,r14
    0x231ee25: mov    rdx,rax
    0x231ee28: add    rsp,0x8
    0x231ee2c: pop    rbx
    0x231ee2d: pop    r14
    0x231ee2f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ee10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_XP2CollectionBuilder
// XP2 pending 0x221ea20
GameCore::Definition::Unit_XP2 * GameCore::Definition::Unit_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ea20: push   r14
    0x221ea22: push   rbx
    0x221ea23: push   rax
    0x221ea24: mov    rbx,rdi
    0x221ea27: mov    edi,0x58
    0x221ea2c: call   1e72570 <operator new(unsigned long)@plt>
    0x221ea31: mov    r14,rax
    0x221ea34: xorps  xmm0,xmm0
    0x221ea37: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221ea3c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221ea41: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221ea46: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221ea4b: movaps XMMWORD PTR [r14],xmm0
    0x221ea4f: mov    QWORD PTR [r14+0x50],0x0
    0x221ea57: mov    rdi,r14
    0x221ea5a: call   1f46ff0 <GameCore::Definition::Unit_XP2::Unit_XP2()@plt>
    0x221ea5f: mov    rax,QWORD PTR [rbx]
    0x221ea62: xor    esi,esi
    0x221ea64: mov    rdi,rbx
    0x221ea67: call   QWORD PTR [rax+0xf8]
    0x221ea6d: mov    rdi,r14
    0x221ea70: mov    esi,eax
    0x221ea72: call   1f3f610 <GameCore::Definition::Unit_XP2::SetDatabaseRowId(int)@plt>
    0x221ea77: mov    rax,QWORD PTR [rbx]
    0x221ea7a: mov    esi,0x1
    0x221ea7f: mov    rdi,rbx
    0x221ea82: call   QWORD PTR [rax+0xf0]
    0x221ea88: movzx  esi,al
    0x221ea8b: mov    rdi,r14
    0x221ea8e: call   1fa5e60 <GameCore::Definition::Unit_XP2::SetIsCanCauseDisasters(bool)@plt>
    0x221ea93: mov    rax,QWORD PTR [rbx]
    0x221ea96: mov    esi,0x2
    0x221ea9b: mov    rdi,rbx
    0x221ea9e: call   QWORD PTR [rax+0xf0]
    0x221eaa4: movzx  esi,al
    0x221eaa7: mov    rdi,r14
    0x221eaaa: call   1f05430 <GameCore::Definition::Unit_XP2::SetIsCanEarnExperience(bool)@plt>
    0x221eaaf: mov    rax,QWORD PTR [rbx]
    0x221eab2: mov    esi,0x3
    0x221eab7: mov    rdi,rbx
    0x221eaba: call   QWORD PTR [rax+0xf0]
    0x221eac0: movzx  esi,al
    0x221eac3: mov    rdi,r14
    0x221eac6: call   1e017e0 <GameCore::Definition::Unit_XP2::SetIsCanFormMilitaryFormation(bool)@plt>
    0x221eacb: mov    rax,QWORD PTR [rbx]
    0x221eace: mov    esi,0x4
    0x221ead3: mov    rdi,rbx
    0x221ead6: call   QWORD PTR [rax+0xf0]
    0x221eadc: movzx  esi,al
    0x221eadf: mov    rdi,r14
    0x221eae2: call   1e5d6e0 <GameCore::Definition::Unit_XP2::SetIsCanSacrificeUnits(bool)@plt>
    0x221eae7: mov    rax,QWORD PTR [rbx]
    0x221eaea: mov    esi,0x5
    0x221eaef: mov    rdi,rbx
    0x221eaf2: call   QWORD PTR [rax+0xf0]
    0x221eaf8: movzx  esi,al
    0x221eafb: mov    rdi,r14
    0x221eafe: call   1f5c690 <GameCore::Definition::Unit_XP2::SetIsMajorCivOnly(bool)@plt>
    0x221eb03: mov    rax,QWORD PTR [rbx]
    0x221eb06: mov    esi,0x6
    0x221eb0b: mov    rdi,rbx
    0x221eb0e: call   QWORD PTR [rax+0xf8]
    0x221eb14: mov    rdi,r14
    0x221eb17: mov    esi,eax
    0x221eb19: call   1f724e0 <GameCore::Definition::Unit_XP2::SetResourceCost(int)@plt>
    0x221eb1e: mov    rax,QWORD PTR [rbx]
    0x221eb21: mov    esi,0x7
    0x221eb26: mov    rdi,rbx
    0x221eb29: call   QWORD PTR [rax+0xf8]
    0x221eb2f: mov    rdi,r14
    0x221eb32: mov    esi,eax
    0x221eb34: call   1e572d0 <GameCore::Definition::Unit_XP2::SetResourceMaintenanceAmount(int)@plt>
    0x221eb39: mov    rax,QWORD PTR [rbx]
    0x221eb3c: mov    esi,0x8
    0x221eb41: mov    rdi,rbx
    0x221eb44: call   QWORD PTR [rax+0xd0]
    0x221eb4a: cmp    eax,0x5
    0x221eb4d: jne    221eb56
    0x221eb4f: xor    esi,esi
    0x221eb51: mov    rdi,r14
    0x221eb54: jmp    221eb6d
    0x221eb56: mov    rax,QWORD PTR [rbx]
    0x221eb59: mov    esi,0x8
    0x221eb5e: mov    rdi,rbx
    0x221eb61: call   QWORD PTR [rax+0xe8]
    0x221eb67: mov    rdi,r14
    0x221eb6a: mov    rsi,rax
    0x221eb6d: call   1e99950 <GameCore::Definition::Unit_XP2::SetResourceMaintenanceType(char const*)@plt>
    0x221eb72: mov    rax,QWORD PTR [rbx]
    0x221eb75: mov    esi,0x9
    0x221eb7a: mov    rdi,rbx
    0x221eb7d: call   QWORD PTR [rax+0xf8]
    0x221eb83: mov    rdi,r14
    0x221eb86: mov    esi,eax
    0x221eb88: call   1e58c20 <GameCore::Definition::Unit_XP2::SetTourismBomb(int)@plt>
    0x221eb8d: mov    rax,QWORD PTR [rbx]
    0x221eb90: mov    esi,0xa
    0x221eb95: mov    rdi,rbx
    0x221eb98: call   QWORD PTR [rax+0xf0]
    0x221eb9e: movzx  esi,al
    0x221eba1: mov    rdi,r14
    0x221eba4: call   1f2a230 <GameCore::Definition::Unit_XP2::SetIsTourismBombPossible(bool)@plt>
    0x221eba9: mov    rax,QWORD PTR [rbx]
    0x221ebac: mov    esi,0xb
    0x221ebb1: mov    rdi,rbx
    0x221ebb4: call   QWORD PTR [rax+0xe8]
    0x221ebba: mov    rdi,r14
    0x221ebbd: mov    rsi,rax
    0x221ebc0: call   1e2fe40 <GameCore::Definition::Unit_XP2::SetUnitType(char const*)@plt>
    0x221ebc5: mov    rax,r14
    0x221ebc8: add    rsp,0x8
    0x221ebcc: pop    rbx
    0x221ebcd: pop    r14
    0x221ebcf: ret
    0x221ebd0: mov    rbx,rax
    0x221ebd3: mov    rdi,r14
    0x221ebd6: call   1e79f60 <operator delete(void*)@plt>
    0x221ebdb: mov    rdi,rbx
    0x221ebde: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ea20";
}
// XP2 pending 0x221ebf0
const char * GameCore::Definition::Unit_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221ebf0: lea    rax,[rip+0xc24aa5]        # 2e4369c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xda7c>
    0x221ebf7: ret
    */
    throw "TODO: reconstruct 0x221ebf0";
}
// XP2 pending 0x221ec00
const char * GameCore::Definition::Unit_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221ec00: lea    rax,[rip+0xc24ab4]        # 2e436bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xda9b>
    0x221ec07: ret
    */
    throw "TODO: reconstruct 0x221ec00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder
// XP2 pending 0x23257d0
const char * GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23257d0: lea    rax,[rip+0xb335e2]        # 2e58db9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23199>
    0x23257d7: ret
    */
    throw "TODO: reconstruct 0x23257d0";
}
// XP2 pending 0x23257f0
void GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23257f0: jmp    1e68a40 <GameCore::Definition::Unit_XP2::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x23257f0";
}
#endif // XP2 scaffold
