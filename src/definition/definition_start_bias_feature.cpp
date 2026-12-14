
#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeature
// XP2 pending 0x226e510
GameCore::Definition::StartBiasFeature::StartBiasFeature() {
    /* XP2 assembly
    0x226e510: push   r15
    0x226e512: push   r14
    0x226e514: push   rbx
    0x226e515: mov    rbx,rdi
    0x226e518: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226e51d: mov    rax,QWORD PTR [rip+0x18af8f4]        # 3b1de18 <vtable for GameCore::Definition::StartBiasFeature+0xf67b0>
    0x226e524: add    rax,0x10
    0x226e528: mov    QWORD PTR [rbx],rax
    0x226e52b: lea    r14,[rbx+0x20]
    0x226e52f: mov    rdi,r14
    0x226e532: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e537: lea    rdi,[rbx+0x28]
    0x226e53b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226e540: pop    rbx
    0x226e541: pop    r14
    0x226e543: pop    r15
    0x226e545: ret
    0x226e546: mov    r15,rax
    0x226e549: mov    rdi,r14
    0x226e54c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226e551: jmp    226e556
    0x226e553: mov    r15,rax
    0x226e556: mov    rdi,rbx
    0x226e559: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226e55e: mov    rdi,r15
    0x226e561: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226e510";
}
// XP2 pending 0x2280450
GameCore::Definition::StartBiasFeature::~StartBiasFeature() {
    /* XP2 assembly
    0x2280450: push   rbx
    0x2280451: mov    rbx,rdi
    0x2280454: mov    rax,QWORD PTR [rip+0x189d9bd]        # 3b1de18 <vtable for GameCore::Definition::StartBiasFeature+0xf67b0>
    0x228045b: add    rax,0x10
    0x228045f: mov    QWORD PTR [rbx],rax
    0x2280462: lea    rdi,[rbx+0x28]
    0x2280466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228046b: lea    rdi,[rbx+0x20]
    0x228046f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280474: mov    rdi,rbx
    0x2280477: pop    rbx
    0x2280478: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280450";
}
// XP2 pending 0x2280480
GameCore::Definition::StartBiasFeature::~StartBiasFeature() {
    /* XP2 assembly
    0x2280480: push   rbx
    0x2280481: mov    rbx,rdi
    0x2280484: call   1e478d0 <GameCore::Definition::StartBiasFeature::~StartBiasFeature()@plt>
    0x2280489: mov    rdi,rbx
    0x228048c: pop    rbx
    0x228048d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280480";
}
// XP2 pending 0x228a220
int32 GameCore::Definition::StartBiasFeature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228a220: mov    eax,DWORD PTR [rdi+0x10]
    0x228a223: ret
    */
    throw "TODO: reconstruct 0x228a220";
}
// XP2 pending 0x226e570
void GameCore::Definition::StartBiasFeature::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226e570: mov    DWORD PTR [rdi+0x10],esi
    0x226e573: ret
    */
    throw "TODO: reconstruct 0x226e570";
}
// XP2 pending 0x23054a0
void GameCore::Definition::StartBiasFeature::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23054a0: mov    DWORD PTR [rdi+0x14],esi
    0x23054a3: ret
    */
    throw "TODO: reconstruct 0x23054a0";
}
// XP2 pending 0x2217c00
void GameCore::Definition::StartBiasFeature::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217c00: push   r14
    0x2217c02: push   rbx
    0x2217c03: push   rax
    0x2217c04: mov    rbx,rsi
    0x2217c07: mov    r14,rdi
    0x2217c0a: lea    rdi,[r14+0x20]
    0x2217c0e: test   rbx,rbx
    0x2217c11: je     2217c25
    0x2217c13: mov    rsi,rbx
    0x2217c16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217c1b: mov    rdi,rbx
    0x2217c1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217c23: jmp    2217c2c
    0x2217c25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217c2a: xor    eax,eax
    0x2217c2c: mov    DWORD PTR [r14+0x18],eax
    0x2217c30: add    rsp,0x8
    0x2217c34: pop    rbx
    0x2217c35: pop    r14
    0x2217c37: ret
    */
    throw "TODO: reconstruct 0x2217c00";
}
// XP2 pending 0x2217c40
void GameCore::Definition::StartBiasFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x2217c40: add    rdi,0x28
    0x2217c44: test   rsi,rsi
    0x2217c47: je     2217c4e
    0x2217c49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217c4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217c40";
}
// XP2 pending 0x226e580
void GameCore::Definition::StartBiasFeature::SetTier(int32 tier) {
    /* XP2 assembly
    0x226e580: mov    DWORD PTR [rdi+0x1c],esi
    0x226e583: ret
    */
    throw "TODO: reconstruct 0x226e580";
}
// XP2 pending 0x2320f90
void GameCore::Definition::StartBiasFeature::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320f90: mov    QWORD PTR [rdi+0x30],rsi
    0x2320f94: ret
    */
    throw "TODO: reconstruct 0x2320f90";
}
// XP2 pending 0x2320fc0
void GameCore::Definition::StartBiasFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2320fc0: mov    QWORD PTR [rdi+0x38],rsi
    0x2320fc4: ret
    */
    throw "TODO: reconstruct 0x2320fc0";
}
// XP2 pending 0x231e450
void GameCore::Definition::StartBiasFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e450: ret
    */
    throw "TODO: reconstruct 0x231e450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder
