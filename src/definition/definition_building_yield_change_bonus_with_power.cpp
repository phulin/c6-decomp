
#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeBonusWithPower
// XP2 pending 0x2227e20
GameCore::Definition::Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower() {
    /* XP2 assembly
    0x2227e20: push   r15
    0x2227e22: push   r14
    0x2227e24: push   rbx
    0x2227e25: mov    rbx,rdi
    0x2227e28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227e2d: mov    rax,QWORD PTR [rip+0x18e5834]        # 3b0d668 <vtable for GameCore::Definition::Building_YieldChangeBonusWithPower+0xe9840>
    0x2227e34: add    rax,0x10
    0x2227e38: mov    QWORD PTR [rbx],rax
    0x2227e3b: lea    r14,[rbx+0x20]
    0x2227e3f: mov    rdi,r14
    0x2227e42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227e47: lea    rdi,[rbx+0x28]
    0x2227e4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227e50: pop    rbx
    0x2227e51: pop    r14
    0x2227e53: pop    r15
    0x2227e55: ret
    0x2227e56: mov    r15,rax
    0x2227e59: mov    rdi,r14
    0x2227e5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227e61: jmp    2227e66
    0x2227e63: mov    r15,rax
    0x2227e66: mov    rdi,rbx
    0x2227e69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227e6e: mov    rdi,r15
    0x2227e71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227e20";
}
// XP2 pending 0x2279770
GameCore::Definition::Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() {
    /* XP2 assembly
    0x2279770: push   rbx
    0x2279771: mov    rbx,rdi
    0x2279774: mov    rax,QWORD PTR [rip+0x1893eed]        # 3b0d668 <vtable for GameCore::Definition::Building_YieldChangeBonusWithPower+0xe9840>
    0x227977b: add    rax,0x10
    0x227977f: mov    QWORD PTR [rbx],rax
    0x2279782: lea    rdi,[rbx+0x28]
    0x2279786: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227978b: lea    rdi,[rbx+0x20]
    0x227978f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279794: mov    rdi,rbx
    0x2279797: pop    rbx
    0x2279798: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279770";
}
// XP2 pending 0x22797a0
GameCore::Definition::Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() {
    /* XP2 assembly
    0x22797a0: push   rbx
    0x22797a1: mov    rbx,rdi
    0x22797a4: call   1ef7900 <GameCore::Definition::Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower()@plt>
    0x22797a9: mov    rdi,rbx
    0x22797ac: pop    rbx
    0x22797ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22797a0";
}
// XP2 pending 0x2287c50
int32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287c50: mov    eax,DWORD PTR [rdi+0x10]
    0x2287c53: ret
    */
    throw "TODO: reconstruct 0x2287c50";
}
// XP2 pending 0x2227e80
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2227e80: mov    DWORD PTR [rdi+0x10],esi
    0x2227e83: ret
    */
    throw "TODO: reconstruct 0x2227e80";
}
// XP2 pending 0x22b3420
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b3420: mov    DWORD PTR [rdi+0x14],esi
    0x22b3423: ret
    */
    throw "TODO: reconstruct 0x22b3420";
}
// XP2 pending 0x21ee7a0
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee7a0: push   r14
    0x21ee7a2: push   rbx
    0x21ee7a3: push   rax
    0x21ee7a4: mov    rbx,rsi
    0x21ee7a7: mov    r14,rdi
    0x21ee7aa: lea    rdi,[r14+0x20]
    0x21ee7ae: test   rbx,rbx
    0x21ee7b1: je     21ee7c5
    0x21ee7b3: mov    rsi,rbx
    0x21ee7b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee7bb: mov    rdi,rbx
    0x21ee7be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee7c3: jmp    21ee7cc
    0x21ee7c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee7ca: xor    eax,eax
    0x21ee7cc: mov    DWORD PTR [r14+0x18],eax
    0x21ee7d0: add    rsp,0x8
    0x21ee7d4: pop    rbx
    0x21ee7d5: pop    r14
    0x21ee7d7: ret
    */
    throw "TODO: reconstruct 0x21ee7a0";
}
// XP2 pending 0x2227e90
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x2227e90: mov    DWORD PTR [rdi+0x1c],esi
    0x2227e93: ret
    */
    throw "TODO: reconstruct 0x2227e90";
}
// XP2 pending 0x21ee7e0
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21ee7e0: add    rdi,0x28
    0x21ee7e4: test   rsi,rsi
    0x21ee7e7: je     21ee7ee
    0x21ee7e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee7ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee7e0";
}
// XP2 pending 0x2287c70
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c70: mov    QWORD PTR [rdi+0x30],rsi
    0x2287c74: ret
    */
    throw "TODO: reconstruct 0x2287c70";
}
// XP2 pending 0x231b0d0
void GameCore::Definition::Building_YieldChangeBonusWithPower::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0d0: ret
    */
    throw "TODO: reconstruct 0x231b0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder
