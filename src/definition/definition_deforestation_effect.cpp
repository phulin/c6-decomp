
#if 0 // XP2 scaffold
// GameCore::Definition::DeforestationEffect
// XP2 pending 0x222b6a0
GameCore::Definition::DeforestationEffect::DeforestationEffect() {
    /* XP2 assembly
    0x222b6a0: push   r15
    0x222b6a2: push   r14
    0x222b6a4: push   rbx
    0x222b6a5: mov    rbx,rdi
    0x222b6a8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b6ad: mov    rax,QWORD PTR [rip+0x18f650c]        # 3b21bc0 <vtable for GameCore::Definition::DeforestationEffect+0xfd798>
    0x222b6b4: add    rax,0x10
    0x222b6b8: mov    QWORD PTR [rbx],rax
    0x222b6bb: lea    r14,[rbx+0x28]
    0x222b6bf: mov    rdi,r14
    0x222b6c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b6c7: lea    rdi,[rbx+0x30]
    0x222b6cb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b6d0: pop    rbx
    0x222b6d1: pop    r14
    0x222b6d3: pop    r15
    0x222b6d5: ret
    0x222b6d6: mov    r15,rax
    0x222b6d9: mov    rdi,r14
    0x222b6dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b6e1: jmp    222b6e6
    0x222b6e3: mov    r15,rax
    0x222b6e6: mov    rdi,rbx
    0x222b6e9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b6ee: mov    rdi,r15
    0x222b6f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b6a0";
}
// XP2 pending 0x227a530
GameCore::Definition::DeforestationEffect::~DeforestationEffect() {
    /* XP2 assembly
    0x227a530: push   rbx
    0x227a531: mov    rbx,rdi
    0x227a534: mov    rax,QWORD PTR [rip+0x18a7685]        # 3b21bc0 <vtable for GameCore::Definition::DeforestationEffect+0xfd798>
    0x227a53b: add    rax,0x10
    0x227a53f: mov    QWORD PTR [rbx],rax
    0x227a542: lea    rdi,[rbx+0x30]
    0x227a546: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a54b: lea    rdi,[rbx+0x28]
    0x227a54f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a554: mov    rdi,rbx
    0x227a557: pop    rbx
    0x227a558: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a530";
}
// XP2 pending 0x227a560
GameCore::Definition::DeforestationEffect::~DeforestationEffect() {
    /* XP2 assembly
    0x227a560: push   rbx
    0x227a561: mov    rbx,rdi
    0x227a564: call   1f6e6f0 <GameCore::Definition::DeforestationEffect::~DeforestationEffect()@plt>
    0x227a569: mov    rdi,rbx
    0x227a56c: pop    rbx
    0x227a56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a560";
}
// XP2 pending 0x222b700
void GameCore::Definition::DeforestationEffect::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222b700: mov    DWORD PTR [rdi+0x10],esi
    0x222b703: ret
    */
    throw "TODO: reconstruct 0x222b700";
}
// XP2 pending 0x295e640
uint32 GameCore::Definition::DeforestationEffect::GetCollectionIndex() const {
    /* XP2 assembly
    0x295e640: mov    eax,DWORD PTR [rdi+0x14]
    0x295e643: ret
    */
    throw "TODO: reconstruct 0x295e640";
}
// XP2 pending 0x22bc320
void GameCore::Definition::DeforestationEffect::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bc320: mov    DWORD PTR [rdi+0x14],esi
    0x22bc323: ret
    */
    throw "TODO: reconstruct 0x22bc320";
}
// XP2 pending 0x22bc850
uint32 GameCore::Definition::DeforestationEffect::GetTypeHash() const {
    /* XP2 assembly
    0x22bc850: mov    eax,DWORD PTR [rdi+0x18]
    0x22bc853: ret
    */
    throw "TODO: reconstruct 0x22bc850";
}
// XP2 pending 0x231b6f0
const char * GameCore::Definition::DeforestationEffect::GetTypeName() const {
    /* XP2 assembly
    0x231b6f0: add    rdi,0x28
    0x231b6f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b6f0";
}
// XP2 pending 0x222b710
void GameCore::Definition::DeforestationEffect::SetCO2PercentModifier(int32 cO2PercentModifier) {
    /* XP2 assembly
    0x222b710: mov    DWORD PTR [rdi+0x1c],esi
    0x222b713: ret
    */
    throw "TODO: reconstruct 0x222b710";
}
// XP2 pending 0x21f1f20
void GameCore::Definition::DeforestationEffect::SetDeforestationEffectType(const char * deforestationEffectType) {
    /* XP2 assembly
    0x21f1f20: push   r14
    0x21f1f22: push   rbx
    0x21f1f23: push   rax
    0x21f1f24: mov    rbx,rsi
    0x21f1f27: mov    r14,rdi
    0x21f1f2a: lea    rdi,[r14+0x28]
    0x21f1f2e: test   rbx,rbx
    0x21f1f31: je     21f1f45
    0x21f1f33: mov    rsi,rbx
    0x21f1f36: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1f3b: mov    rdi,rbx
    0x21f1f3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f1f43: jmp    21f1f4c
    0x21f1f45: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f1f4a: xor    eax,eax
    0x21f1f4c: mov    DWORD PTR [r14+0x18],eax
    0x21f1f50: add    rsp,0x8
    0x21f1f54: pop    rbx
    0x21f1f55: pop    r14
    0x21f1f57: ret
    */
    throw "TODO: reconstruct 0x21f1f20";
}
// XP2 pending 0x222b720
void GameCore::Definition::DeforestationEffect::SetMaxAverageDeforestation(float maxAverageDeforestation) {
    /* XP2 assembly
    0x222b720: movss  DWORD PTR [rdi+0x20],xmm0
    0x222b725: ret
    */
    throw "TODO: reconstruct 0x222b720";
}
// XP2 pending 0x295e7b0
const char * GameCore::Definition::DeforestationEffect::GetName() const {
    /* XP2 assembly
    0x295e7b0: push   rbx
    0x295e7b1: mov    rbx,rdi
    0x295e7b4: add    rbx,0x30
    0x295e7b8: mov    rdi,rbx
    0x295e7bb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x295e7c0: test   al,al
    0x295e7c2: je     295e7d5
    0x295e7c4: mov    rdi,rbx
    0x295e7c7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x295e7cc: mov    rdi,rax
    0x295e7cf: pop    rbx
    0x295e7d0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x295e7d5: xor    eax,eax
    0x295e7d7: pop    rbx
    0x295e7d8: ret
    */
    throw "TODO: reconstruct 0x295e7b0";
}
// XP2 pending 0x21f1f60
void GameCore::Definition::DeforestationEffect::SetName(const char * name) {
    /* XP2 assembly
    0x21f1f60: push   r14
    0x21f1f62: push   rbx
    0x21f1f63: push   rax
    0x21f1f64: mov    rbx,rdi
    0x21f1f67: test   rsi,rsi
    0x21f1f6a: je     21f1f96
    0x21f1f6c: mov    r14,rsp
    0x21f1f6f: mov    rdi,r14
    0x21f1f72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f1f77: add    rbx,0x30
    0x21f1f7b: mov    rdi,rbx
    0x21f1f7e: mov    rsi,r14
    0x21f1f81: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f1f86: mov    rdi,rsp
    0x21f1f89: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f1f8e: add    rsp,0x8
    0x21f1f92: pop    rbx
    0x21f1f93: pop    r14
    0x21f1f95: ret
    0x21f1f96: add    rbx,0x30
    0x21f1f9a: mov    rdi,rbx
    0x21f1f9d: add    rsp,0x8
    0x21f1fa1: pop    rbx
    0x21f1fa2: pop    r14
    0x21f1fa4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f1fa9: mov    rbx,rax
    0x21f1fac: mov    rdi,rsp
    0x21f1faf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f1fb4: mov    rdi,rbx
    0x21f1fb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f1f60";
}
// XP2 pending 0x231b6c0
void GameCore::Definition::DeforestationEffect::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b6c0: push   r14
    0x231b6c2: push   rbx
    0x231b6c3: push   rax
    0x231b6c4: mov    r14,rsi
    0x231b6c7: mov    rbx,rdi
    0x231b6ca: call   1e58870 <GameCore::Definition::DeforestationEffect::GetTypeName() const@plt>
    0x231b6cf: mov    rdi,rbx
    0x231b6d2: mov    rsi,r14
    0x231b6d5: mov    rdx,rax
    0x231b6d8: add    rsp,0x8
    0x231b6dc: pop    rbx
    0x231b6dd: pop    r14
    0x231b6df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DeforestationEffectCollectionBuilder
// XP2 pending 0x21f1fc0
GameCore::Definition::DeforestationEffect * GameCore::Definition::DeforestationEffectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1fc0: push   r14
    0x21f1fc2: push   rbx
    0x21f1fc3: push   rax
    0x21f1fc4: mov    rbx,rdi
    0x21f1fc7: mov    edi,0x40
    0x21f1fcc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1fd1: mov    r14,rax
    0x21f1fd4: xorps  xmm0,xmm0
    0x21f1fd7: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f1fdc: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f1fe1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f1fe6: movaps XMMWORD PTR [r14],xmm0
    0x21f1fea: mov    rdi,r14
    0x21f1fed: call   1fafe90 <GameCore::Definition::DeforestationEffect::DeforestationEffect()@plt>
    0x21f1ff2: mov    rax,QWORD PTR [rbx]
    0x21f1ff5: xor    esi,esi
    0x21f1ff7: mov    rdi,rbx
    0x21f1ffa: call   QWORD PTR [rax+0xf8]
    0x21f2000: mov    rdi,r14
    0x21f2003: mov    esi,eax
    0x21f2005: call   1ef7ca0 <GameCore::Definition::DeforestationEffect::SetDatabaseRowId(int)@plt>
    0x21f200a: mov    rax,QWORD PTR [rbx]
    0x21f200d: mov    esi,0x1
    0x21f2012: mov    rdi,rbx
    0x21f2015: call   QWORD PTR [rax+0xf8]
    0x21f201b: mov    rdi,r14
    0x21f201e: mov    esi,eax
    0x21f2020: call   1e88fa0 <GameCore::Definition::DeforestationEffect::SetCO2PercentModifier(int)@plt>
    0x21f2025: mov    rax,QWORD PTR [rbx]
    0x21f2028: mov    esi,0x2
    0x21f202d: mov    rdi,rbx
    0x21f2030: call   QWORD PTR [rax+0xe8]
    0x21f2036: mov    rdi,r14
    0x21f2039: mov    rsi,rax
    0x21f203c: call   1f1d3e0 <GameCore::Definition::DeforestationEffect::SetDeforestationEffectType(char const*)@plt>
    0x21f2041: mov    rax,QWORD PTR [rbx]
    0x21f2044: mov    esi,0x3
    0x21f2049: mov    rdi,rbx
    0x21f204c: call   QWORD PTR [rax+0x118]
    0x21f2052: mov    rdi,r14
    0x21f2055: call   1e543a0 <GameCore::Definition::DeforestationEffect::SetMaxAverageDeforestation(float)@plt>
    0x21f205a: mov    rax,QWORD PTR [rbx]
    0x21f205d: mov    esi,0x4
    0x21f2062: mov    rdi,rbx
    0x21f2065: call   QWORD PTR [rax+0xd0]
    0x21f206b: cmp    eax,0x5
    0x21f206e: jne    21f2077
    0x21f2070: xor    esi,esi
    0x21f2072: mov    rdi,r14
    0x21f2075: jmp    21f208e
    0x21f2077: mov    rax,QWORD PTR [rbx]
    0x21f207a: mov    esi,0x4
    0x21f207f: mov    rdi,rbx
    0x21f2082: call   QWORD PTR [rax+0xe8]
    0x21f2088: mov    rdi,r14
    0x21f208b: mov    rsi,rax
    0x21f208e: call   1fa3830 <GameCore::Definition::DeforestationEffect::SetName(char const*)@plt>
    0x21f2093: mov    rax,r14
    0x21f2096: add    rsp,0x8
    0x21f209a: pop    rbx
    0x21f209b: pop    r14
    0x21f209d: ret
    0x21f209e: mov    rbx,rax
    0x21f20a1: mov    rdi,r14
    0x21f20a4: call   1e79f60 <operator delete(void*)@plt>
    0x21f20a9: mov    rdi,rbx
    0x21f20ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f1fc0";
}
// XP2 pending 0x21f20c0
const char * GameCore::Definition::DeforestationEffectCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f20c0: lea    rax,[rip+0xc46a3c]        # 2e38b03 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2ee3>
    0x21f20c7: ret
    */
    throw "TODO: reconstruct 0x21f20c0";
}
// XP2 pending 0x21f20d0
const char * GameCore::Definition::DeforestationEffectCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f20d0: lea    rax,[rip+0xc46a56]        # 2e38b2d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2f0d>
    0x21f20d7: ret
    */
    throw "TODO: reconstruct 0x21f20d0";
}
#endif // XP2 scaffold