// XP2 pending 0x2320f70
const char * GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320f70: lea    rax,[rip+0xb34440]        # 2e553b7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f797>
    0x2320f77: ret
    */
    throw "TODO: reconstruct 0x2320f70";
}
// XP2 pending 0x2320f80
void GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320f80: jmp    1f85aa0 <GameCore::Definition::StartBiasFeature::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    throw "TODO: reconstruct 0x2320f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeatureCollectionBuilder
// XP2 pending 0x2217c60
GameCore::Definition::StartBiasFeature * GameCore::Definition::StartBiasFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217c60: push   r14
    0x2217c62: push   rbx
    0x2217c63: push   rax
    0x2217c64: mov    r14,rdi
    0x2217c67: mov    edi,0x40
    0x2217c6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217c71: mov    rbx,rax
    0x2217c74: xorps  xmm0,xmm0
    0x2217c77: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2217c7b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2217c7f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217c83: movaps XMMWORD PTR [rbx],xmm0
    0x2217c86: mov    rdi,rbx
    0x2217c89: call   1f3e400 <GameCore::Definition::StartBiasFeature::StartBiasFeature()@plt>
    0x2217c8e: mov    rax,QWORD PTR [r14]
    0x2217c91: xor    esi,esi
    0x2217c93: mov    rdi,r14
    0x2217c96: call   QWORD PTR [rax+0xf8]
    0x2217c9c: mov    rdi,rbx
    0x2217c9f: mov    esi,eax
    0x2217ca1: call   1f10e10 <GameCore::Definition::StartBiasFeature::SetDatabaseRowId(int)@plt>
    0x2217ca6: mov    rax,QWORD PTR [r14]
    0x2217ca9: mov    esi,0x1
    0x2217cae: mov    rdi,r14
    0x2217cb1: call   QWORD PTR [rax+0xe8]
    0x2217cb7: mov    rdi,rbx
    0x2217cba: mov    rsi,rax
    0x2217cbd: call   1e68b10 <GameCore::Definition::StartBiasFeature::SetCivilizationType(char const*)@plt>
    0x2217cc2: mov    rax,QWORD PTR [r14]
    0x2217cc5: mov    esi,0x2
    0x2217cca: mov    rdi,r14
    0x2217ccd: call   QWORD PTR [rax+0xe8]
    0x2217cd3: mov    rdi,rbx
    0x2217cd6: mov    rsi,rax
    0x2217cd9: call   1e35df0 <GameCore::Definition::StartBiasFeature::SetFeatureType(char const*)@plt>
    0x2217cde: mov    rax,QWORD PTR [r14]
    0x2217ce1: mov    esi,0x3
    0x2217ce6: mov    rdi,r14
    0x2217ce9: call   QWORD PTR [rax+0xf8]
    0x2217cef: mov    rdi,rbx
    0x2217cf2: mov    esi,eax
    0x2217cf4: call   1fb5890 <GameCore::Definition::StartBiasFeature::SetTier(int)@plt>
    0x2217cf9: mov    rax,rbx
    0x2217cfc: add    rsp,0x8
    0x2217d00: pop    rbx
    0x2217d01: pop    r14
    0x2217d03: ret
    0x2217d04: mov    r14,rax
    0x2217d07: mov    rdi,rbx
    0x2217d0a: call   1e79f60 <operator delete(void*)@plt>
    0x2217d0f: mov    rdi,r14
    0x2217d12: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2217c60";
}
// XP2 pending 0x2217d20
const char * GameCore::Definition::StartBiasFeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217d20: lea    rax,[rip+0xc29973]        # 2e4169a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xba7a>
    0x2217d27: ret
    */
    throw "TODO: reconstruct 0x2217d20";
}
// XP2 pending 0x2217d30
const char * GameCore::Definition::StartBiasFeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217d30: lea    rax,[rip+0xc2998a]        # 2e416c1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbaa1>
    0x2217d37: ret
    */
    throw "TODO: reconstruct 0x2217d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder
// XP2 pending 0x2320fa0
const char * GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320fa0: lea    rax,[rip+0xb344ba]        # 2e55461 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f841>
    0x2320fa7: ret
    */
    throw "TODO: reconstruct 0x2320fa0";
}
// XP2 pending 0x2320fb0
void GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2320fb0: jmp    1eb41d0 <GameCore::Definition::StartBiasFeature::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x2320fb0";
}
#endif // XP2 scaffold
