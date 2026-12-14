
#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeature
// XP2 pending 0x223cae0
GameCore::Definition::Improvement_ValidFeature::Improvement_ValidFeature() {
    /* XP2 assembly
    0x223cae0: push   r15
    0x223cae2: push   r14
    0x223cae4: push   r13
    0x223cae6: push   r12
    0x223cae8: push   rbx
    0x223cae9: mov    rbx,rdi
    0x223caec: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223caf1: mov    rax,QWORD PTR [rip+0x18dc560]        # 3b19058 <vtable for GameCore::Definition::Improvement_ValidFeature+0xf3430>
    0x223caf8: add    rax,0x10
    0x223cafc: mov    QWORD PTR [rbx],rax
    0x223caff: lea    r14,[rbx+0x18]
    0x223cb03: mov    rdi,r14
    0x223cb06: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cb0b: lea    r15,[rbx+0x20]
    0x223cb0f: mov    rdi,r15
    0x223cb12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cb17: lea    r13,[rbx+0x28]
    0x223cb1b: mov    rdi,r13
    0x223cb1e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223cb23: lea    rdi,[rbx+0x38]
    0x223cb27: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223cb2c: pop    rbx
    0x223cb2d: pop    r12
    0x223cb2f: pop    r13
    0x223cb31: pop    r14
    0x223cb33: pop    r15
    0x223cb35: ret
    0x223cb36: mov    r12,rax
    0x223cb39: mov    rdi,r13
    0x223cb3c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223cb41: jmp    223cb46
    0x223cb43: mov    r12,rax
    0x223cb46: mov    rdi,r15
    0x223cb49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cb4e: jmp    223cb53
    0x223cb50: mov    r12,rax
    0x223cb53: mov    rdi,r14
    0x223cb56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cb5b: jmp    223cb60
    0x223cb5d: mov    r12,rax
    0x223cb60: mov    rdi,rbx
    0x223cb63: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223cb68: mov    rdi,r12
    0x223cb6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223cae0";
}
// XP2 pending 0x227d8c0
GameCore::Definition::Improvement_ValidFeature::~Improvement_ValidFeature() {
    /* XP2 assembly
    0x227d8c0: push   rbx
    0x227d8c1: mov    rbx,rdi
    0x227d8c4: mov    rax,QWORD PTR [rip+0x189b78d]        # 3b19058 <vtable for GameCore::Definition::Improvement_ValidFeature+0xf3430>
    0x227d8cb: add    rax,0x10
    0x227d8cf: mov    QWORD PTR [rbx],rax
    0x227d8d2: lea    rdi,[rbx+0x38]
    0x227d8d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d8db: lea    rdi,[rbx+0x28]
    0x227d8df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d8e4: lea    rdi,[rbx+0x20]
    0x227d8e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d8ed: lea    rdi,[rbx+0x18]
    0x227d8f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d8f6: mov    rdi,rbx
    0x227d8f9: pop    rbx
    0x227d8fa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d8c0";
}
// XP2 pending 0x227d900
GameCore::Definition::Improvement_ValidFeature::~Improvement_ValidFeature() {
    /* XP2 assembly
    0x227d900: push   rbx
    0x227d901: mov    rbx,rdi
    0x227d904: call   1e916a0 <GameCore::Definition::Improvement_ValidFeature::~Improvement_ValidFeature()@plt>
    0x227d909: mov    rdi,rbx
    0x227d90c: pop    rbx
    0x227d90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d900";
}
// XP2 pending 0x2298dc0
int32 GameCore::Definition::Improvement_ValidFeature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2298dc0: mov    eax,DWORD PTR [rdi+0x10]
    0x2298dc3: ret
    */
    throw "TODO: reconstruct 0x2298dc0";
}
// XP2 pending 0x223cb70
void GameCore::Definition::Improvement_ValidFeature::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223cb70: mov    DWORD PTR [rdi+0x10],esi
    0x223cb73: ret
    */
    throw "TODO: reconstruct 0x223cb70";
}
// XP2 pending 0x22e02f0
void GameCore::Definition::Improvement_ValidFeature::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e02f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e02f3: ret
    */
    throw "TODO: reconstruct 0x22e02f0";
}
// XP2 pending 0x22008d0
void GameCore::Definition::Improvement_ValidFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x22008d0: add    rdi,0x18
    0x22008d4: test   rsi,rsi
    0x22008d7: je     22008de
    0x22008d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22008de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22008d0";
}
// XP2 pending 0x22008f0
void GameCore::Definition::Improvement_ValidFeature::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x22008f0: add    rdi,0x20
    0x22008f4: test   rsi,rsi
    0x22008f7: je     22008fe
    0x22008f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22008fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22008f0";
}
// XP2 pending 0x2200910
void GameCore::Definition::Improvement_ValidFeature::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2200910: push   r14
    0x2200912: push   rbx
    0x2200913: push   rax
    0x2200914: mov    rbx,rdi
    0x2200917: test   rsi,rsi
    0x220091a: je     2200946
    0x220091c: mov    r14,rsp
    0x220091f: mov    rdi,r14
    0x2200922: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200927: add    rbx,0x28
    0x220092b: mov    rdi,rbx
    0x220092e: mov    rsi,r14
    0x2200931: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200936: mov    rdi,rsp
    0x2200939: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220093e: add    rsp,0x8
    0x2200942: pop    rbx
    0x2200943: pop    r14
    0x2200945: ret
    0x2200946: add    rbx,0x28
    0x220094a: mov    rdi,rbx
    0x220094d: add    rsp,0x8
    0x2200951: pop    rbx
    0x2200952: pop    r14
    0x2200954: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200959: mov    rbx,rax
    0x220095c: mov    rdi,rsp
    0x220095f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200964: mov    rdi,rbx
    0x2200967: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200910";
}
// XP2 pending 0x2200970
void GameCore::Definition::Improvement_ValidFeature::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2200970: push   r14
    0x2200972: push   rbx
    0x2200973: push   rax
    0x2200974: mov    rbx,rdi
    0x2200977: test   rsi,rsi
    0x220097a: je     22009a6
    0x220097c: mov    r14,rsp
    0x220097f: mov    rdi,r14
    0x2200982: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200987: add    rbx,0x38
    0x220098b: mov    rdi,rbx
    0x220098e: mov    rsi,r14
    0x2200991: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200996: mov    rdi,rsp
    0x2200999: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220099e: add    rsp,0x8
    0x22009a2: pop    rbx
    0x22009a3: pop    r14
    0x22009a5: ret
    0x22009a6: add    rbx,0x38
    0x22009aa: mov    rdi,rbx
    0x22009ad: add    rsp,0x8
    0x22009b1: pop    rbx
    0x22009b2: pop    r14
    0x22009b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22009b9: mov    rbx,rax
    0x22009bc: mov    rdi,rsp
    0x22009bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22009c4: mov    rdi,rbx
    0x22009c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2200970";
}
// XP2 pending 0x2298de0
void GameCore::Definition::Improvement_ValidFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2298de0: mov    QWORD PTR [rdi+0x48],rsi
    0x2298de4: ret
    */
    throw "TODO: reconstruct 0x2298de0";
}
// XP2 pending 0x2298e10
void GameCore::Definition::Improvement_ValidFeature::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298e10: mov    QWORD PTR [rdi+0x50],rsi
    0x2298e14: ret
    */
    throw "TODO: reconstruct 0x2298e10";
}
// XP2 pending 0x2298e40
void GameCore::Definition::Improvement_ValidFeature::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298e40: mov    QWORD PTR [rdi+0x58],rsi
    0x2298e44: ret
    */
    throw "TODO: reconstruct 0x2298e40";
}
// XP2 pending 0x231cb60
void GameCore::Definition::Improvement_ValidFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb60: ret
    */
    throw "TODO: reconstruct 0x231cb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeatureCollectionBuilder
// XP2 pending 0x22009d0
GameCore::Definition::Improvement_ValidFeature * GameCore::Definition::Improvement_ValidFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22009d0: push   r14
    0x22009d2: push   rbx
    0x22009d3: push   rax
    0x22009d4: mov    rbx,rdi
    0x22009d7: mov    edi,0x60
    0x22009dc: call   1e72570 <operator new(unsigned long)@plt>
    0x22009e1: mov    r14,rax
    0x22009e4: xorps  xmm0,xmm0
    0x22009e7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x22009ec: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22009f1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22009f6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22009fb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2200a00: movaps XMMWORD PTR [r14],xmm0
    0x2200a04: mov    rdi,r14
    0x2200a07: call   1ea53d0 <GameCore::Definition::Improvement_ValidFeature::Improvement_ValidFeature()@plt>
    0x2200a0c: mov    rax,QWORD PTR [rbx]
    0x2200a0f: xor    esi,esi
    0x2200a11: mov    rdi,rbx
    0x2200a14: call   QWORD PTR [rax+0xf8]
    0x2200a1a: mov    rdi,r14
    0x2200a1d: mov    esi,eax
    0x2200a1f: call   1e04aa0 <GameCore::Definition::Improvement_ValidFeature::SetDatabaseRowId(int)@plt>
    0x2200a24: mov    rax,QWORD PTR [rbx]
    0x2200a27: mov    esi,0x1
    0x2200a2c: mov    rdi,rbx
    0x2200a2f: call   QWORD PTR [rax+0xe8]
    0x2200a35: mov    rdi,r14
    0x2200a38: mov    rsi,rax
    0x2200a3b: call   1e5a860 <GameCore::Definition::Improvement_ValidFeature::SetFeatureType(char const*)@plt>
    0x2200a40: mov    rax,QWORD PTR [rbx]
    0x2200a43: mov    esi,0x2
    0x2200a48: mov    rdi,rbx
    0x2200a4b: call   QWORD PTR [rax+0xe8]
    0x2200a51: mov    rdi,r14
    0x2200a54: mov    rsi,rax
    0x2200a57: call   1ee5570 <GameCore::Definition::Improvement_ValidFeature::SetImprovementType(char const*)@plt>
    0x2200a5c: mov    rax,QWORD PTR [rbx]
    0x2200a5f: mov    esi,0x3
    0x2200a64: mov    rdi,rbx
    0x2200a67: call   QWORD PTR [rax+0xd0]
    0x2200a6d: cmp    eax,0x5
    0x2200a70: jne    2200a79
    0x2200a72: xor    esi,esi
    0x2200a74: mov    rdi,r14
    0x2200a77: jmp    2200a90
    0x2200a79: mov    rax,QWORD PTR [rbx]
    0x2200a7c: mov    esi,0x3
    0x2200a81: mov    rdi,rbx
    0x2200a84: call   QWORD PTR [rax+0xe8]
    0x2200a8a: mov    rdi,r14
    0x2200a8d: mov    rsi,rax
    0x2200a90: call   1e35250 <GameCore::Definition::Improvement_ValidFeature::SetPrereqCivic(char const*)@plt>
    0x2200a95: mov    rax,QWORD PTR [rbx]
    0x2200a98: mov    esi,0x4
    0x2200a9d: mov    rdi,rbx
    0x2200aa0: call   QWORD PTR [rax+0xd0]
    0x2200aa6: cmp    eax,0x5
    0x2200aa9: jne    2200ab2
    0x2200aab: xor    esi,esi
    0x2200aad: mov    rdi,r14
    0x2200ab0: jmp    2200ac9
    0x2200ab2: mov    rax,QWORD PTR [rbx]
    0x2200ab5: mov    esi,0x4
    0x2200aba: mov    rdi,rbx
    0x2200abd: call   QWORD PTR [rax+0xe8]
    0x2200ac3: mov    rdi,r14
    0x2200ac6: mov    rsi,rax
    0x2200ac9: call   1eae260 <GameCore::Definition::Improvement_ValidFeature::SetPrereqTech(char const*)@plt>
    0x2200ace: mov    rax,r14
    0x2200ad1: add    rsp,0x8
    0x2200ad5: pop    rbx
    0x2200ad6: pop    r14
    0x2200ad8: ret
    0x2200ad9: mov    rbx,rax
    0x2200adc: mov    rdi,r14
    0x2200adf: call   1e79f60 <operator delete(void*)@plt>
    0x2200ae4: mov    rdi,rbx
    0x2200ae7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22009d0";
}
// XP2 pending 0x2200af0
const char * GameCore::Definition::Improvement_ValidFeatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200af0: lea    rax,[rip+0xc3ca95]        # 2e3d58c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x796c>
    0x2200af7: ret
    */
    throw "TODO: reconstruct 0x2200af0";
}
// XP2 pending 0x2200b00
const char * GameCore::Definition::Improvement_ValidFeatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200b00: lea    rax,[rip+0xc3cab4]        # 2e3d5bb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x799b>
    0x2200b07: ret
    */
    throw "TODO: reconstruct 0x2200b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder
// XP2 pending 0x2298d90
const char * GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298d90: lea    rax,[rip+0xbb746c]        # 2e50203 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a5e3>
    0x2298d97: ret
    */
    throw "TODO: reconstruct 0x2298d90";
}
// XP2 pending 0x2298dd0
void GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2298dd0: jmp    1f3cda0 <GameCore::Definition::Improvement_ValidFeature::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x2298dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder
// XP2 pending 0x2298df0
const char * GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298df0: lea    rax,[rip+0xbb74af]        # 2e502a6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a686>
    0x2298df7: ret
    */
    throw "TODO: reconstruct 0x2298df0";
}
// XP2 pending 0x2298e00
void GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298e00: jmp    1f91350 <GameCore::Definition::Improvement_ValidFeature::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2298e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder
// XP2 pending 0x2298e20
const char * GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298e20: lea    rax,[rip+0xbb751e]        # 2e50345 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a725>
    0x2298e27: ret
    */
    throw "TODO: reconstruct 0x2298e20";
}
// XP2 pending 0x2298e30
void GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298e30: jmp    1e5b820 <GameCore::Definition::Improvement_ValidFeature::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2298e30";
}
#endif // XP2 scaffold
