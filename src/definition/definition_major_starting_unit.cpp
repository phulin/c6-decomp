
#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnit
// XP2 pending 0x223e210
GameCore::Definition::MajorStartingUnit::MajorStartingUnit() {
    /* XP2 assembly
    0x223e210: push   r15
    0x223e212: push   r14
    0x223e214: push   r13
    0x223e216: push   r12
    0x223e218: push   rbx
    0x223e219: mov    rbx,rdi
    0x223e21c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e221: mov    rax,QWORD PTR [rip+0x18c8050]        # 3b06278 <vtable for GameCore::Definition::MajorStartingUnit+0xe0390>
    0x223e228: add    rax,0x10
    0x223e22c: mov    QWORD PTR [rbx],rax
    0x223e22f: lea    r14,[rbx+0x28]
    0x223e233: mov    rdi,r14
    0x223e236: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e23b: lea    r15,[rbx+0x30]
    0x223e23f: mov    rdi,r15
    0x223e242: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e247: lea    r13,[rbx+0x38]
    0x223e24b: mov    rdi,r13
    0x223e24e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e253: lea    rdi,[rbx+0x40]
    0x223e257: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e25c: pop    rbx
    0x223e25d: pop    r12
    0x223e25f: pop    r13
    0x223e261: pop    r14
    0x223e263: pop    r15
    0x223e265: ret
    0x223e266: mov    r12,rax
    0x223e269: mov    rdi,r13
    0x223e26c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e271: jmp    223e276
    0x223e273: mov    r12,rax
    0x223e276: mov    rdi,r15
    0x223e279: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e27e: jmp    223e283
    0x223e280: mov    r12,rax
    0x223e283: mov    rdi,r14
    0x223e286: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e28b: jmp    223e290
    0x223e28d: mov    r12,rax
    0x223e290: mov    rdi,rbx
    0x223e293: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e298: mov    rdi,r12
    0x223e29b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e210";
}
// XP2 pending 0x227dd30
GameCore::Definition::MajorStartingUnit::~MajorStartingUnit() {
    /* XP2 assembly
    0x227dd30: push   rbx
    0x227dd31: mov    rbx,rdi
    0x227dd34: mov    rax,QWORD PTR [rip+0x188853d]        # 3b06278 <vtable for GameCore::Definition::MajorStartingUnit+0xe0390>
    0x227dd3b: add    rax,0x10
    0x227dd3f: mov    QWORD PTR [rbx],rax
    0x227dd42: lea    rdi,[rbx+0x40]
    0x227dd46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dd4b: lea    rdi,[rbx+0x38]
    0x227dd4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd54: lea    rdi,[rbx+0x30]
    0x227dd58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd5d: lea    rdi,[rbx+0x28]
    0x227dd61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd66: mov    rdi,rbx
    0x227dd69: pop    rbx
    0x227dd6a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227dd30";
}
// XP2 pending 0x227dd70
GameCore::Definition::MajorStartingUnit::~MajorStartingUnit() {
    /* XP2 assembly
    0x227dd70: push   rbx
    0x227dd71: mov    rbx,rdi
    0x227dd74: call   1eb23b0 <GameCore::Definition::MajorStartingUnit::~MajorStartingUnit()@plt>
    0x227dd79: mov    rdi,rbx
    0x227dd7c: pop    rbx
    0x227dd7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227dd70";
}
// XP2 pending 0x2291390
int32 GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291390: mov    eax,DWORD PTR [rdi+0x10]
    0x2291393: ret
    */
    throw "TODO: reconstruct 0x2291390";
}
// XP2 pending 0x223e2a0
void GameCore::Definition::MajorStartingUnit::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223e2a0: mov    DWORD PTR [rdi+0x10],esi
    0x223e2a3: ret
    */
    throw "TODO: reconstruct 0x223e2a0";
}
// XP2 pending 0x22e3dd0
void GameCore::Definition::MajorStartingUnit::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e3dd0: mov    DWORD PTR [rdi+0x14],esi
    0x22e3dd3: ret
    */
    throw "TODO: reconstruct 0x22e3dd0";
}
// XP2 pending 0x223e2b0
void GameCore::Definition::MajorStartingUnit::SetIsAiOnly(bool aiOnly) {
    /* XP2 assembly
    0x223e2b0: mov    al,BYTE PTR [rdi+0x50]
    0x223e2b3: and    al,0xfe
    0x223e2b5: or     al,sil
    0x223e2b8: mov    BYTE PTR [rdi+0x50],al
    0x223e2bb: ret
    */
    throw "TODO: reconstruct 0x223e2b0";
}
// XP2 pending 0x223e2c0
void GameCore::Definition::MajorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    /* XP2 assembly
    0x223e2c0: movss  DWORD PTR [rdi+0x20],xmm0
    0x223e2c5: ret
    */
    throw "TODO: reconstruct 0x223e2c0";
}
// XP2 pending 0x2201b90
void GameCore::Definition::MajorStartingUnit::SetDistrict(const char * district) {
    /* XP2 assembly
    0x2201b90: push   r14
    0x2201b92: push   rbx
    0x2201b93: push   rax
    0x2201b94: mov    rbx,rsi
    0x2201b97: mov    r14,rdi
    0x2201b9a: lea    rdi,[r14+0x28]
    0x2201b9e: test   rbx,rbx
    0x2201ba1: je     2201bb5
    0x2201ba3: mov    rsi,rbx
    0x2201ba6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201bab: mov    rdi,rbx
    0x2201bae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2201bb3: jmp    2201bbc
    0x2201bb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2201bba: xor    eax,eax
    0x2201bbc: mov    DWORD PTR [r14+0x18],eax
    0x2201bc0: add    rsp,0x8
    0x2201bc4: pop    rbx
    0x2201bc5: pop    r14
    0x2201bc7: ret
    */
    throw "TODO: reconstruct 0x2201b90";
}
// XP2 pending 0x2201bd0
void GameCore::Definition::MajorStartingUnit::SetEra(const char * era) {
    /* XP2 assembly
    0x2201bd0: add    rdi,0x30
    0x2201bd4: test   rsi,rsi
    0x2201bd7: je     2201bde
    0x2201bd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201bde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201bd0";
}
// XP2 pending 0x2201bf0
void GameCore::Definition::MajorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    /* XP2 assembly
    0x2201bf0: push   r14
    0x2201bf2: push   rbx
    0x2201bf3: push   rax
    0x2201bf4: mov    rbx,rdi
    0x2201bf7: test   rsi,rsi
    0x2201bfa: je     2201c26
    0x2201bfc: mov    r14,rsp
    0x2201bff: mov    rdi,r14
    0x2201c02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201c07: add    rbx,0x40
    0x2201c0b: mov    rdi,rbx
    0x2201c0e: mov    rsi,r14
    0x2201c11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201c16: mov    rdi,rsp
    0x2201c19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201c1e: add    rsp,0x8
    0x2201c22: pop    rbx
    0x2201c23: pop    r14
    0x2201c25: ret
    0x2201c26: add    rbx,0x40
    0x2201c2a: mov    rdi,rbx
    0x2201c2d: add    rsp,0x8
    0x2201c31: pop    rbx
    0x2201c32: pop    r14
    0x2201c34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201c39: mov    rbx,rax
    0x2201c3c: mov    rdi,rsp
    0x2201c3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201c44: mov    rdi,rbx
    0x2201c47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201bf0";
}
// XP2 pending 0x223e2d0
void GameCore::Definition::MajorStartingUnit::SetIsNotStartTile(bool notStartTile) {
    /* XP2 assembly
    0x223e2d0: mov    al,BYTE PTR [rdi+0x50]
    0x223e2d3: add    sil,sil
    0x223e2d6: and    al,0xfd
    0x223e2d8: or     al,sil
    0x223e2db: mov    BYTE PTR [rdi+0x50],al
    0x223e2de: ret
    */
    throw "TODO: reconstruct 0x223e2d0";
}
// XP2 pending 0x223e2e0
void GameCore::Definition::MajorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    /* XP2 assembly
    0x223e2e0: mov    al,BYTE PTR [rdi+0x50]
    0x223e2e3: shl    sil,0x2
    0x223e2e7: and    al,0xfb
    0x223e2e9: or     al,sil
    0x223e2ec: mov    BYTE PTR [rdi+0x50],al
    0x223e2ef: ret
    */
    throw "TODO: reconstruct 0x223e2e0";
}
// XP2 pending 0x223e2f0
void GameCore::Definition::MajorStartingUnit::SetQuantity(int32 quantity) {
    /* XP2 assembly
    0x223e2f0: mov    DWORD PTR [rdi+0x1c],esi
    0x223e2f3: ret
    */
    throw "TODO: reconstruct 0x223e2f0";
}
// XP2 pending 0x2201c50
void GameCore::Definition::MajorStartingUnit::SetUnit(const char * unit) {
    /* XP2 assembly
    0x2201c50: add    rdi,0x38
    0x2201c54: test   rsi,rsi
    0x2201c57: je     2201c5e
    0x2201c59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2201c5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2201c50";
}
// XP2 pending 0x2299810
void GameCore::Definition::MajorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2299810: mov    QWORD PTR [rdi+0x58],rsi
    0x2299814: ret
    */
    throw "TODO: reconstruct 0x2299810";
}
// XP2 pending 0x2299840
void GameCore::Definition::MajorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2299840: mov    QWORD PTR [rdi+0x60],rsi
    0x2299844: ret
    */
    throw "TODO: reconstruct 0x2299840";
}
// XP2 pending 0x2299870
void GameCore::Definition::MajorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2299870: mov    QWORD PTR [rdi+0x68],rsi
    0x2299874: ret
    */
    throw "TODO: reconstruct 0x2299870";
}
// XP2 pending 0x231cdc0
void GameCore::Definition::MajorStartingUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cdc0: ret
    */
    throw "TODO: reconstruct 0x231cdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitCollectionBuilder
// XP2 pending 0x2201c70
GameCore::Definition::MajorStartingUnit * GameCore::Definition::MajorStartingUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2201c70: push   r14
    0x2201c72: push   rbx
    0x2201c73: push   rax
    0x2201c74: mov    rbx,rdi
    0x2201c77: mov    edi,0x70
    0x2201c7c: call   1e72570 <operator new(unsigned long)@plt>
    0x2201c81: mov    r14,rax
    0x2201c84: xorps  xmm0,xmm0
    0x2201c87: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2201c8c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2201c91: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2201c96: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2201c9b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2201ca0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2201ca5: movaps XMMWORD PTR [r14],xmm0
    0x2201ca9: mov    rdi,r14
    0x2201cac: call   1e6b5b0 <GameCore::Definition::MajorStartingUnit::MajorStartingUnit()@plt>
    0x2201cb1: mov    rax,QWORD PTR [rbx]
    0x2201cb4: xor    esi,esi
    0x2201cb6: mov    rdi,rbx
    0x2201cb9: call   QWORD PTR [rax+0xf8]
    0x2201cbf: mov    rdi,r14
    0x2201cc2: mov    esi,eax
    0x2201cc4: call   1e77790 <GameCore::Definition::MajorStartingUnit::SetDatabaseRowId(int)@plt>
    0x2201cc9: mov    rax,QWORD PTR [rbx]
    0x2201ccc: mov    esi,0x1
    0x2201cd1: mov    rdi,rbx
    0x2201cd4: call   QWORD PTR [rax+0xf0]
    0x2201cda: movzx  esi,al
    0x2201cdd: mov    rdi,r14
    0x2201ce0: call   1f820a0 <GameCore::Definition::MajorStartingUnit::SetIsAiOnly(bool)@plt>
    0x2201ce5: mov    rax,QWORD PTR [rbx]
    0x2201ce8: mov    esi,0x2
    0x2201ced: mov    rdi,rbx
    0x2201cf0: call   QWORD PTR [rax+0x118]
    0x2201cf6: mov    rdi,r14
    0x2201cf9: call   1eed400 <GameCore::Definition::MajorStartingUnit::SetDifficultyDelta(float)@plt>
    0x2201cfe: mov    rax,QWORD PTR [rbx]
    0x2201d01: mov    esi,0x3
    0x2201d06: mov    rdi,rbx
    0x2201d09: call   QWORD PTR [rax+0xe8]
    0x2201d0f: mov    rdi,r14
    0x2201d12: mov    rsi,rax
    0x2201d15: call   1f6ebf0 <GameCore::Definition::MajorStartingUnit::SetDistrict(char const*)@plt>
    0x2201d1a: mov    rax,QWORD PTR [rbx]
    0x2201d1d: mov    esi,0x4
    0x2201d22: mov    rdi,rbx
    0x2201d25: call   QWORD PTR [rax+0xe8]
    0x2201d2b: mov    rdi,r14
    0x2201d2e: mov    rsi,rax
    0x2201d31: call   1e70190 <GameCore::Definition::MajorStartingUnit::SetEra(char const*)@plt>
    0x2201d36: mov    rax,QWORD PTR [rbx]
    0x2201d39: mov    esi,0x5
    0x2201d3e: mov    rdi,rbx
    0x2201d41: call   QWORD PTR [rax+0xd0]
    0x2201d47: cmp    eax,0x5
    0x2201d4a: jne    2201d53
    0x2201d4c: xor    esi,esi
    0x2201d4e: mov    rdi,r14
    0x2201d51: jmp    2201d6a
    0x2201d53: mov    rax,QWORD PTR [rbx]
    0x2201d56: mov    esi,0x5
    0x2201d5b: mov    rdi,rbx
    0x2201d5e: call   QWORD PTR [rax+0xe8]
    0x2201d64: mov    rdi,r14
    0x2201d67: mov    rsi,rax
    0x2201d6a: call   1ed4fd0 <GameCore::Definition::MajorStartingUnit::SetMinDifficulty(char const*)@plt>
    0x2201d6f: mov    rax,QWORD PTR [rbx]
    0x2201d72: mov    esi,0x6
    0x2201d77: mov    rdi,rbx
    0x2201d7a: call   QWORD PTR [rax+0xf0]
    0x2201d80: movzx  esi,al
    0x2201d83: mov    rdi,r14
    0x2201d86: call   1ed3ca0 <GameCore::Definition::MajorStartingUnit::SetIsNotStartTile(bool)@plt>
    0x2201d8b: mov    rax,QWORD PTR [rbx]
    0x2201d8e: mov    esi,0x7
    0x2201d93: mov    rdi,rbx
    0x2201d96: call   QWORD PTR [rax+0xf0]
    0x2201d9c: movzx  esi,al
    0x2201d9f: mov    rdi,r14
    0x2201da2: call   1ed8520 <GameCore::Definition::MajorStartingUnit::SetIsOnDistrictCreated(bool)@plt>
    0x2201da7: mov    rax,QWORD PTR [rbx]
    0x2201daa: mov    esi,0x8
    0x2201daf: mov    rdi,rbx
    0x2201db2: call   QWORD PTR [rax+0xf8]
    0x2201db8: mov    rdi,r14
    0x2201dbb: mov    esi,eax
    0x2201dbd: call   1ef8470 <GameCore::Definition::MajorStartingUnit::SetQuantity(int)@plt>
    0x2201dc2: mov    rax,QWORD PTR [rbx]
    0x2201dc5: mov    esi,0x9
    0x2201dca: mov    rdi,rbx
    0x2201dcd: call   QWORD PTR [rax+0xe8]
    0x2201dd3: mov    rdi,r14
    0x2201dd6: mov    rsi,rax
    0x2201dd9: call   1f8e730 <GameCore::Definition::MajorStartingUnit::SetUnit(char const*)@plt>
    0x2201dde: mov    rax,r14
    0x2201de1: add    rsp,0x8
    0x2201de5: pop    rbx
    0x2201de6: pop    r14
    0x2201de8: ret
    0x2201de9: mov    rbx,rax
    0x2201dec: mov    rdi,r14
    0x2201def: call   1e79f60 <operator delete(void*)@plt>
    0x2201df4: mov    rdi,rbx
    0x2201df7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2201c70";
}
// XP2 pending 0x2201e00
const char * GameCore::Definition::MajorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201e00: lea    rax,[rip+0xc3bdd6]        # 2e3dbdd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7fbd>
    0x2201e07: ret
    */
    throw "TODO: reconstruct 0x2201e00";
}
// XP2 pending 0x2201e10
const char * GameCore::Definition::MajorStartingUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201e10: lea    rax,[rip+0xc3bdee]        # 2e3dc05 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7fe5>
    0x2201e17: ret
    */
    throw "TODO: reconstruct 0x2201e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder
// XP2 pending 0x22997d0
const char * GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22997d0: lea    rax,[rip+0xbb74e5]        # 2e50cbc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b09c>
    0x22997d7: ret
    */
    throw "TODO: reconstruct 0x22997d0";
}
// XP2 pending 0x2299800
void GameCore::Definition::MajorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x2299800: jmp    1eecca0 <GameCore::Definition::MajorStartingUnit::SetDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    throw "TODO: reconstruct 0x2299800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder
// XP2 pending 0x2299820
const char * GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299820: lea    rax,[rip+0xbb753a]        # 2e50d61 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b141>
    0x2299827: ret
    */
    throw "TODO: reconstruct 0x2299820";
}
// XP2 pending 0x2299830
void GameCore::Definition::MajorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2299830: jmp    1f28320 <GameCore::Definition::MajorStartingUnit::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2299830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder
// XP2 pending 0x2299850
const char * GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299850: lea    rax,[rip+0xbb7596]        # 2e50ded <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b1cd>
    0x2299857: ret
    */
    throw "TODO: reconstruct 0x2299850";
}
// XP2 pending 0x2299860
void GameCore::Definition::MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2299860: jmp    1efe280 <GameCore::Definition::MajorStartingUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    throw "TODO: reconstruct 0x2299860";
}
#endif // XP2 scaffold
