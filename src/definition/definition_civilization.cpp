
#if 0 // XP2 scaffold
// GameCore::Definition::Civilization
// XP2 pending 0x2229950
GameCore::Definition::Civilization::Civilization() {
    /* XP2 assembly
    0x2229950: push   rbp
    0x2229951: push   r15
    0x2229953: push   r14
    0x2229955: push   r13
    0x2229957: push   r12
    0x2229959: push   rbx
    0x222995a: push   rax
    0x222995b: mov    rbx,rdi
    0x222995e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2229963: mov    rax,QWORD PTR [rip+0x18e173e]        # 3b0b0a8 <vtable for GameCore::Definition::Civilization+0xe7000>
    0x222996a: add    rax,0x10
    0x222996e: mov    QWORD PTR [rbx],rax
    0x2229971: lea    r14,[rbx+0x20]
    0x2229975: mov    rdi,r14
    0x2229978: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222997d: lea    r15,[rbx+0x28]
    0x2229981: mov    rdi,r15
    0x2229984: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2229989: lea    r12,[rbx+0x30]
    0x222998d: mov    rdi,r12
    0x2229990: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2229995: lea    rbp,[rbx+0x38]
    0x2229999: mov    rdi,rbp
    0x222999c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22299a1: lea    r13,[rbx+0x48]
    0x22299a5: mov    rdi,r13
    0x22299a8: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22299ad: lea    rdi,[rbx+0x58]
    0x22299b1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22299b6: lea    rdi,[rbx+0x60]
    0x22299ba: call   1e66700 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::DefinitionReferenceCollection()@plt>
    0x22299bf: lea    rdi,[rbx+0x78]
    0x22299c3: call   1e3fa20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::DefinitionReferenceCollection()@plt>
    0x22299c8: lea    rdi,[rbx+0x90]
    0x22299cf: call   1e829c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::DefinitionReferenceCollection()@plt>
    0x22299d4: lea    rdi,[rbx+0xa8]
    0x22299db: call   1f79930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::DefinitionReferenceCollection()@plt>
    0x22299e0: lea    rdi,[rbx+0xc0]
    0x22299e7: call   1e49f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::DefinitionReferenceCollection()@plt>
    0x22299ec: lea    rdi,[rbx+0xd8]
    0x22299f3: call   1f60e60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::DefinitionReferenceCollection()@plt>
    0x22299f8: lea    rdi,[rbx+0xf0]
    0x22299ff: call   1e839c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::DefinitionReferenceCollection()@plt>
    0x2229a04: add    rbx,0x108
    0x2229a0b: mov    rdi,rbx
    0x2229a0e: add    rsp,0x8
    0x2229a12: pop    rbx
    0x2229a13: pop    r12
    0x2229a15: pop    r13
    0x2229a17: pop    r14
    0x2229a19: pop    r15
    0x2229a1b: pop    rbp
    0x2229a1c: jmp    1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x2229a21: mov    QWORD PTR [rsp],rax
    0x2229a25: mov    rdi,r13
    0x2229a28: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2229a2d: jmp    2229a33
    0x2229a2f: mov    QWORD PTR [rsp],rax
    0x2229a33: mov    rdi,rbp
    0x2229a36: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2229a3b: jmp    2229a41
    0x2229a3d: mov    QWORD PTR [rsp],rax
    0x2229a41: mov    rdi,r12
    0x2229a44: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2229a49: jmp    2229a4f
    0x2229a4b: mov    QWORD PTR [rsp],rax
    0x2229a4f: mov    rdi,r15
    0x2229a52: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2229a57: jmp    2229a5d
    0x2229a59: mov    QWORD PTR [rsp],rax
    0x2229a5d: mov    rdi,r14
    0x2229a60: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2229a65: mov    rdi,rbx
    0x2229a68: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2229a6d: mov    rdi,QWORD PTR [rsp]
    0x2229a71: call   1f76d40 <_Unwind_Resume@plt>
    0x2229a76: mov    QWORD PTR [rsp],rax
    0x2229a7a: jmp    2229a65
    */
    throw "TODO: reconstruct 0x2229950";
}
// XP2 pending 0x2279d90
GameCore::Definition::Civilization::~Civilization() {
    /* XP2 assembly
    0x2279d90: push   rbx
    0x2279d91: mov    rbx,rdi
    0x2279d94: mov    rax,QWORD PTR [rip+0x189130d]        # 3b0b0a8 <vtable for GameCore::Definition::Civilization+0xe7000>
    0x2279d9b: add    rax,0x10
    0x2279d9f: mov    QWORD PTR [rbx],rax
    0x2279da2: lea    rdi,[rbx+0x108]
    0x2279da9: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x2279dae: lea    rdi,[rbx+0xf0]
    0x2279db5: call   1e9a980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionReferenceCollection()@plt>
    0x2279dba: lea    rdi,[rbx+0xd8]
    0x2279dc1: call   1f76620 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::~DefinitionReferenceCollection()@plt>
    0x2279dc6: lea    rdi,[rbx+0xc0]
    0x2279dcd: call   1f48b70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::~DefinitionReferenceCollection()@plt>
    0x2279dd2: lea    rdi,[rbx+0xa8]
    0x2279dd9: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x2279dde: lea    rdi,[rbx+0x90]
    0x2279de5: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x2279dea: lea    rdi,[rbx+0x78]
    0x2279dee: call   1e8c500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::~DefinitionReferenceCollection()@plt>
    0x2279df3: lea    rdi,[rbx+0x60]
    0x2279df7: call   1f3adc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::~DefinitionReferenceCollection()@plt>
    0x2279dfc: lea    rdi,[rbx+0x58]
    0x2279e00: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279e05: lea    rdi,[rbx+0x48]
    0x2279e09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279e0e: lea    rdi,[rbx+0x38]
    0x2279e12: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279e17: lea    rdi,[rbx+0x30]
    0x2279e1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279e20: lea    rdi,[rbx+0x28]
    0x2279e24: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279e29: lea    rdi,[rbx+0x20]
    0x2279e2d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279e32: mov    rdi,rbx
    0x2279e35: pop    rbx
    0x2279e36: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279d90";
}
// XP2 pending 0x2279e40
GameCore::Definition::Civilization::~Civilization() {
    /* XP2 assembly
    0x2279e40: push   rbx
    0x2279e41: mov    rbx,rdi
    0x2279e44: call   1e478b0 <GameCore::Definition::Civilization::~Civilization()@plt>
    0x2279e49: mov    rdi,rbx
    0x2279e4c: pop    rbx
    0x2279e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279e40";
}
// XP2 pending 0x2289700
int32 GameCore::Definition::Civilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2289700: mov    eax,DWORD PTR [rdi+0x10]
    0x2289703: ret
    */
    throw "TODO: reconstruct 0x2289700";
}
// XP2 pending 0x2229a80
void GameCore::Definition::Civilization::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2229a80: mov    DWORD PTR [rdi+0x10],esi
    0x2229a83: ret
    */
    throw "TODO: reconstruct 0x2229a80";
}
// XP2 pending 0x22b7500
void GameCore::Definition::Civilization::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b7500: mov    DWORD PTR [rdi+0x14],esi
    0x22b7503: ret
    */
    throw "TODO: reconstruct 0x22b7500";
}
// XP2 pending 0x21ef930
void GameCore::Definition::Civilization::SetAdjective(const char * adjective) {
    /* XP2 assembly
    0x21ef930: add    rdi,0x20
    0x21ef934: test   rsi,rsi
    0x21ef937: je     21ef93e
    0x21ef939: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ef93e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ef930";
}
// XP2 pending 0x21ef950
void GameCore::Definition::Civilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21ef950: push   r14
    0x21ef952: push   rbx
    0x21ef953: push   rax
    0x21ef954: mov    rbx,rsi
    0x21ef957: mov    r14,rdi
    0x21ef95a: lea    rdi,[r14+0x28]
    0x21ef95e: test   rbx,rbx
    0x21ef961: je     21ef975
    0x21ef963: mov    rsi,rbx
    0x21ef966: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ef96b: mov    rdi,rbx
    0x21ef96e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ef973: jmp    21ef97c
    0x21ef975: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ef97a: xor    eax,eax
    0x21ef97c: mov    DWORD PTR [r14+0x18],eax
    0x21ef980: add    rsp,0x8
    0x21ef984: pop    rbx
    0x21ef985: pop    r14
    0x21ef987: ret
    */
    throw "TODO: reconstruct 0x21ef950";
}
// XP2 pending 0x21ef990
void GameCore::Definition::Civilization::SetDescription(const char * description) {
    /* XP2 assembly
    0x21ef990: push   r14
    0x21ef992: push   rbx
    0x21ef993: push   rax
    0x21ef994: mov    rbx,rdi
    0x21ef997: test   rsi,rsi
    0x21ef99a: je     21ef9c6
    0x21ef99c: mov    r14,rsp
    0x21ef99f: mov    rdi,r14
    0x21ef9a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ef9a7: add    rbx,0x38
    0x21ef9ab: mov    rdi,rbx
    0x21ef9ae: mov    rsi,r14
    0x21ef9b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ef9b6: mov    rdi,rsp
    0x21ef9b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ef9be: add    rsp,0x8
    0x21ef9c2: pop    rbx
    0x21ef9c3: pop    r14
    0x21ef9c5: ret
    0x21ef9c6: add    rbx,0x38
    0x21ef9ca: mov    rdi,rbx
    0x21ef9cd: add    rsp,0x8
    0x21ef9d1: pop    rbx
    0x21ef9d2: pop    r14
    0x21ef9d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ef9d9: mov    rbx,rax
    0x21ef9dc: mov    rdi,rsp
    0x21ef9df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ef9e4: mov    rdi,rbx
    0x21ef9e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ef990";
}
// XP2 pending 0x21ef9f0
void GameCore::Definition::Civilization::SetEthnicity(const char * ethnicity) {
    /* XP2 assembly
    0x21ef9f0: push   r14
    0x21ef9f2: push   rbx
    0x21ef9f3: push   rax
    0x21ef9f4: mov    rbx,rdi
    0x21ef9f7: test   rsi,rsi
    0x21ef9fa: je     21efa26
    0x21ef9fc: mov    r14,rsp
    0x21ef9ff: mov    rdi,r14
    0x21efa02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21efa07: add    rbx,0x48
    0x21efa0b: mov    rdi,rbx
    0x21efa0e: mov    rsi,r14
    0x21efa11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21efa16: mov    rdi,rsp
    0x21efa19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21efa1e: add    rsp,0x8
    0x21efa22: pop    rbx
    0x21efa23: pop    r14
    0x21efa25: ret
    0x21efa26: add    rbx,0x48
    0x21efa2a: mov    rdi,rbx
    0x21efa2d: add    rsp,0x8
    0x21efa31: pop    rbx
    0x21efa32: pop    r14
    0x21efa34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21efa39: mov    rbx,rax
    0x21efa3c: mov    rdi,rsp
    0x21efa3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21efa44: mov    rdi,rbx
    0x21efa47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ef9f0";
}
// XP2 pending 0x21efa50
void GameCore::Definition::Civilization::SetName(const char * name) {
    /* XP2 assembly
    0x21efa50: add    rdi,0x58
    0x21efa54: test   rsi,rsi
    0x21efa57: je     21efa5e
    0x21efa59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efa5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efa50";
}
// XP2 pending 0x2229a90
void GameCore::Definition::Civilization::SetRandomCityNameDepth(int32 randomCityNameDepth) {
    /* XP2 assembly
    0x2229a90: mov    DWORD PTR [rdi+0x1c],esi
    0x2229a93: ret
    */
    throw "TODO: reconstruct 0x2229a90";
}
// XP2 pending 0x21efa70
void GameCore::Definition::Civilization::SetStartingCivilizationLevelType(const char * startingCivilizationLevelType) {
    /* XP2 assembly
    0x21efa70: add    rdi,0x30
    0x21efa74: test   rsi,rsi
    0x21efa77: je     21efa7e
    0x21efa79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efa7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21efa70";
}
// XP2 pending 0x22899e0
void GameCore::Definition::Civilization::SetCitizenNameCollection(GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    /* XP2 assembly
    0x22899e0: add    rdi,0x60
    0x22899e4: jmp    1e1bb70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>&&)@plt>
    */
    throw "TODO: reconstruct 0x22899e0";
}
// XP2 pending 0x2289d60
void GameCore::Definition::Civilization::SetCityNameCollection(GameCore::Definition::CityNameReferenceCollection && cityNameCollection) {
    /* XP2 assembly
    0x2289d60: add    rdi,0x78
    0x2289d64: jmp    1f21050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>&&)@plt>
    */
    throw "TODO: reconstruct 0x2289d60";
}
// XP2 pending 0x217a4a0
const GameCore::Definition::ReligionReferenceCollection & GameCore::Definition::Civilization::GetReligionCollection() const {
    /* XP2 assembly
    0x217a4a0: lea    rax,[rdi+0x90]
    0x217a4a7: ret
    */
    throw "TODO: reconstruct 0x217a4a0";
}
// XP2 pending 0x228a0e0
void GameCore::Definition::Civilization::SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x228a0e0: add    rdi,0x90
    0x228a0e7: jmp    1f03ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    throw "TODO: reconstruct 0x228a0e0";
}
// XP2 pending 0x228a460
void GameCore::Definition::Civilization::SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    /* XP2 assembly
    0x228a460: add    rdi,0xa8
    0x228a467: jmp    1e31200 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    */
    throw "TODO: reconstruct 0x228a460";
}
// XP2 pending 0x228a7e0
void GameCore::Definition::Civilization::SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    /* XP2 assembly
    0x228a7e0: add    rdi,0xc0
    0x228a7e7: jmp    1f6bec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x228a7e0";
}
// XP2 pending 0x228ab60
void GameCore::Definition::Civilization::SetStartBiasRiverCollection(GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    /* XP2 assembly
    0x228ab60: add    rdi,0xd8
    0x228ab67: jmp    1fb36b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>&&)@plt>
    */
    throw "TODO: reconstruct 0x228ab60";
}
// XP2 pending 0x228aee0
void GameCore::Definition::Civilization::SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    /* XP2 assembly
    0x228aee0: add    rdi,0xf0
    0x228aee7: jmp    1e1b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x228aee0";
}
// XP2 pending 0x228afa0
void GameCore::Definition::Civilization::SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x228afa0: add    rdi,0x108
    0x228afa7: jmp    1f4deb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    throw "TODO: reconstruct 0x228afa0";
}
// XP2 pending 0x231b330
void GameCore::Definition::Civilization::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b330: push   r14
    0x231b332: push   rbx
    0x231b333: push   rax
    0x231b334: mov    r14,rsi
    0x231b337: mov    rbx,rdi
    0x231b33a: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x231b33f: mov    rdi,rbx
    0x231b342: mov    rsi,r14
    0x231b345: mov    rdx,rax
    0x231b348: add    rsp,0x8
    0x231b34c: pop    rbx
    0x231b34d: pop    r14
    0x231b34f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder
// XP2 pending 0x22896d0
const char * GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22896d0: lea    rax,[rip+0xbbea1b]        # 2e480f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x124d2>
    0x22896d7: ret
    */
    throw "TODO: reconstruct 0x22896d0";
}
// XP2 pending 0x2289790
void GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    /* XP2 assembly
    0x2289790: jmp    1ea3bc0 <GameCore::Definition::Civilization::SetCitizenNameCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>&&)@plt>
    */
    throw "TODO: reconstruct 0x2289790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder
// XP2 pending 0x2289a80
const char * GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289a80: lea    rax,[rip+0xbbe714]        # 2e4819b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1257b>
    0x2289a87: ret
    */
    throw "TODO: reconstruct 0x2289a80";
}
// XP2 pending 0x2289b10
void GameCore::Definition::CivilizationCityNameCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CityNameReferenceCollection && cityNameCollection) {
    /* XP2 assembly
    0x2289b10: jmp    1f311c0 <GameCore::Definition::Civilization::SetCityNameCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>&&)@plt>
    */
    throw "TODO: reconstruct 0x2289b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationCollectionBuilder
// XP2 pending 0x21efa90
GameCore::Definition::Civilization * GameCore::Definition::CivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21efa90: push   r14
    0x21efa92: push   rbx
    0x21efa93: push   rax
    0x21efa94: mov    rbx,rdi
    0x21efa97: mov    edi,0x120
    0x21efa9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21efaa1: mov    r14,rax
    0x21efaa4: xor    esi,esi
    0x21efaa6: mov    edx,0x120
    0x21efaab: mov    rdi,r14
    0x21efaae: call   1f59c70 <memset@plt>
    0x21efab3: mov    rdi,r14
    0x21efab6: call   1f71b20 <GameCore::Definition::Civilization::Civilization()@plt>
    0x21efabb: mov    rax,QWORD PTR [rbx]
    0x21efabe: xor    esi,esi
    0x21efac0: mov    rdi,rbx
    0x21efac3: call   QWORD PTR [rax+0xf8]
    0x21efac9: mov    rdi,r14
    0x21efacc: mov    esi,eax
    0x21eface: call   1f58020 <GameCore::Definition::Civilization::SetDatabaseRowId(int)@plt>
    0x21efad3: mov    rax,QWORD PTR [rbx]
    0x21efad6: mov    esi,0x1
    0x21efadb: mov    rdi,rbx
    0x21efade: call   QWORD PTR [rax+0xe8]
    0x21efae4: mov    rdi,r14
    0x21efae7: mov    rsi,rax
    0x21efaea: call   1e24750 <GameCore::Definition::Civilization::SetAdjective(char const*)@plt>
    0x21efaef: mov    rax,QWORD PTR [rbx]
    0x21efaf2: mov    esi,0x2
    0x21efaf7: mov    rdi,rbx
    0x21efafa: call   QWORD PTR [rax+0xe8]
    0x21efb00: mov    rdi,r14
    0x21efb03: mov    rsi,rax
    0x21efb06: call   1efc0f0 <GameCore::Definition::Civilization::SetCivilizationType(char const*)@plt>
    0x21efb0b: mov    rax,QWORD PTR [rbx]
    0x21efb0e: mov    esi,0x3
    0x21efb13: mov    rdi,rbx
    0x21efb16: call   QWORD PTR [rax+0xd0]
    0x21efb1c: cmp    eax,0x5
    0x21efb1f: jne    21efb28
    0x21efb21: xor    esi,esi
    0x21efb23: mov    rdi,r14
    0x21efb26: jmp    21efb3f
    0x21efb28: mov    rax,QWORD PTR [rbx]
    0x21efb2b: mov    esi,0x3
    0x21efb30: mov    rdi,rbx
    0x21efb33: call   QWORD PTR [rax+0xe8]
    0x21efb39: mov    rdi,r14
    0x21efb3c: mov    rsi,rax
    0x21efb3f: call   1ecbcb0 <GameCore::Definition::Civilization::SetDescription(char const*)@plt>
    0x21efb44: mov    rax,QWORD PTR [rbx]
    0x21efb47: mov    esi,0x4
    0x21efb4c: mov    rdi,rbx
    0x21efb4f: call   QWORD PTR [rax+0xd0]
    0x21efb55: cmp    eax,0x5
    0x21efb58: jne    21efb61
    0x21efb5a: xor    esi,esi
    0x21efb5c: mov    rdi,r14
    0x21efb5f: jmp    21efb78
    0x21efb61: mov    rax,QWORD PTR [rbx]
    0x21efb64: mov    esi,0x4
    0x21efb69: mov    rdi,rbx
    0x21efb6c: call   QWORD PTR [rax+0xe8]
    0x21efb72: mov    rdi,r14
    0x21efb75: mov    rsi,rax
    0x21efb78: call   1f35b20 <GameCore::Definition::Civilization::SetEthnicity(char const*)@plt>
    0x21efb7d: mov    rax,QWORD PTR [rbx]
    0x21efb80: mov    esi,0x5
    0x21efb85: mov    rdi,rbx
    0x21efb88: call   QWORD PTR [rax+0xe8]
    0x21efb8e: mov    rdi,r14
    0x21efb91: mov    rsi,rax
    0x21efb94: call   1f405c0 <GameCore::Definition::Civilization::SetName(char const*)@plt>
    0x21efb99: mov    rax,QWORD PTR [rbx]
    0x21efb9c: mov    esi,0x6
    0x21efba1: mov    rdi,rbx
    0x21efba4: call   QWORD PTR [rax+0xf8]
    0x21efbaa: mov    rdi,r14
    0x21efbad: mov    esi,eax
    0x21efbaf: call   1fa6450 <GameCore::Definition::Civilization::SetRandomCityNameDepth(int)@plt>
    0x21efbb4: mov    rax,QWORD PTR [rbx]
    0x21efbb7: mov    esi,0x7
    0x21efbbc: mov    rdi,rbx
    0x21efbbf: call   QWORD PTR [rax+0xe8]
    0x21efbc5: mov    rdi,r14
    0x21efbc8: mov    rsi,rax
    0x21efbcb: call   1eda470 <GameCore::Definition::Civilization::SetStartingCivilizationLevelType(char const*)@plt>
    0x21efbd0: mov    rax,r14
    0x21efbd3: add    rsp,0x8
    0x21efbd7: pop    rbx
    0x21efbd8: pop    r14
    0x21efbda: ret
    0x21efbdb: mov    rbx,rax
    0x21efbde: mov    rdi,r14
    0x21efbe1: call   1e79f60 <operator delete(void*)@plt>
    0x21efbe6: mov    rdi,rbx
    0x21efbe9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21efa90";
}
// XP2 pending 0x21efbf0
const char * GameCore::Definition::CivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21efbf0: lea    rax,[rip+0xc48497]        # 2e3808e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x246e>
    0x21efbf7: ret
    */
    throw "TODO: reconstruct 0x21efbf0";
}
// XP2 pending 0x21efc00
const char * GameCore::Definition::CivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21efc00: lea    rax,[rip+0xc484aa]        # 2e380b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2491>
    0x21efc07: ret
    */
    throw "TODO: reconstruct 0x21efc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationReligionCollectionPropertyBuilder
