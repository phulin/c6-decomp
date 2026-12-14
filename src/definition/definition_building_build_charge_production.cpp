
#if 0 // XP2 scaffold
// GameCore::Definition::Building_BuildChargeProduction
// XP2 pending 0x2226eb0
GameCore::Definition::Building_BuildChargeProduction::Building_BuildChargeProduction() {
    /* XP2 assembly
    0x2226eb0: push   r15
    0x2226eb2: push   r14
    0x2226eb4: push   rbx
    0x2226eb5: mov    rbx,rdi
    0x2226eb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226ebd: mov    rax,QWORD PTR [rip+0x18ed97c]        # 3b14840 <vtable for GameCore::Definition::Building_BuildChargeProduction+0xf0c18>
    0x2226ec4: add    rax,0x10
    0x2226ec8: mov    QWORD PTR [rbx],rax
    0x2226ecb: lea    r14,[rbx+0x20]
    0x2226ecf: mov    rdi,r14
    0x2226ed2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226ed7: lea    rdi,[rbx+0x28]
    0x2226edb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226ee0: pop    rbx
    0x2226ee1: pop    r14
    0x2226ee3: pop    r15
    0x2226ee5: ret
    0x2226ee6: mov    r15,rax
    0x2226ee9: mov    rdi,r14
    0x2226eec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226ef1: jmp    2226ef6
    0x2226ef3: mov    r15,rax
    0x2226ef6: mov    rdi,rbx
    0x2226ef9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226efe: mov    rdi,r15
    0x2226f01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226eb0";
}
// XP2 pending 0x22794a0
GameCore::Definition::Building_BuildChargeProduction::~Building_BuildChargeProduction() {
    /* XP2 assembly
    0x22794a0: push   rbx
    0x22794a1: mov    rbx,rdi
    0x22794a4: mov    rax,QWORD PTR [rip+0x189b395]        # 3b14840 <vtable for GameCore::Definition::Building_BuildChargeProduction+0xf0c18>
    0x22794ab: add    rax,0x10
    0x22794af: mov    QWORD PTR [rbx],rax
    0x22794b2: lea    rdi,[rbx+0x28]
    0x22794b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22794bb: lea    rdi,[rbx+0x20]
    0x22794bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22794c4: mov    rdi,rbx
    0x22794c7: pop    rbx
    0x22794c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22794a0";
}
// XP2 pending 0x22794d0
GameCore::Definition::Building_BuildChargeProduction::~Building_BuildChargeProduction() {
    /* XP2 assembly
    0x22794d0: push   rbx
    0x22794d1: mov    rbx,rdi
    0x22794d4: call   1f207f0 <GameCore::Definition::Building_BuildChargeProduction::~Building_BuildChargeProduction()@plt>
    0x22794d9: mov    rdi,rbx
    0x22794dc: pop    rbx
    0x22794dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22794d0";
}
// XP2 pending 0x2226f10
void GameCore::Definition::Building_BuildChargeProduction::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2226f10: mov    DWORD PTR [rdi+0x10],esi
    0x2226f13: ret
    */
    throw "TODO: reconstruct 0x2226f10";
}
// XP2 pending 0x22b11d0
void GameCore::Definition::Building_BuildChargeProduction::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b11d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b11d3: ret
    */
    throw "TODO: reconstruct 0x22b11d0";
}
// XP2 pending 0x21eda60
void GameCore::Definition::Building_BuildChargeProduction::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21eda60: add    rdi,0x20
    0x21eda64: test   rsi,rsi
    0x21eda67: je     21eda6e
    0x21eda69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eda6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21eda60";
}
// XP2 pending 0x2226f20
void GameCore::Definition::Building_BuildChargeProduction::SetPercentProductionPerCharge(int32 percentProductionPerCharge) {
    /* XP2 assembly
    0x2226f20: mov    DWORD PTR [rdi+0x18],esi
    0x2226f23: ret
    */
    throw "TODO: reconstruct 0x2226f20";
}
// XP2 pending 0x21eda80
void GameCore::Definition::Building_BuildChargeProduction::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21eda80: add    rdi,0x28
    0x21eda84: test   rsi,rsi
    0x21eda87: je     21eda8e
    0x21eda89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eda8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21eda80";
}
// XP2 pending 0x231aff0
void GameCore::Definition::Building_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aff0: ret
    */
    throw "TODO: reconstruct 0x231aff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_BuildChargeProductionCollectionBuilder
