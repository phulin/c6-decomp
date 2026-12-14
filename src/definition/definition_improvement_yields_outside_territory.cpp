
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldsOutsideTerritory
// XP2 pending 0x223d8b0
GameCore::Definition::Improvement_YieldsOutsideTerritory::Improvement_YieldsOutsideTerritory() {
    /* XP2 assembly
    0x223d8b0: push   r14
    0x223d8b2: push   rbx
    0x223d8b3: push   rax
    0x223d8b4: mov    rbx,rdi
    0x223d8b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d8bc: mov    rax,QWORD PTR [rip+0x18de24d]        # 3b1bb10 <vtable for GameCore::Definition::Improvement_YieldsOutsideTerritory+0xf5da8>
    0x223d8c3: add    rax,0x10
    0x223d8c7: mov    QWORD PTR [rbx],rax
    0x223d8ca: lea    rdi,[rbx+0x20]
    0x223d8ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d8d3: add    rsp,0x8
    0x223d8d7: pop    rbx
    0x223d8d8: pop    r14
    0x223d8da: ret
    0x223d8db: mov    r14,rax
    0x223d8de: mov    rdi,rbx
    0x223d8e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d8e6: mov    rdi,r14
    0x223d8e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223d8b0";
}
// XP2 pending 0x227da70
GameCore::Definition::Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory() {
    /* XP2 assembly
    0x227da70: push   rbx
    0x227da71: mov    rbx,rdi
    0x227da74: mov    rax,QWORD PTR [rip+0x189e095]        # 3b1bb10 <vtable for GameCore::Definition::Improvement_YieldsOutsideTerritory+0xf5da8>
    0x227da7b: add    rax,0x10
    0x227da7f: mov    QWORD PTR [rbx],rax
    0x227da82: lea    rdi,[rbx+0x20]
    0x227da86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227da8b: mov    rdi,rbx
    0x227da8e: pop    rbx
    0x227da8f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227da70";
}
// XP2 pending 0x227daa0
GameCore::Definition::Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory() {
    /* XP2 assembly
    0x227daa0: push   rbx
    0x227daa1: mov    rbx,rdi
    0x227daa4: call   1e469e0 <GameCore::Definition::Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory()@plt>
    0x227daa9: mov    rdi,rbx
    0x227daac: pop    rbx
    0x227daad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227daa0";
}
// XP2 pending 0x223d8f0
void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223d8f0: mov    DWORD PTR [rdi+0x10],esi
    0x223d8f3: ret
    */
    throw "TODO: reconstruct 0x223d8f0";
}
// XP2 pending 0x22e1740
void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e1740: mov    DWORD PTR [rdi+0x14],esi
    0x22e1743: ret
    */
    throw "TODO: reconstruct 0x22e1740";
}
// XP2 pending 0x22e1c70
uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeHash() const {
    /* XP2 assembly
    0x22e1c70: mov    eax,DWORD PTR [rdi+0x18]
    0x22e1c73: ret
    */
    throw "TODO: reconstruct 0x22e1c70";
}
// XP2 pending 0x231cc50
const char * GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeName() const {
    /* XP2 assembly
    0x231cc50: add    rdi,0x20
    0x231cc54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231cc50";
}
// XP2 pending 0x2201190
void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2201190: push   r14
    0x2201192: push   rbx
    0x2201193: push   rax
    0x2201194: mov    rbx,rsi
    0x2201197: mov    r14,rdi
    0x220119a: lea    rdi,[r14+0x20]
    0x220119e: test   rbx,rbx
    0x22011a1: je     22011b5
    0x22011a3: mov    rsi,rbx
    0x22011a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22011ab: mov    rdi,rbx
    0x22011ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22011b3: jmp    22011bc
    0x22011b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22011ba: xor    eax,eax
    0x22011bc: mov    DWORD PTR [r14+0x18],eax
    0x22011c0: add    rsp,0x8
    0x22011c4: pop    rbx
    0x22011c5: pop    r14
    0x22011c7: ret
    */
    throw "TODO: reconstruct 0x2201190";
}
// XP2 pending 0x231cc20
void GameCore::Definition::Improvement_YieldsOutsideTerritory::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cc20: push   r14
    0x231cc22: push   rbx
    0x231cc23: push   rax
    0x231cc24: mov    r14,rsi
    0x231cc27: mov    rbx,rdi
    0x231cc2a: call   1f0a1e0 <GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeName() const@plt>
    0x231cc2f: mov    rdi,rbx
    0x231cc32: mov    rsi,r14
    0x231cc35: mov    rdx,rax
    0x231cc38: add    rsp,0x8
    0x231cc3c: pop    rbx
    0x231cc3d: pop    r14
    0x231cc3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cc20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder
// XP2 pending 0x22011d0
GameCore::Definition::Improvement_YieldsOutsideTerritory * GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22011d0: push   r14
    0x22011d2: push   rbx
    0x22011d3: push   rax
    0x22011d4: mov    r14,rdi
    0x22011d7: mov    edi,0x28
    0x22011dc: call   1e72570 <operator new(unsigned long)@plt>
    0x22011e1: mov    rbx,rax
    0x22011e4: xorps  xmm0,xmm0
    0x22011e7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22011eb: movaps XMMWORD PTR [rbx],xmm0
    0x22011ee: mov    QWORD PTR [rbx+0x20],0x0
    0x22011f6: mov    rdi,rbx
    0x22011f9: call   1fb39d0 <GameCore::Definition::Improvement_YieldsOutsideTerritory::Improvement_YieldsOutsideTerritory()@plt>
    0x22011fe: mov    rax,QWORD PTR [r14]
    0x2201201: xor    esi,esi
    0x2201203: mov    rdi,r14
    0x2201206: call   QWORD PTR [rax+0xf8]
    0x220120c: mov    rdi,rbx
    0x220120f: mov    esi,eax
    0x2201211: call   1e59470 <GameCore::Definition::Improvement_YieldsOutsideTerritory::SetDatabaseRowId(int)@plt>
    0x2201216: mov    rax,QWORD PTR [r14]
    0x2201219: mov    esi,0x1
    0x220121e: mov    rdi,r14
    0x2201221: call   QWORD PTR [rax+0xe8]
    0x2201227: mov    rdi,rbx
    0x220122a: mov    rsi,rax
    0x220122d: call   1e20590 <GameCore::Definition::Improvement_YieldsOutsideTerritory::SetImprovementType(char const*)@plt>
    0x2201232: mov    rax,rbx
    0x2201235: add    rsp,0x8
    0x2201239: pop    rbx
    0x220123a: pop    r14
    0x220123c: ret
    0x220123d: mov    r14,rax
    0x2201240: mov    rdi,rbx
    0x2201243: call   1e79f60 <operator delete(void*)@plt>
    0x2201248: mov    rdi,r14
    0x220124b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22011d0";
}
// XP2 pending 0x2201250
const char * GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201250: lea    rax,[rip+0xc3c661]        # 2e3d8b8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7c98>
    0x2201257: ret
    */
    throw "TODO: reconstruct 0x2201250";
}
// XP2 pending 0x2201260
const char * GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201260: lea    rax,[rip+0xc3c68b]        # 2e3d8f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7cd2>
    0x2201267: ret
    */
    throw "TODO: reconstruct 0x2201260";
}
#endif // XP2 scaffold
