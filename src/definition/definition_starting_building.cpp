
#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuilding
// XP2 pending 0x226f5c0
GameCore::Definition::StartingBuilding::StartingBuilding() {
    /* XP2 assembly
    0x226f5c0: push   r15
    0x226f5c2: push   r14
    0x226f5c4: push   r13
    0x226f5c6: push   r12
    0x226f5c8: push   rbx
    0x226f5c9: mov    rbx,rdi
    0x226f5cc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f5d1: mov    rax,QWORD PTR [rip+0x18a1038]        # 3b10610 <vtable for GameCore::Definition::StartingBuilding+0xe8da8>
    0x226f5d8: add    rax,0x10
    0x226f5dc: mov    QWORD PTR [rbx],rax
    0x226f5df: lea    r14,[rbx+0x18]
    0x226f5e3: mov    rdi,r14
    0x226f5e6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f5eb: lea    r15,[rbx+0x20]
    0x226f5ef: mov    rdi,r15
    0x226f5f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f5f7: lea    r13,[rbx+0x28]
    0x226f5fb: mov    rdi,r13
    0x226f5fe: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f603: lea    rdi,[rbx+0x38]
    0x226f607: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f60c: pop    rbx
    0x226f60d: pop    r12
    0x226f60f: pop    r13
    0x226f611: pop    r14
    0x226f613: pop    r15
    0x226f615: ret
    0x226f616: mov    r12,rax
    0x226f619: mov    rdi,r13
    0x226f61c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226f621: jmp    226f626
    0x226f623: mov    r12,rax
    0x226f626: mov    rdi,r15
    0x226f629: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f62e: jmp    226f633
    0x226f630: mov    r12,rax
    0x226f633: mov    rdi,r14
    0x226f636: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f63b: jmp    226f640
    0x226f63d: mov    r12,rax
    0x226f640: mov    rdi,rbx
    0x226f643: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f648: mov    rdi,r12
    0x226f64b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f5c0";
}
// XP2 pending 0x22806d0
GameCore::Definition::StartingBuilding::~StartingBuilding() {
    /* XP2 assembly
    0x22806d0: push   rbx
    0x22806d1: mov    rbx,rdi
    0x22806d4: mov    rax,QWORD PTR [rip+0x188ff35]        # 3b10610 <vtable for GameCore::Definition::StartingBuilding+0xe8da8>
    0x22806db: add    rax,0x10
    0x22806df: mov    QWORD PTR [rbx],rax
    0x22806e2: lea    rdi,[rbx+0x38]
    0x22806e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22806eb: lea    rdi,[rbx+0x28]
    0x22806ef: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22806f4: lea    rdi,[rbx+0x20]
    0x22806f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22806fd: lea    rdi,[rbx+0x18]
    0x2280701: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280706: mov    rdi,rbx
    0x2280709: pop    rbx
    0x228070a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22806d0";
}
// XP2 pending 0x2280710
GameCore::Definition::StartingBuilding::~StartingBuilding() {
    /* XP2 assembly
    0x2280710: push   rbx
    0x2280711: mov    rbx,rdi
    0x2280714: call   1e356c0 <GameCore::Definition::StartingBuilding::~StartingBuilding()@plt>
    0x2280719: mov    rdi,rbx
    0x228071c: pop    rbx
    0x228071d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280710";
}
// XP2 pending 0x2286010
int32 GameCore::Definition::StartingBuilding::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2286010: mov    eax,DWORD PTR [rdi+0x10]
    0x2286013: ret
    */
    throw "TODO: reconstruct 0x2286010";
}
// XP2 pending 0x226f650
void GameCore::Definition::StartingBuilding::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226f650: mov    DWORD PTR [rdi+0x10],esi
    0x226f653: ret
    */
    throw "TODO: reconstruct 0x226f650";
}
// XP2 pending 0x2307c30
void GameCore::Definition::StartingBuilding::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2307c30: mov    DWORD PTR [rdi+0x14],esi
    0x2307c33: ret
    */
    throw "TODO: reconstruct 0x2307c30";
}
// XP2 pending 0x2218740
void GameCore::Definition::StartingBuilding::SetBuilding(const char * building) {
    /* XP2 assembly
    0x2218740: add    rdi,0x18
    0x2218744: test   rsi,rsi
    0x2218747: je     221874e
    0x2218749: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221874e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2218740";
}
// XP2 pending 0x2218760
void GameCore::Definition::StartingBuilding::SetDistrict(const char * district) {
    /* XP2 assembly
    0x2218760: push   r14
    0x2218762: push   rbx
    0x2218763: push   rax
    0x2218764: mov    rbx,rdi
    0x2218767: test   rsi,rsi
    0x221876a: je     2218796
    0x221876c: mov    r14,rsp
    0x221876f: mov    rdi,r14
    0x2218772: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218777: add    rbx,0x28
    0x221877b: mov    rdi,rbx
    0x221877e: mov    rsi,r14
    0x2218781: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218786: mov    rdi,rsp
    0x2218789: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221878e: add    rsp,0x8
    0x2218792: pop    rbx
    0x2218793: pop    r14
    0x2218795: ret
    0x2218796: add    rbx,0x28
    0x221879a: mov    rdi,rbx
    0x221879d: add    rsp,0x8
    0x22187a1: pop    rbx
    0x22187a2: pop    r14
    0x22187a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22187a9: mov    rbx,rax
    0x22187ac: mov    rdi,rsp
    0x22187af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22187b4: mov    rdi,rbx
    0x22187b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218760";
}
// XP2 pending 0x22187c0
void GameCore::Definition::StartingBuilding::SetEra(const char * era) {
    /* XP2 assembly
    0x22187c0: add    rdi,0x20
    0x22187c4: test   rsi,rsi
    0x22187c7: je     22187ce
    0x22187c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22187ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22187c0";
}
// XP2 pending 0x22187e0
void GameCore::Definition::StartingBuilding::SetMinDifficulty(const char * minDifficulty) {
    /* XP2 assembly
    0x22187e0: push   r14
    0x22187e2: push   rbx
    0x22187e3: push   rax
    0x22187e4: mov    rbx,rdi
    0x22187e7: test   rsi,rsi
    0x22187ea: je     2218816
    0x22187ec: mov    r14,rsp
    0x22187ef: mov    rdi,r14
    0x22187f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22187f7: add    rbx,0x38
    0x22187fb: mov    rdi,rbx
    0x22187fe: mov    rsi,r14
    0x2218801: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218806: mov    rdi,rsp
    0x2218809: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221880e: add    rsp,0x8
    0x2218812: pop    rbx
    0x2218813: pop    r14
    0x2218815: ret
    0x2218816: add    rbx,0x38
    0x221881a: mov    rdi,rbx
    0x221881d: add    rsp,0x8
    0x2218821: pop    rbx
    0x2218822: pop    r14
    0x2218824: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2218829: mov    rbx,rax
    0x221882c: mov    rdi,rsp
    0x221882f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2218834: mov    rdi,rbx
    0x2218837: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22187e0";
}
// XP2 pending 0x226f660
void GameCore::Definition::StartingBuilding::SetIsMinorOnly(bool minorOnly) {
    /* XP2 assembly
    0x226f660: mov    al,BYTE PTR [rdi+0x48]
    0x226f663: and    al,0xfe
    0x226f665: or     al,sil
    0x226f668: mov    BYTE PTR [rdi+0x48],al
    0x226f66b: ret
    */
    throw "TODO: reconstruct 0x226f660";
}
// XP2 pending 0x23211d0
void GameCore::Definition::StartingBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x23211d0: mov    QWORD PTR [rdi+0x50],rsi
    0x23211d4: ret
    */
    throw "TODO: reconstruct 0x23211d0";
}
// XP2 pending 0x2321200
void GameCore::Definition::StartingBuilding::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2321200: mov    QWORD PTR [rdi+0x58],rsi
    0x2321204: ret
    */
    throw "TODO: reconstruct 0x2321200";
}
// XP2 pending 0x2321230
void GameCore::Definition::StartingBuilding::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2321230: mov    QWORD PTR [rdi+0x60],rsi
    0x2321234: ret
    */
    throw "TODO: reconstruct 0x2321230";
}
// XP2 pending 0x2321260
void GameCore::Definition::StartingBuilding::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321260: mov    QWORD PTR [rdi+0x68],rsi
    0x2321264: ret
    */
    throw "TODO: reconstruct 0x2321260";
}
// XP2 pending 0x231e680
void GameCore::Definition::StartingBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e680: ret
    */
    throw "TODO: reconstruct 0x231e680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder
// XP2 pending 0x23211b0
const char * GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23211b0: lea    rax,[rip+0xb34967]        # 2e55b1e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fefe>
    0x23211b7: ret
    */
    throw "TODO: reconstruct 0x23211b0";
}
// XP2 pending 0x23211c0
void GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x23211c0: jmp    1f52070 <GameCore::Definition::StartingBuilding::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x23211c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingCollectionBuilder
// XP2 pending 0x2218840
GameCore::Definition::StartingBuilding * GameCore::Definition::StartingBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218840: push   r14
    0x2218842: push   rbx
    0x2218843: push   rax
    0x2218844: mov    r14,rdi
    0x2218847: mov    edi,0x70
    0x221884c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218851: mov    rbx,rax
    0x2218854: xorps  xmm0,xmm0
    0x2218857: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x221885b: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221885f: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2218863: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2218867: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221886b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221886f: movaps XMMWORD PTR [rbx],xmm0
    0x2218872: mov    rdi,rbx
    0x2218875: call   1ed5b80 <GameCore::Definition::StartingBuilding::StartingBuilding()@plt>
    0x221887a: mov    rax,QWORD PTR [r14]
    0x221887d: xor    esi,esi
    0x221887f: mov    rdi,r14
    0x2218882: call   QWORD PTR [rax+0xf8]
    0x2218888: mov    rdi,rbx
    0x221888b: mov    esi,eax
    0x221888d: call   1f42180 <GameCore::Definition::StartingBuilding::SetDatabaseRowId(int)@plt>
    0x2218892: mov    rax,QWORD PTR [r14]
    0x2218895: mov    esi,0x1
    0x221889a: mov    rdi,r14
    0x221889d: call   QWORD PTR [rax+0xe8]
    0x22188a3: mov    rdi,rbx
    0x22188a6: mov    rsi,rax
    0x22188a9: call   1fadb80 <GameCore::Definition::StartingBuilding::SetBuilding(char const*)@plt>
    0x22188ae: mov    rax,QWORD PTR [r14]
    0x22188b1: mov    esi,0x2
    0x22188b6: mov    rdi,r14
    0x22188b9: call   QWORD PTR [rax+0xd0]
    0x22188bf: cmp    eax,0x5
    0x22188c2: jne    22188cb
    0x22188c4: xor    esi,esi
    0x22188c6: mov    rdi,rbx
    0x22188c9: jmp    22188e2
    0x22188cb: mov    rax,QWORD PTR [r14]
    0x22188ce: mov    esi,0x2
    0x22188d3: mov    rdi,r14
    0x22188d6: call   QWORD PTR [rax+0xe8]
    0x22188dc: mov    rdi,rbx
    0x22188df: mov    rsi,rax
    0x22188e2: call   1f8c0c0 <GameCore::Definition::StartingBuilding::SetDistrict(char const*)@plt>
    0x22188e7: mov    rax,QWORD PTR [r14]
    0x22188ea: mov    esi,0x3
    0x22188ef: mov    rdi,r14
    0x22188f2: call   QWORD PTR [rax+0xe8]
    0x22188f8: mov    rdi,rbx
    0x22188fb: mov    rsi,rax
    0x22188fe: call   1f0f340 <GameCore::Definition::StartingBuilding::SetEra(char const*)@plt>
    0x2218903: mov    rax,QWORD PTR [r14]
    0x2218906: mov    esi,0x4
    0x221890b: mov    rdi,r14
    0x221890e: call   QWORD PTR [rax+0xd0]
    0x2218914: cmp    eax,0x5
    0x2218917: jne    2218920
    0x2218919: xor    esi,esi
    0x221891b: mov    rdi,rbx
    0x221891e: jmp    2218937
    0x2218920: mov    rax,QWORD PTR [r14]
    0x2218923: mov    esi,0x4
    0x2218928: mov    rdi,r14
    0x221892b: call   QWORD PTR [rax+0xe8]
    0x2218931: mov    rdi,rbx
    0x2218934: mov    rsi,rax
    0x2218937: call   1f5d3a0 <GameCore::Definition::StartingBuilding::SetMinDifficulty(char const*)@plt>
    0x221893c: mov    rax,QWORD PTR [r14]
    0x221893f: mov    esi,0x5
    0x2218944: mov    rdi,r14
    0x2218947: call   QWORD PTR [rax+0xf0]
    0x221894d: movzx  esi,al
    0x2218950: mov    rdi,rbx
    0x2218953: call   1f7b670 <GameCore::Definition::StartingBuilding::SetIsMinorOnly(bool)@plt>
    0x2218958: mov    rax,rbx
    0x221895b: add    rsp,0x8
    0x221895f: pop    rbx
    0x2218960: pop    r14
    0x2218962: ret
    0x2218963: mov    r14,rax
    0x2218966: mov    rdi,rbx
    0x2218969: call   1e79f60 <operator delete(void*)@plt>
    0x221896e: mov    rdi,r14
    0x2218971: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218840";
}
// XP2 pending 0x2218980
const char * GameCore::Definition::StartingBuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218980: lea    rax,[rip+0xc29247]        # 2e41bce <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbfae>
    0x2218987: ret
    */
    throw "TODO: reconstruct 0x2218980";
}
// XP2 pending 0x2218990
const char * GameCore::Definition::StartingBuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218990: lea    rax,[rip+0xc2925e]        # 2e41bf5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbfd5>
    0x2218997: ret
    */
    throw "TODO: reconstruct 0x2218990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder
// XP2 pending 0x23211e0
const char * GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23211e0: lea    rax,[rip+0xb349d1]        # 2e55bb8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ff98>
    0x23211e7: ret
    */
    throw "TODO: reconstruct 0x23211e0";
}
// XP2 pending 0x23211f0
void GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x23211f0: jmp    1fa3df0 <GameCore::Definition::StartingBuilding::SetDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    throw "TODO: reconstruct 0x23211f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder
// XP2 pending 0x2321210
const char * GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321210: lea    rax,[rip+0xb34a45]        # 2e55c5c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2003c>
    0x2321217: ret
    */
    throw "TODO: reconstruct 0x2321210";
}
// XP2 pending 0x2321220
void GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2321220: jmp    1e5a790 <GameCore::Definition::StartingBuilding::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x2321220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartingBuildingEraReferencePropertyBuilder
// XP2 pending 0x2321240
const char * GameCore::Definition::StartingBuildingEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321240: lea    rax,[rip+0xb34aaf]        # 2e55cf6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x200d6>
    0x2321247: ret
    */
    throw "TODO: reconstruct 0x2321240";
}
// XP2 pending 0x2321250
void GameCore::Definition::StartingBuildingEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321250: jmp    1e6a320 <GameCore::Definition::StartingBuilding::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2321250";
}
#endif // XP2 scaffold
