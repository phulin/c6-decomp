
#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2
// XP2 pending 0x2243880
GameCore::Definition::Project_XP2::Project_XP2() {
    /* XP2 assembly
    0x2243880: push   r15
    0x2243882: push   r14
    0x2243884: push   r12
    0x2243886: push   rbx
    0x2243887: push   rax
    0x2243888: mov    rbx,rdi
    0x224388b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243890: mov    rax,QWORD PTR [rip+0x18cfa61]        # 3b132f8 <vtable for GameCore::Definition::Project_XP2+0xec950>
    0x2243897: add    rax,0x10
    0x224389b: mov    QWORD PTR [rbx],rax
    0x224389e: lea    rdi,[rbx+0x2c]
    0x22438a2: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22438a7: lea    r14,[rbx+0x38]
    0x22438ab: mov    rdi,r14
    0x22438ae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22438b3: lea    r12,[rbx+0x40]
    0x22438b7: mov    rdi,r12
    0x22438ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22438bf: lea    rdi,[rbx+0x50]
    0x22438c3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22438c8: lea    rdi,[rbx+0x61]
    0x22438cc: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22438d1: lea    rdi,[rbx+0x68]
    0x22438d5: call   1e93fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::DefinitionReferenceCollection()@plt>
    0x22438da: add    rbx,0x88
    0x22438e1: mov    rdi,rbx
    0x22438e4: add    rsp,0x8
    0x22438e8: pop    rbx
    0x22438e9: pop    r12
    0x22438eb: pop    r14
    0x22438ed: pop    r15
    0x22438ef: jmp    1f002a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::DefinitionReferenceCollection()@plt>
    0x22438f4: mov    r15,rax
    0x22438f7: mov    rdi,r12
    0x22438fa: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22438ff: jmp    2243904
    0x2243901: mov    r15,rax
    0x2243904: mov    rdi,r14
    0x2243907: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224390c: jmp    2243911
    0x224390e: mov    r15,rax
    0x2243911: mov    rdi,rbx
    0x2243914: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243919: mov    rdi,r15
    0x224391c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243880";
}
// XP2 pending 0x227ee60
GameCore::Definition::Project_XP2::~Project_XP2() {
    /* XP2 assembly
    0x227ee60: push   rbx
    0x227ee61: mov    rbx,rdi
    0x227ee64: mov    rax,QWORD PTR [rip+0x189448d]        # 3b132f8 <vtable for GameCore::Definition::Project_XP2+0xec950>
    0x227ee6b: add    rax,0x10
    0x227ee6f: mov    QWORD PTR [rbx],rax
    0x227ee72: lea    rdi,[rbx+0x88]
    0x227ee79: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x227ee7e: lea    rdi,[rbx+0x68]
    0x227ee82: call   1e8c390 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::~DefinitionReferenceCollection()@plt>
    0x227ee87: lea    rdi,[rbx+0x50]
    0x227ee8b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ee90: lea    rdi,[rbx+0x40]
    0x227ee94: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ee99: lea    rdi,[rbx+0x38]
    0x227ee9d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227eea2: mov    rdi,rbx
    0x227eea5: pop    rbx
    0x227eea6: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ee60";
}
// XP2 pending 0x227eeb0
GameCore::Definition::Project_XP2::~Project_XP2() {
    /* XP2 assembly
    0x227eeb0: push   rbx
    0x227eeb1: mov    rbx,rdi
    0x227eeb4: call   1f79720 <GameCore::Definition::Project_XP2::~Project_XP2()@plt>
    0x227eeb9: mov    rdi,rbx
    0x227eebc: pop    rbx
    0x227eebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227eeb0";
}
// XP2 pending 0x229ba20
int32 GameCore::Definition::Project_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229ba20: mov    eax,DWORD PTR [rdi+0x10]
    0x229ba23: ret
    */
    throw "TODO: reconstruct 0x229ba20";
}
// XP2 pending 0x2243930
void GameCore::Definition::Project_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2243930: mov    DWORD PTR [rdi+0x10],esi
    0x2243933: ret
    */
    throw "TODO: reconstruct 0x2243930";
}
// XP2 pending 0x22f32b0
void GameCore::Definition::Project_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f32b0: mov    DWORD PTR [rdi+0x14],esi
    0x22f32b3: ret
    */
    throw "TODO: reconstruct 0x22f32b0";
}
// XP2 pending 0x231d6b0
const char * GameCore::Definition::Project_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231d6b0: add    rdi,0x38
    0x231d6b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d6b0";
}
// XP2 pending 0x21d6190
const char * GameCore::Definition::Project_XP2::GetCreateBuilding() const {
    /* XP2 assembly
    0x21d6190: push   rbx
    0x21d6191: mov    rbx,rdi
    0x21d6194: add    rbx,0x40
    0x21d6198: mov    rdi,rbx
    0x21d619b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x21d61a0: test   al,al
    0x21d61a2: je     21d61b5
    0x21d61a4: mov    rdi,rbx
    0x21d61a7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x21d61ac: mov    rdi,rax
    0x21d61af: pop    rbx
    0x21d61b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21d61b5: xor    eax,eax
    0x21d61b7: pop    rbx
    0x21d61b8: ret
    */
    throw "TODO: reconstruct 0x21d6190";
}
// XP2 pending 0x2207020
void GameCore::Definition::Project_XP2::SetCreateBuilding(const char * createBuilding) {
    /* XP2 assembly
    0x2207020: push   r15
    0x2207022: push   r14
    0x2207024: push   rbx
    0x2207025: sub    rsp,0x10
    0x2207029: mov    rbx,rsi
    0x220702c: mov    r14,rdi
    0x220702f: test   rbx,rbx
    0x2207032: je     2207064
    0x2207034: lea    r15,[rsp+0x8]
    0x2207039: mov    rdi,r15
    0x220703c: mov    rsi,rbx
    0x220703f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2207044: lea    rdi,[r14+0x40]
    0x2207048: mov    rsi,r15
    0x220704b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2207050: lea    rdi,[rsp+0x8]
    0x2207055: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220705a: mov    rdi,rbx
    0x220705d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2207062: jmp    220706f
    0x2207064: lea    rdi,[r14+0x40]
    0x2207068: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220706d: xor    eax,eax
    0x220706f: mov    DWORD PTR [r14+0x1c],eax
    0x2207073: add    rsp,0x10
    0x2207077: pop    rbx
    0x2207078: pop    r14
    0x220707a: pop    r15
    0x220707c: ret
    0x220707d: mov    rbx,rax
    0x2207080: lea    rdi,[rsp+0x8]
    0x2207085: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220708a: mov    rdi,rbx
    0x220708d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207020";
}
// XP2 pending 0x2243940
void GameCore::Definition::Project_XP2::SetIsFullyPoweredWhileActive(const GameCore::Optional<bool> & fullyPoweredWhileActive) {
    /* XP2 assembly
    0x2243940: add    rdi,0x61
    0x2243944: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2243940";
}
// XP2 pending 0x2243950
void GameCore::Definition::Project_XP2::SetMaxSimultaneousInstances(const GameCore::Optional<int> & maxSimultaneousInstances) {
    /* XP2 assembly
    0x2243950: add    rdi,0x2c
    0x2243954: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2243950";
}
// XP2 pending 0x22070a0
void GameCore::Definition::Project_XP2::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x22070a0: push   r14
    0x22070a2: push   rbx
    0x22070a3: push   rax
    0x22070a4: mov    rbx,rsi
    0x22070a7: mov    r14,rdi
    0x22070aa: lea    rdi,[r14+0x38]
    0x22070ae: test   rbx,rbx
    0x22070b1: je     22070c5
    0x22070b3: mov    rsi,rbx
    0x22070b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22070bb: mov    rdi,rbx
    0x22070be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22070c3: jmp    22070cc
    0x22070c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22070ca: xor    eax,eax
    0x22070cc: mov    DWORD PTR [r14+0x18],eax
    0x22070d0: add    rsp,0x8
    0x22070d4: pop    rbx
    0x22070d5: pop    r14
    0x22070d7: ret
    */
    throw "TODO: reconstruct 0x22070a0";
}
// XP2 pending 0x2243960
void GameCore::Definition::Project_XP2::SetReligiousPressureModifier(int32 religiousPressureModifier) {
    /* XP2 assembly
    0x2243960: mov    DWORD PTR [rdi+0x24],esi
    0x2243963: ret
    */
    throw "TODO: reconstruct 0x2243960";
}
// XP2 pending 0x22070e0
void GameCore::Definition::Project_XP2::SetRequiredBuilding(const char * requiredBuilding) {
    /* XP2 assembly
    0x22070e0: push   r15
    0x22070e2: push   r14
    0x22070e4: push   rbx
    0x22070e5: sub    rsp,0x10
    0x22070e9: mov    rbx,rsi
    0x22070ec: mov    r14,rdi
    0x22070ef: test   rbx,rbx
    0x22070f2: je     2207124
    0x22070f4: lea    r15,[rsp+0x8]
    0x22070f9: mov    rdi,r15
    0x22070fc: mov    rsi,rbx
    0x22070ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2207104: lea    rdi,[r14+0x50]
    0x2207108: mov    rsi,r15
    0x220710b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2207110: lea    rdi,[rsp+0x8]
    0x2207115: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220711a: mov    rdi,rbx
    0x220711d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2207122: jmp    220712f
    0x2207124: lea    rdi,[r14+0x50]
    0x2207128: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220712d: xor    eax,eax
    0x220712f: mov    DWORD PTR [r14+0x20],eax
    0x2207133: add    rsp,0x10
    0x2207137: pop    rbx
    0x2207138: pop    r14
    0x220713a: pop    r15
    0x220713c: ret
    0x220713d: mov    rbx,rax
    0x2207140: lea    rdi,[rsp+0x8]
    0x2207145: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220714a: mov    rdi,rbx
    0x220714d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22070e0";
}
// XP2 pending 0x2243970
void GameCore::Definition::Project_XP2::SetRequiredPowerWhileActive(int32 requiredPowerWhileActive) {
    /* XP2 assembly
    0x2243970: mov    DWORD PTR [rdi+0x28],esi
    0x2243973: ret
    */
    throw "TODO: reconstruct 0x2243970";
}
// XP2 pending 0x2243980
void GameCore::Definition::Project_XP2::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    /* XP2 assembly
    0x2243980: mov    al,BYTE PTR [rdi+0x60]
    0x2243983: and    al,0xfe
    0x2243985: or     al,sil
    0x2243988: mov    BYTE PTR [rdi+0x60],al
    0x224398b: ret
    */
    throw "TODO: reconstruct 0x2243980";
}
// XP2 pending 0x21d61d0
const GameCore::Definition::Project_BuildingCostReferenceCollection & GameCore::Definition::Project_XP2::GetBuildingCostCollectionReference() const {
    /* XP2 assembly
    0x21d61d0: lea    rax,[rdi+0x68]
    0x21d61d4: ret
    */
    throw "TODO: reconstruct 0x21d61d0";
}
// XP2 pending 0x229bcf0
void GameCore::Definition::Project_XP2::SetBuildingCostCollectionReference(GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference) {
    /* XP2 assembly
    0x229bcf0: add    rdi,0x68
    0x229bcf4: jmp    1e0afa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>&&)@plt>
    */
    throw "TODO: reconstruct 0x229bcf0";
}
// XP2 pending 0x229bdb0
void GameCore::Definition::Project_XP2::SetCreateBuildingReference(const GameCore::Definition::Building * createBuildingReference) {
    /* XP2 assembly
    0x229bdb0: mov    QWORD PTR [rdi+0x80],rsi
    0x229bdb7: ret
    */
    throw "TODO: reconstruct 0x229bdb0";
}
// XP2 pending 0x21d60f0
const GameCore::Definition::EmergencyScoreSourceReferenceCollection & GameCore::Definition::Project_XP2::GetEmergencyScoreCollectionReference() const {
    /* XP2 assembly
    0x21d60f0: lea    rax,[rdi+0x88]
    0x21d60f7: ret
    */
    throw "TODO: reconstruct 0x21d60f0";
}
// XP2 pending 0x229bde0
void GameCore::Definition::Project_XP2::SetEmergencyScoreCollectionReference(GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    /* XP2 assembly
    0x229bde0: add    rdi,0x88
    0x229bde7: jmp    1e01ec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    */
    throw "TODO: reconstruct 0x229bde0";
}
// XP2 pending 0x229be10
void GameCore::Definition::Project_XP2::SetRequiredBuildingReference(const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229be10: mov    QWORD PTR [rdi+0xa0],rsi
    0x229be17: ret
    */
    throw "TODO: reconstruct 0x229be10";
}
// XP2 pending 0x231d680
void GameCore::Definition::Project_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d680: push   r14
    0x231d682: push   rbx
    0x231d683: push   rax
    0x231d684: mov    r14,rsi
    0x231d687: mov    rbx,rdi
    0x231d68a: call   1ebd220 <GameCore::Definition::Project_XP2::GetTypeName() const@plt>
    0x231d68f: mov    rdi,rbx
    0x231d692: mov    rsi,r14
    0x231d695: mov    rdx,rax
    0x231d698: add    rsp,0x8
    0x231d69c: pop    rbx
    0x231d69d: pop    r14
    0x231d69f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder
// XP2 pending 0x229b9f0
const char * GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b9f0: lea    rax,[rip+0xbb7723]        # 2e5311a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d4fa>
    0x229b9f7: ret
    */
    throw "TODO: reconstruct 0x229b9f0";
}
// XP2 pending 0x229bab0
void GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference) {
    /* XP2 assembly
    0x229bab0: jmp    1efb150 <GameCore::Definition::Project_XP2::SetBuildingCostCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>&&)@plt>
    */
    throw "TODO: reconstruct 0x229bab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2CollectionBuilder
// XP2 pending 0x2207160
GameCore::Definition::Project_XP2 * GameCore::Definition::Project_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207160: push   r15
    0x2207162: push   r14
    0x2207164: push   rbx
    0x2207165: sub    rsp,0x10
    0x2207169: mov    rbx,rdi
    0x220716c: mov    edi,0xa8
    0x2207171: call   1e72570 <operator new(unsigned long)@plt>
    0x2207176: mov    r14,rax
    0x2207179: xorps  xmm0,xmm0
    0x220717c: movaps XMMWORD PTR [r14+0x90],xmm0
    0x2207184: movaps XMMWORD PTR [r14+0x80],xmm0
    0x220718c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2207191: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2207196: movaps XMMWORD PTR [r14+0x50],xmm0
    0x220719b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22071a0: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22071a5: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22071aa: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22071af: movaps XMMWORD PTR [r14],xmm0
    0x22071b3: mov    QWORD PTR [r14+0xa0],0x0
    0x22071be: mov    rdi,r14
    0x22071c1: call   1e68400 <GameCore::Definition::Project_XP2::Project_XP2()@plt>
    0x22071c6: mov    rax,QWORD PTR [rbx]
    0x22071c9: xor    esi,esi
    0x22071cb: mov    rdi,rbx
    0x22071ce: call   QWORD PTR [rax+0xf8]
    0x22071d4: mov    rdi,r14
    0x22071d7: mov    esi,eax
    0x22071d9: call   1e489d0 <GameCore::Definition::Project_XP2::SetDatabaseRowId(int)@plt>
    0x22071de: mov    rax,QWORD PTR [rbx]
    0x22071e1: mov    esi,0x1
    0x22071e6: mov    rdi,rbx
    0x22071e9: call   QWORD PTR [rax+0xd0]
    0x22071ef: cmp    eax,0x5
    0x22071f2: jne    22071fb
    0x22071f4: xor    esi,esi
    0x22071f6: mov    rdi,r14
    0x22071f9: jmp    2207212
    0x22071fb: mov    rax,QWORD PTR [rbx]
    0x22071fe: mov    esi,0x1
    0x2207203: mov    rdi,rbx
    0x2207206: call   QWORD PTR [rax+0xe8]
    0x220720c: mov    rdi,r14
    0x220720f: mov    rsi,rax
    0x2207212: call   1ede340 <GameCore::Definition::Project_XP2::SetCreateBuilding(char const*)@plt>
    0x2207217: mov    rax,QWORD PTR [rbx]
    0x220721a: mov    esi,0x2
    0x220721f: mov    rdi,rbx
    0x2207222: call   QWORD PTR [rax+0xd0]
    0x2207228: cmp    eax,0x5
    0x220722b: jne    2207248
    0x220722d: mov    QWORD PTR [rsp+0x8],0x0
    0x2207236: mov    r15,rsp
    0x2207239: lea    rsi,[rsp+0x8]
    0x220723e: mov    rdi,r15
    0x2207241: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x2207246: jmp    220726c
    0x2207248: mov    rax,QWORD PTR [rbx]
    0x220724b: mov    esi,0x2
    0x2207250: mov    rdi,rbx
    0x2207253: call   QWORD PTR [rax+0xf0]
    0x2207259: mov    BYTE PTR [rsp],al
    0x220725c: lea    r15,[rsp+0x8]
    0x2207261: mov    rsi,rsp
    0x2207264: mov    rdi,r15
    0x2207267: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x220726c: mov    rdi,r14
    0x220726f: mov    rsi,r15
    0x2207272: call   1f3ca50 <GameCore::Definition::Project_XP2::SetIsFullyPoweredWhileActive(GameCore::Optional<bool> const&)@plt>
    0x2207277: mov    rax,QWORD PTR [rbx]
    0x220727a: mov    esi,0x3
    0x220727f: mov    rdi,rbx
    0x2207282: call   QWORD PTR [rax+0xd0]
    0x2207288: cmp    eax,0x5
    0x220728b: jne    22072a7
    0x220728d: mov    QWORD PTR [rsp],0x0
    0x2207295: lea    r15,[rsp+0x8]
    0x220729a: mov    rsi,rsp
    0x220729d: mov    rdi,r15
    0x22072a0: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22072a5: jmp    22072cb
    0x22072a7: mov    rax,QWORD PTR [rbx]
    0x22072aa: mov    esi,0x3
    0x22072af: mov    rdi,rbx
    0x22072b2: call   QWORD PTR [rax+0xf8]
    0x22072b8: mov    DWORD PTR [rsp],eax
    0x22072bb: lea    r15,[rsp+0x8]
    0x22072c0: mov    rsi,rsp
    0x22072c3: mov    rdi,r15
    0x22072c6: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22072cb: mov    rdi,r14
    0x22072ce: mov    rsi,r15
    0x22072d1: call   1e7b0c0 <GameCore::Definition::Project_XP2::SetMaxSimultaneousInstances(GameCore::Optional<int> const&)@plt>
    0x22072d6: mov    rax,QWORD PTR [rbx]
    0x22072d9: mov    esi,0x4
    0x22072de: mov    rdi,rbx
    0x22072e1: call   QWORD PTR [rax+0xe8]
    0x22072e7: mov    rdi,r14
    0x22072ea: mov    rsi,rax
    0x22072ed: call   1ef7cc0 <GameCore::Definition::Project_XP2::SetProjectType(char const*)@plt>
    0x22072f2: mov    rax,QWORD PTR [rbx]
    0x22072f5: mov    esi,0x5
    0x22072fa: mov    rdi,rbx
    0x22072fd: call   QWORD PTR [rax+0xf8]
    0x2207303: mov    rdi,r14
    0x2207306: mov    esi,eax
    0x2207308: call   1e26a40 <GameCore::Definition::Project_XP2::SetReligiousPressureModifier(int)@plt>
    0x220730d: mov    rax,QWORD PTR [rbx]
    0x2207310: mov    esi,0x6
    0x2207315: mov    rdi,rbx
    0x2207318: call   QWORD PTR [rax+0xd0]
    0x220731e: cmp    eax,0x5
    0x2207321: jne    220732a
    0x2207323: xor    esi,esi
    0x2207325: mov    rdi,r14
    0x2207328: jmp    2207341
    0x220732a: mov    rax,QWORD PTR [rbx]
    0x220732d: mov    esi,0x6
    0x2207332: mov    rdi,rbx
    0x2207335: call   QWORD PTR [rax+0xe8]
    0x220733b: mov    rdi,r14
    0x220733e: mov    rsi,rax
    0x2207341: call   1e7ff20 <GameCore::Definition::Project_XP2::SetRequiredBuilding(char const*)@plt>
    0x2207346: mov    rax,QWORD PTR [rbx]
    0x2207349: mov    esi,0x7
    0x220734e: mov    rdi,rbx
    0x2207351: call   QWORD PTR [rax+0xf8]
    0x2207357: mov    rdi,r14
    0x220735a: mov    esi,eax
    0x220735c: call   1e2eb70 <GameCore::Definition::Project_XP2::SetRequiredPowerWhileActive(int)@plt>
    0x2207361: mov    rax,QWORD PTR [rbx]
    0x2207364: mov    esi,0x8
    0x2207369: mov    rdi,rbx
    0x220736c: call   QWORD PTR [rax+0xf0]
    0x2207372: movzx  esi,al
    0x2207375: mov    rdi,r14
    0x2207378: call   1e76990 <GameCore::Definition::Project_XP2::SetIsUnlocksFromEffect(bool)@plt>
    0x220737d: mov    rax,r14
    0x2207380: add    rsp,0x10
    0x2207384: pop    rbx
    0x2207385: pop    r14
    0x2207387: pop    r15
    0x2207389: ret
    0x220738a: mov    rbx,rax
    0x220738d: mov    rdi,r14
    0x2207390: call   1e79f60 <operator delete(void*)@plt>
    0x2207395: mov    rdi,rbx
    0x2207398: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207160";
}
// XP2 pending 0x22073a0
const char * GameCore::Definition::Project_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22073a0: lea    rax,[rip+0xc38255]        # 2e3f5fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x99dc>
    0x22073a7: ret
    */
    throw "TODO: reconstruct 0x22073a0";
}
// XP2 pending 0x22073b0
const char * GameCore::Definition::Project_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22073b0: lea    rax,[rip+0xc38267]        # 2e3f61e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x99fe>
    0x22073b7: ret
    */
    throw "TODO: reconstruct 0x22073b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder
// XP2 pending 0x229bd90
const char * GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bd90: lea    rax,[rip+0xbb741e]        # 2e531b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d595>
    0x229bd97: ret
    */
    throw "TODO: reconstruct 0x229bd90";
}
// XP2 pending 0x229bda0
void GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * createBuildingReference) {
    /* XP2 assembly
    0x229bda0: jmp    1e8a360 <GameCore::Definition::Project_XP2::SetCreateBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x229bda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder
// XP2 pending 0x229bdc0
const char * GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bdc0: lea    rax,[rip+0xbb7489]        # 2e53250 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d630>
    0x229bdc7: ret
    */
    throw "TODO: reconstruct 0x229bdc0";
}
// XP2 pending 0x229bdd0
void GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    /* XP2 assembly
    0x229bdd0: jmp    1f30520 <GameCore::Definition::Project_XP2::SetEmergencyScoreCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    */
    throw "TODO: reconstruct 0x229bdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder
// XP2 pending 0x229bdf0
const char * GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bdf0: lea    rax,[rip+0xbb74f4]        # 2e532eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d6cb>
    0x229bdf7: ret
    */
    throw "TODO: reconstruct 0x229bdf0";
}
// XP2 pending 0x229be00
void GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference) {
    /* XP2 assembly
    0x229be00: jmp    1ea4750 <GameCore::Definition::Project_XP2::SetRequiredBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    throw "TODO: reconstruct 0x229be00";
}
#endif // XP2 scaffold