// XP2 pending 0x2289e00
const char * GameCore::Definition::CivilizationReligionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289e00: lea    rax,[rip+0xbbe42e]        # 2e48235 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12615>
    0x2289e07: ret
    */
    throw "TODO: reconstruct 0x2289e00";
}
// XP2 pending 0x2289e90
void GameCore::Definition::CivilizationReligionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x2289e90: jmp    1e61000 <GameCore::Definition::Civilization::SetReligionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2289e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder
// XP2 pending 0x228a180
const char * GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228a180: lea    rax,[rip+0xbbe18f]        # 2e48316 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x126f6>
    0x228a187: ret
    */
    throw "TODO: reconstruct 0x228a180";
}
// XP2 pending 0x228a210
void GameCore::Definition::CivilizationStartBiasFeatureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    /* XP2 assembly
    0x228a210: jmp    1e95ee0 <GameCore::Definition::Civilization::SetStartBiasFeatureCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    */
    throw "TODO: reconstruct 0x228a210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder
// XP2 pending 0x228a500
const char * GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228a500: lea    rax,[rip+0xbbdeb1]        # 2e483b8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12798>
    0x228a507: ret
    */
    throw "TODO: reconstruct 0x228a500";
}
// XP2 pending 0x228a590
void GameCore::Definition::CivilizationStartBiasResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    /* XP2 assembly
    0x228a590: jmp    1fa5f00 <GameCore::Definition::Civilization::SetStartBiasResourceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    */
    throw "TODO: reconstruct 0x228a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder
// XP2 pending 0x228a880
const char * GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228a880: lea    rax,[rip+0xbbdbd4]        # 2e4845b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1283b>
    0x228a887: ret
    */
    throw "TODO: reconstruct 0x228a880";
}
// XP2 pending 0x228a910
void GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    /* XP2 assembly
    0x228a910: jmp    1e8fcb0 <GameCore::Definition::Civilization::SetStartBiasRiverCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver>&&)@plt>
    */
    throw "TODO: reconstruct 0x228a910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder
// XP2 pending 0x228ac00
const char * GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ac00: lea    rax,[rip+0xbbd8f4]        # 2e484fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x128db>
    0x228ac07: ret
    */
    throw "TODO: reconstruct 0x228ac00";
}
// XP2 pending 0x228ac90
void GameCore::Definition::CivilizationStartBiasTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    /* XP2 assembly
    0x228ac90: jmp    1e25d80 <GameCore::Definition::Civilization::SetStartBiasTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x228ac90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationTraitCollectionPropertyBuilder
// XP2 pending 0x228af80
const char * GameCore::Definition::CivilizationTraitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228af80: lea    rax,[rip+0xbbd616]        # 2e4859d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1297d>
    0x228af87: ret
    */
    throw "TODO: reconstruct 0x228af80";
}
// XP2 pending 0x228af90
void GameCore::Definition::CivilizationTraitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x228af90: jmp    1e9ba30 <GameCore::Definition::Civilization::SetTraitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    throw "TODO: reconstruct 0x228af90";
}
#endif // XP2 scaffold
