
#if 0 // XP2 scaffold
// GameCore::Definition::StartEra_XP2
// XP2 pending 0x226f080
GameCore::Definition::StartEra_XP2::StartEra_XP2() {
    /* XP2 assembly
    0x226f080: push   r14
    0x226f082: push   rbx
    0x226f083: push   rax
    0x226f084: mov    rbx,rdi
    0x226f087: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f08c: mov    rax,QWORD PTR [rip+0x189c80d]        # 3b0b8a0 <vtable for GameCore::Definition::StartEra_XP2+0xe40f8>
    0x226f093: add    rax,0x10
    0x226f097: mov    QWORD PTR [rbx],rax
    0x226f09a: lea    rdi,[rbx+0x20]
    0x226f09e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f0a3: add    rsp,0x8
    0x226f0a7: pop    rbx
    0x226f0a8: pop    r14
    0x226f0aa: ret
    0x226f0ab: mov    r14,rax
    0x226f0ae: mov    rdi,rbx
    0x226f0b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f0b6: mov    rdi,r14
    0x226f0b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226f080";
}
// XP2 pending 0x22805e0
GameCore::Definition::StartEra_XP2::~StartEra_XP2() {
    /* XP2 assembly
    0x22805e0: push   rbx
    0x22805e1: mov    rbx,rdi
    0x22805e4: mov    rax,QWORD PTR [rip+0x188b2b5]        # 3b0b8a0 <vtable for GameCore::Definition::StartEra_XP2+0xe40f8>
    0x22805eb: add    rax,0x10
    0x22805ef: mov    QWORD PTR [rbx],rax
    0x22805f2: lea    rdi,[rbx+0x20]
    0x22805f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22805fb: mov    rdi,rbx
    0x22805fe: pop    rbx
    0x22805ff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22805e0";
}
// XP2 pending 0x2280610
GameCore::Definition::StartEra_XP2::~StartEra_XP2() {
    /* XP2 assembly
    0x2280610: push   rbx
    0x2280611: mov    rbx,rdi
    0x2280614: call   1fa5be0 <GameCore::Definition::StartEra_XP2::~StartEra_XP2()@plt>
    0x2280619: mov    rdi,rbx
    0x228061c: pop    rbx
    0x228061d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280610";
}
// XP2 pending 0x226f0c0
void GameCore::Definition::StartEra_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226f0c0: mov    DWORD PTR [rdi+0x10],esi
    0x226f0c3: ret
    */
    throw "TODO: reconstruct 0x226f0c0";
}
// XP2 pending 0x2306e20
void GameCore::Definition::StartEra_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2306e20: mov    DWORD PTR [rdi+0x14],esi
    0x2306e23: ret
    */
    throw "TODO: reconstruct 0x2306e20";
}
// XP2 pending 0x231e5d0
const char * GameCore::Definition::StartEra_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231e5d0: push   rbx
    0x231e5d1: mov    rbx,rdi
    0x231e5d4: add    rbx,0x20
    0x231e5d8: mov    rdi,rbx
    0x231e5db: call   1f17730 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator bool() const@plt>
    0x231e5e0: test   al,al
    0x231e5e2: je     231e5f5
    0x231e5e4: mov    rdi,rbx
    0x231e5e7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x231e5ec: mov    rdi,rax
    0x231e5ef: pop    rbx
    0x231e5f0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x231e5f5: xor    eax,eax
    0x231e5f7: pop    rbx
    0x231e5f8: ret
    */
    throw "TODO: reconstruct 0x231e5d0";
}
// XP2 pending 0x226f0d0
void GameCore::Definition::StartEra_XP2::SetDiploVP(int32 diploVP) {
    /* XP2 assembly
    0x226f0d0: mov    DWORD PTR [rdi+0x1c],esi
    0x226f0d3: ret
    */
    throw "TODO: reconstruct 0x226f0d0";
}
// XP2 pending 0x22183e0
void GameCore::Definition::StartEra_XP2::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x22183e0: push   r15
    0x22183e2: push   r14
    0x22183e4: push   rbx
    0x22183e5: sub    rsp,0x10
    0x22183e9: mov    rbx,rsi
    0x22183ec: mov    r14,rdi
    0x22183ef: test   rbx,rbx
    0x22183f2: je     2218424
    0x22183f4: lea    r15,[rsp+0x8]
    0x22183f9: mov    rdi,r15
    0x22183fc: mov    rsi,rbx
    0x22183ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2218404: lea    rdi,[r14+0x20]
    0x2218408: mov    rsi,r15
    0x221840b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2218410: lea    rdi,[rsp+0x8]
    0x2218415: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221841a: mov    rdi,rbx
    0x221841d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2218422: jmp    221842f
    0x2218424: lea    rdi,[r14+0x20]
    0x2218428: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221842d: xor    eax,eax
    0x221842f: mov    DWORD PTR [r14+0x18],eax
    0x2218433: add    rsp,0x10
    0x2218437: pop    rbx
    0x2218438: pop    r14
    0x221843a: pop    r15
    0x221843c: ret
    0x221843d: mov    rbx,rax
    0x2218440: lea    rdi,[rsp+0x8]
    0x2218445: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221844a: mov    rdi,rbx
    0x221844d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22183e0";
}
// XP2 pending 0x231e5a0
void GameCore::Definition::StartEra_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e5a0: push   r14
    0x231e5a2: push   rbx
    0x231e5a3: push   rax
    0x231e5a4: mov    r14,rsi
    0x231e5a7: mov    rbx,rdi
    0x231e5aa: call   1f31640 <GameCore::Definition::StartEra_XP2::GetTypeName() const@plt>
    0x231e5af: mov    rdi,rbx
    0x231e5b2: mov    rsi,r14
    0x231e5b5: mov    rdx,rax
    0x231e5b8: add    rsp,0x8
    0x231e5bc: pop    rbx
    0x231e5bd: pop    r14
    0x231e5bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartEra_XP2CollectionBuilder
