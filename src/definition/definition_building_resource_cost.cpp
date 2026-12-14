
#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCost
// XP2 pending 0x2227590
GameCore::Definition::Building_ResourceCost::Building_ResourceCost() {
    /* XP2 assembly
    0x2227590: push   r15
    0x2227592: push   r14
    0x2227594: push   rbx
    0x2227595: mov    rbx,rdi
    0x2227598: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222759d: mov    rax,QWORD PTR [rip+0x18f8bc4]        # 3b20168 <vtable for GameCore::Definition::Building_ResourceCost+0xfc440>
    0x22275a4: add    rax,0x10
    0x22275a8: mov    QWORD PTR [rbx],rax
    0x22275ab: lea    r14,[rbx+0x20]
    0x22275af: mov    rdi,r14
    0x22275b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22275b7: lea    rdi,[rbx+0x28]
    0x22275bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22275c0: pop    rbx
    0x22275c1: pop    r14
    0x22275c3: pop    r15
    0x22275c5: ret
    0x22275c6: mov    r15,rax
    0x22275c9: mov    rdi,r14
    0x22275cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22275d1: jmp    22275d6
    0x22275d3: mov    r15,rax
    0x22275d6: mov    rdi,rbx
    0x22275d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22275de: mov    rdi,r15
    0x22275e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2227590";
}
// XP2 pending 0x2279630
GameCore::Definition::Building_ResourceCost::~Building_ResourceCost() {
    /* XP2 assembly
    0x2279630: push   rbx
    0x2279631: mov    rbx,rdi
    0x2279634: mov    rax,QWORD PTR [rip+0x18a6b2d]        # 3b20168 <vtable for GameCore::Definition::Building_ResourceCost+0xfc440>
    0x227963b: add    rax,0x10
    0x227963f: mov    QWORD PTR [rbx],rax
    0x2279642: lea    rdi,[rbx+0x28]
    0x2279646: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227964b: lea    rdi,[rbx+0x20]
    0x227964f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279654: mov    rdi,rbx
    0x2279657: pop    rbx
    0x2279658: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279630";
}
// XP2 pending 0x2279660
GameCore::Definition::Building_ResourceCost::~Building_ResourceCost() {
    /* XP2 assembly
    0x2279660: push   rbx
    0x2279661: mov    rbx,rdi
    0x2279664: call   1f645c0 <GameCore::Definition::Building_ResourceCost::~Building_ResourceCost()@plt>
    0x2279669: mov    rdi,rbx
    0x227966c: pop    rbx
    0x227966d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279660";
}
// XP2 pending 0x2287a80
int32 GameCore::Definition::Building_ResourceCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287a80: mov    eax,DWORD PTR [rdi+0x10]
    0x2287a83: ret
    */
    throw "TODO: reconstruct 0x2287a80";
}
// XP2 pending 0x22275f0
void GameCore::Definition::Building_ResourceCost::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22275f0: mov    DWORD PTR [rdi+0x10],esi
    0x22275f3: ret
    */
    throw "TODO: reconstruct 0x22275f0";
}
// XP2 pending 0x22b1dd0
void GameCore::Definition::Building_ResourceCost::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b1dd0: mov    DWORD PTR [rdi+0x14],esi
    0x22b1dd3: ret
    */
    throw "TODO: reconstruct 0x22b1dd0";
}
// XP2 pending 0x21ee100
void GameCore::Definition::Building_ResourceCost::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee100: add    rdi,0x20
    0x21ee104: test   rsi,rsi
    0x21ee107: je     21ee10e
    0x21ee109: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee10e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee100";
}
// XP2 pending 0x2227600
void GameCore::Definition::Building_ResourceCost::SetPerTurnMaintenanceCost(int32 perTurnMaintenanceCost) {
    /* XP2 assembly
    0x2227600: mov    DWORD PTR [rdi+0x18],esi
    0x2227603: ret
    */
    throw "TODO: reconstruct 0x2227600";
}
// XP2 pending 0x21ee120
void GameCore::Definition::Building_ResourceCost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x21ee120: add    rdi,0x28
    0x21ee124: test   rsi,rsi
    0x21ee127: je     21ee12e
    0x21ee129: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee12e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ee120";
}
// XP2 pending 0x2227610
void GameCore::Definition::Building_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    /* XP2 assembly
    0x2227610: mov    DWORD PTR [rdi+0x1c],esi
    0x2227613: ret
    */
    throw "TODO: reconstruct 0x2227610";
}
// XP2 pending 0x2287aa0
void GameCore::Definition::Building_ResourceCost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287aa0: mov    QWORD PTR [rdi+0x30],rsi
    0x2287aa4: ret
    */
    throw "TODO: reconstruct 0x2287aa0";
}
// XP2 pending 0x2287ad0
void GameCore::Definition::Building_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2287ad0: mov    QWORD PTR [rdi+0x38],rsi
    0x2287ad4: ret
    */
    throw "TODO: reconstruct 0x2287ad0";
}
// XP2 pending 0x231b030
void GameCore::Definition::Building_ResourceCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b030: ret
    */
    throw "TODO: reconstruct 0x231b030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder
// XP2 pending 0x2287a50
const char * GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287a50: lea    rax,[rip+0xbbf836]        # 2e4728d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1166d>
    0x2287a57: ret
    */
    throw "TODO: reconstruct 0x2287a50";
}
// XP2 pending 0x2287a90
void GameCore::Definition::Building_ResourceCostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287a90: jmp    1ea0aa0 <GameCore::Definition::Building_ResourceCost::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x2287a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCostCollectionBuilder
// XP2 pending 0x21ee140
GameCore::Definition::Building_ResourceCost * GameCore::Definition::Building_ResourceCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee140: push   r14
    0x21ee142: push   rbx
    0x21ee143: push   rax
    0x21ee144: mov    r14,rdi
    0x21ee147: mov    edi,0x40
    0x21ee14c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee151: mov    rbx,rax
    0x21ee154: xorps  xmm0,xmm0
    0x21ee157: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21ee15b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee15f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee163: movaps XMMWORD PTR [rbx],xmm0
    0x21ee166: mov    rdi,rbx
    0x21ee169: call   1e78710 <GameCore::Definition::Building_ResourceCost::Building_ResourceCost()@plt>
    0x21ee16e: mov    rax,QWORD PTR [r14]
    0x21ee171: xor    esi,esi
    0x21ee173: mov    rdi,r14
    0x21ee176: call   QWORD PTR [rax+0xf8]
    0x21ee17c: mov    rdi,rbx
    0x21ee17f: mov    esi,eax
    0x21ee181: call   1f31d60 <GameCore::Definition::Building_ResourceCost::SetDatabaseRowId(int)@plt>
    0x21ee186: mov    rax,QWORD PTR [r14]
    0x21ee189: mov    esi,0x1
    0x21ee18e: mov    rdi,r14
    0x21ee191: call   QWORD PTR [rax+0xe8]
    0x21ee197: mov    rdi,rbx
    0x21ee19a: mov    rsi,rax
    0x21ee19d: call   1e4c7d0 <GameCore::Definition::Building_ResourceCost::SetBuildingType(char const*)@plt>
    0x21ee1a2: mov    rax,QWORD PTR [r14]
    0x21ee1a5: mov    esi,0x2
    0x21ee1aa: mov    rdi,r14
    0x21ee1ad: call   QWORD PTR [rax+0xf8]
    0x21ee1b3: mov    rdi,rbx
    0x21ee1b6: mov    esi,eax
    0x21ee1b8: call   1ea1860 <GameCore::Definition::Building_ResourceCost::SetPerTurnMaintenanceCost(int)@plt>
    0x21ee1bd: mov    rax,QWORD PTR [r14]
    0x21ee1c0: mov    esi,0x3
    0x21ee1c5: mov    rdi,r14
    0x21ee1c8: call   QWORD PTR [rax+0xe8]
    0x21ee1ce: mov    rdi,rbx
    0x21ee1d1: mov    rsi,rax
    0x21ee1d4: call   1e2a8b0 <GameCore::Definition::Building_ResourceCost::SetResourceType(char const*)@plt>
    0x21ee1d9: mov    rax,QWORD PTR [r14]
    0x21ee1dc: mov    esi,0x4
    0x21ee1e1: mov    rdi,r14
    0x21ee1e4: call   QWORD PTR [rax+0xf8]
    0x21ee1ea: mov    rdi,rbx
    0x21ee1ed: mov    esi,eax
    0x21ee1ef: call   1e426e0 <GameCore::Definition::Building_ResourceCost::SetStartProductionCost(int)@plt>
    0x21ee1f4: mov    rax,rbx
    0x21ee1f7: add    rsp,0x8
    0x21ee1fb: pop    rbx
    0x21ee1fc: pop    r14
    0x21ee1fe: ret
    0x21ee1ff: mov    r14,rax
    0x21ee202: mov    rdi,rbx
    0x21ee205: call   1e79f60 <operator delete(void*)@plt>
    0x21ee20a: mov    rdi,r14
    0x21ee20d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ee140";
}
// XP2 pending 0x21ee220
const char * GameCore::Definition::Building_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee220: lea    rax,[rip+0xc49647]        # 2e3786e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c4e>
    0x21ee227: ret
    */
    throw "TODO: reconstruct 0x21ee220";
}
// XP2 pending 0x21ee230
const char * GameCore::Definition::Building_ResourceCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee230: lea    rax,[rip+0xc49663]        # 2e3789a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c7a>
    0x21ee237: ret
    */
    throw "TODO: reconstruct 0x21ee230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder
// XP2 pending 0x2287ab0
const char * GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287ab0: lea    rax,[rip+0xbbf879]        # 2e47330 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11710>
    0x2287ab7: ret
    */
    throw "TODO: reconstruct 0x2287ab0";
}
// XP2 pending 0x2287ac0
void GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2287ac0: jmp    1f9aee0 <GameCore::Definition::Building_ResourceCost::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2287ac0";
}
#endif // XP2 scaffold