// XP2 pending 0x21ee800
GameCore::Definition::Building_YieldChangeBonusWithPower * GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee800: push   r14
    0x21ee802: push   rbx
    0x21ee803: push   rax
    0x21ee804: mov    r14,rdi
    0x21ee807: mov    edi,0x38
    0x21ee80c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee811: mov    rbx,rax
    0x21ee814: xorps  xmm0,xmm0
    0x21ee817: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee81b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee81f: movaps XMMWORD PTR [rbx],xmm0
    0x21ee822: mov    QWORD PTR [rbx+0x30],0x0
    0x21ee82a: mov    rdi,rbx
    0x21ee82d: call   1e14350 <GameCore::Definition::Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower()@plt>
    0x21ee832: mov    rax,QWORD PTR [r14]
    0x21ee835: xor    esi,esi
    0x21ee837: mov    rdi,r14
    0x21ee83a: call   QWORD PTR [rax+0xf8]
    0x21ee840: mov    rdi,rbx
    0x21ee843: mov    esi,eax
    0x21ee845: call   1e22e90 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetDatabaseRowId(int)@plt>
    0x21ee84a: mov    rax,QWORD PTR [r14]
    0x21ee84d: mov    esi,0x1
    0x21ee852: mov    rdi,r14
    0x21ee855: call   QWORD PTR [rax+0xe8]
    0x21ee85b: mov    rdi,rbx
    0x21ee85e: mov    rsi,rax
    0x21ee861: call   1e85c50 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetBuildingType(char const*)@plt>
    0x21ee866: mov    rax,QWORD PTR [r14]
    0x21ee869: mov    esi,0x2
    0x21ee86e: mov    rdi,r14
    0x21ee871: call   QWORD PTR [rax+0xf8]
    0x21ee877: mov    rdi,rbx
    0x21ee87a: mov    esi,eax
    0x21ee87c: call   1e0c3a0 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldChange(int)@plt>
    0x21ee881: mov    rax,QWORD PTR [r14]
    0x21ee884: mov    esi,0x3
    0x21ee889: mov    rdi,r14
    0x21ee88c: call   QWORD PTR [rax+0xe8]
    0x21ee892: mov    rdi,rbx
    0x21ee895: mov    rsi,rax
    0x21ee898: call   1f8cf60 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldType(char const*)@plt>
    0x21ee89d: mov    rax,rbx
    0x21ee8a0: add    rsp,0x8
    0x21ee8a4: pop    rbx
    0x21ee8a5: pop    r14
    0x21ee8a7: ret
    0x21ee8a8: mov    r14,rax
    0x21ee8ab: mov    rdi,rbx
    0x21ee8ae: call   1e79f60 <operator delete(void*)@plt>
    0x21ee8b3: mov    rdi,r14
    0x21ee8b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee800";
}
// XP2 pending 0x21ee8c0
const char * GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee8c0: lea    rax,[rip+0xc492a8]        # 2e37b6f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f4f>
    0x21ee8c7: ret
    */
    throw "TODO: reconstruct 0x21ee8c0";
}
// XP2 pending 0x21ee8d0
const char * GameCore::Definition::Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee8d0: lea    rax,[rip+0xc492d1]        # 2e37ba8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f88>
    0x21ee8d7: ret
    */
    throw "TODO: reconstruct 0x21ee8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder
// XP2 pending 0x2287c20
const char * GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287c20: lea    rax,[rip+0xbbfa2f]        # 2e47656 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11a36>
    0x2287c27: ret
    */
    throw "TODO: reconstruct 0x2287c20";
}
// XP2 pending 0x2287c60
void GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c60: jmp    1e81f00 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x2287c60";
}
#endif // XP2 scaffold