// XP2 pending 0x2218460
GameCore::Definition::StartEra_XP2 * GameCore::Definition::StartEra_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218460: push   r14
    0x2218462: push   rbx
    0x2218463: push   rax
    0x2218464: mov    rbx,rdi
    0x2218467: mov    edi,0x30
    0x221846c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218471: mov    r14,rax
    0x2218474: xorps  xmm0,xmm0
    0x2218477: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221847c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2218481: movaps XMMWORD PTR [r14],xmm0
    0x2218485: mov    rdi,r14
    0x2218488: call   1f915a0 <GameCore::Definition::StartEra_XP2::StartEra_XP2()@plt>
    0x221848d: mov    rax,QWORD PTR [rbx]
    0x2218490: xor    esi,esi
    0x2218492: mov    rdi,rbx
    0x2218495: call   QWORD PTR [rax+0xf8]
    0x221849b: mov    rdi,r14
    0x221849e: mov    esi,eax
    0x22184a0: call   1e3e200 <GameCore::Definition::StartEra_XP2::SetDatabaseRowId(int)@plt>
    0x22184a5: mov    rax,QWORD PTR [rbx]
    0x22184a8: mov    esi,0x1
    0x22184ad: mov    rdi,rbx
    0x22184b0: call   QWORD PTR [rax+0xf8]
    0x22184b6: mov    rdi,r14
    0x22184b9: mov    esi,eax
    0x22184bb: call   1e331a0 <GameCore::Definition::StartEra_XP2::SetDiploVP(int)@plt>
    0x22184c0: mov    rax,QWORD PTR [rbx]
    0x22184c3: mov    esi,0x2
    0x22184c8: mov    rdi,rbx
    0x22184cb: call   QWORD PTR [rax+0xd0]
    0x22184d1: cmp    eax,0x5
    0x22184d4: jne    22184dd
    0x22184d6: xor    esi,esi
    0x22184d8: mov    rdi,r14
    0x22184db: jmp    22184f4
    0x22184dd: mov    rax,QWORD PTR [rbx]
    0x22184e0: mov    esi,0x2
    0x22184e5: mov    rdi,rbx
    0x22184e8: call   QWORD PTR [rax+0xe8]
    0x22184ee: mov    rdi,r14
    0x22184f1: mov    rsi,rax
    0x22184f4: call   1f68e80 <GameCore::Definition::StartEra_XP2::SetEraType(char const*)@plt>
    0x22184f9: mov    rax,r14
    0x22184fc: add    rsp,0x8
    0x2218500: pop    rbx
    0x2218501: pop    r14
    0x2218503: ret
    0x2218504: mov    rbx,rax
    0x2218507: mov    rdi,r14
    0x221850a: call   1e79f60 <operator delete(void*)@plt>
    0x221850f: mov    rdi,rbx
    0x2218512: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2218460";
}
// XP2 pending 0x2218520
const char * GameCore::Definition::StartEra_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218520: lea    rax,[rip+0xc29556]        # 2e41a7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbe5d>
    0x2218527: ret
    */
    throw "TODO: reconstruct 0x2218520";
}
// XP2 pending 0x2218530
const char * GameCore::Definition::StartEra_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218530: lea    rax,[rip+0xc29569]        # 2e41aa0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbe80>
    0x2218537: ret
    */
    throw "TODO: reconstruct 0x2218530";
}
#endif // XP2 scaffold