// XP2 pending 0x21edaa0
GameCore::Definition::Building_BuildChargeProduction * GameCore::Definition::Building_BuildChargeProductionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edaa0: push   r14
    0x21edaa2: push   rbx
    0x21edaa3: push   rax
    0x21edaa4: mov    r14,rdi
    0x21edaa7: mov    edi,0x30
    0x21edaac: call   1e72570 <operator new(unsigned long)@plt>
    0x21edab1: mov    rbx,rax
    0x21edab4: xorps  xmm0,xmm0
    0x21edab7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21edabb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21edabf: movaps XMMWORD PTR [rbx],xmm0
    0x21edac2: mov    rdi,rbx
    0x21edac5: call   1e3d7a0 <GameCore::Definition::Building_BuildChargeProduction::Building_BuildChargeProduction()@plt>
    0x21edaca: mov    rax,QWORD PTR [r14]
    0x21edacd: xor    esi,esi
    0x21edacf: mov    rdi,r14
    0x21edad2: call   QWORD PTR [rax+0xf8]
    0x21edad8: mov    rdi,rbx
    0x21edadb: mov    esi,eax
    0x21edadd: call   1e00f20 <GameCore::Definition::Building_BuildChargeProduction::SetDatabaseRowId(int)@plt>
    0x21edae2: mov    rax,QWORD PTR [r14]
    0x21edae5: mov    esi,0x1
    0x21edaea: mov    rdi,r14
    0x21edaed: call   QWORD PTR [rax+0xe8]
    0x21edaf3: mov    rdi,rbx
    0x21edaf6: mov    rsi,rax
    0x21edaf9: call   1e1ca40 <GameCore::Definition::Building_BuildChargeProduction::SetBuildingType(char const*)@plt>
    0x21edafe: mov    rax,QWORD PTR [r14]
    0x21edb01: mov    esi,0x2
    0x21edb06: mov    rdi,r14
    0x21edb09: call   QWORD PTR [rax+0xf8]
    0x21edb0f: mov    rdi,rbx
    0x21edb12: mov    esi,eax
    0x21edb14: call   1e6b480 <GameCore::Definition::Building_BuildChargeProduction::SetPercentProductionPerCharge(int)@plt>
    0x21edb19: mov    rax,QWORD PTR [r14]
    0x21edb1c: mov    esi,0x3
    0x21edb21: mov    rdi,r14
    0x21edb24: call   QWORD PTR [rax+0xe8]
    0x21edb2a: mov    rdi,rbx
    0x21edb2d: mov    rsi,rax
    0x21edb30: call   1fb0e00 <GameCore::Definition::Building_BuildChargeProduction::SetUnitType(char const*)@plt>
    0x21edb35: mov    rax,rbx
    0x21edb38: add    rsp,0x8
    0x21edb3c: pop    rbx
    0x21edb3d: pop    r14
    0x21edb3f: ret
    0x21edb40: mov    r14,rax
    0x21edb43: mov    rdi,rbx
    0x21edb46: call   1e79f60 <operator delete(void*)@plt>
    0x21edb4b: mov    rdi,r14
    0x21edb4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21edaa0";
}
// XP2 pending 0x21edb60
const char * GameCore::Definition::Building_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21edb60: lea    rax,[rip+0xc499d6]        # 2e3753d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x191d>
    0x21edb67: ret
    */
    throw "TODO: reconstruct 0x21edb60";
}
// XP2 pending 0x21edb70
const char * GameCore::Definition::Building_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21edb70: lea    rax,[rip+0xc499fb]        # 2e37572 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1952>
    0x21edb77: ret
    */
    throw "TODO: reconstruct 0x21edb70";
}
#endif // XP2 scaffold
