
#if 0 // XP2 scaffold
// GameCore::Definition::War
// XP2 pending 0x22779e0
GameCore::Definition::War::War() {
    /* XP2 assembly
    0x22779e0: push   r15
    0x22779e2: push   r14
    0x22779e4: push   r12
    0x22779e6: push   rbx
    0x22779e7: push   rax
    0x22779e8: mov    rbx,rdi
    0x22779eb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22779f0: mov    rax,QWORD PTR [rip+0x18991a1]        # 3b10b98 <vtable for GameCore::Definition::War+0xe8770>
    0x22779f7: add    rax,0x10
    0x22779fb: mov    QWORD PTR [rbx],rax
    0x22779fe: lea    r14,[rbx+0x20]
    0x2277a02: mov    rdi,r14
    0x2277a05: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277a0a: lea    r12,[rbx+0x28]
    0x2277a0e: mov    rdi,r12
    0x2277a11: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277a16: lea    rdi,[rbx+0x38]
    0x2277a1a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277a1f: add    rsp,0x8
    0x2277a23: pop    rbx
    0x2277a24: pop    r12
    0x2277a26: pop    r14
    0x2277a28: pop    r15
    0x2277a2a: ret
    0x2277a2b: mov    r15,rax
    0x2277a2e: mov    rdi,r12
    0x2277a31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2277a36: jmp    2277a3b
    0x2277a38: mov    r15,rax
    0x2277a3b: mov    rdi,r14
    0x2277a3e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277a43: jmp    2277a48
    0x2277a45: mov    r15,rax
    0x2277a48: mov    rdi,rbx
    0x2277a4b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277a50: mov    rdi,r15
    0x2277a53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22779e0";
}
// XP2 pending 0x2281df0
GameCore::Definition::War::~War() {
    /* XP2 assembly
    0x2281df0: push   rbx
    0x2281df1: mov    rbx,rdi
    0x2281df4: mov    rax,QWORD PTR [rip+0x188ed9d]        # 3b10b98 <vtable for GameCore::Definition::War+0xe8770>
    0x2281dfb: add    rax,0x10
    0x2281dff: mov    QWORD PTR [rbx],rax
    0x2281e02: lea    rdi,[rbx+0x38]
    0x2281e06: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281e0b: lea    rdi,[rbx+0x28]
    0x2281e0f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281e14: lea    rdi,[rbx+0x20]
    0x2281e18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281e1d: mov    rdi,rbx
    0x2281e20: pop    rbx
    0x2281e21: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281df0";
}
// XP2 pending 0x2281e30
GameCore::Definition::War::~War() {
    /* XP2 assembly
    0x2281e30: push   rbx
    0x2281e31: mov    rbx,rdi
    0x2281e34: call   1f7fa60 <GameCore::Definition::War::~War()@plt>
    0x2281e39: mov    rdi,rbx
    0x2281e3c: pop    rbx
    0x2281e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281e30";
}
// XP2 pending 0x2277a60
void GameCore::Definition::War::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2277a60: mov    DWORD PTR [rdi+0x10],esi
    0x2277a63: ret
    */
    throw "TODO: reconstruct 0x2277a60";
}
// XP2 pending 0x295d020
uint32 GameCore::Definition::War::GetCollectionIndex() const {
    /* XP2 assembly
    0x295d020: mov    eax,DWORD PTR [rdi+0x14]
    0x295d023: ret
    */
    throw "TODO: reconstruct 0x295d020";
}
// XP2 pending 0x2319130
void GameCore::Definition::War::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2319130: mov    DWORD PTR [rdi+0x14],esi
    0x2319133: ret
    */
    throw "TODO: reconstruct 0x2319130";
}
// XP2 pending 0x231f410
const char * GameCore::Definition::War::GetTypeName() const {
    /* XP2 assembly
    0x231f410: add    rdi,0x20
    0x231f414: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231f410";
}
// XP2 pending 0x221f5b0
void GameCore::Definition::War::SetDescription(const char * description) {
    /* XP2 assembly
    0x221f5b0: push   r14
    0x221f5b2: push   rbx
    0x221f5b3: push   rax
    0x221f5b4: mov    rbx,rdi
    0x221f5b7: test   rsi,rsi
    0x221f5ba: je     221f5e6
    0x221f5bc: mov    r14,rsp
    0x221f5bf: mov    rdi,r14
    0x221f5c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221f5c7: add    rbx,0x28
    0x221f5cb: mov    rdi,rbx
    0x221f5ce: mov    rsi,r14
    0x221f5d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221f5d6: mov    rdi,rsp
    0x221f5d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f5de: add    rsp,0x8
    0x221f5e2: pop    rbx
    0x221f5e3: pop    r14
    0x221f5e5: ret
    0x221f5e6: add    rbx,0x28
    0x221f5ea: mov    rdi,rbx
    0x221f5ed: add    rsp,0x8
    0x221f5f1: pop    rbx
    0x221f5f2: pop    r14
    0x221f5f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221f5f9: mov    rbx,rax
    0x221f5fc: mov    rdi,rsp
    0x221f5ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f604: mov    rdi,rbx
    0x221f607: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f5b0";
}
// XP2 pending 0x221f610
void GameCore::Definition::War::SetName(const char * name) {
    /* XP2 assembly
    0x221f610: push   r14
    0x221f612: push   rbx
    0x221f613: push   rax
    0x221f614: mov    rbx,rdi
    0x221f617: test   rsi,rsi
    0x221f61a: je     221f646
    0x221f61c: mov    r14,rsp
    0x221f61f: mov    rdi,r14
    0x221f622: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221f627: add    rbx,0x38
    0x221f62b: mov    rdi,rbx
    0x221f62e: mov    rsi,r14
    0x221f631: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221f636: mov    rdi,rsp
    0x221f639: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f63e: add    rsp,0x8
    0x221f642: pop    rbx
    0x221f643: pop    r14
    0x221f645: ret
    0x221f646: add    rbx,0x38
    0x221f64a: mov    rdi,rbx
    0x221f64d: add    rsp,0x8
    0x221f651: pop    rbx
    0x221f652: pop    r14
    0x221f654: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221f659: mov    rbx,rax
    0x221f65c: mov    rdi,rsp
    0x221f65f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221f664: mov    rdi,rbx
    0x221f667: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f610";
}
// XP2 pending 0x221f670
void GameCore::Definition::War::SetWarType(const char * warType) {
    /* XP2 assembly
    0x221f670: push   r14
    0x221f672: push   rbx
    0x221f673: push   rax
    0x221f674: mov    rbx,rsi
    0x221f677: mov    r14,rdi
    0x221f67a: lea    rdi,[r14+0x20]
    0x221f67e: test   rbx,rbx
    0x221f681: je     221f695
    0x221f683: mov    rsi,rbx
    0x221f686: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f68b: mov    rdi,rbx
    0x221f68e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f693: jmp    221f69c
    0x221f695: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f69a: xor    eax,eax
    0x221f69c: mov    DWORD PTR [r14+0x18],eax
    0x221f6a0: add    rsp,0x8
    0x221f6a4: pop    rbx
    0x221f6a5: pop    r14
    0x221f6a7: ret
    */
    throw "TODO: reconstruct 0x221f670";
}
// XP2 pending 0x231f3e0
void GameCore::Definition::War::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f3e0: push   r14
    0x231f3e2: push   rbx
    0x231f3e3: push   rax
    0x231f3e4: mov    r14,rsi
    0x231f3e7: mov    rbx,rdi
    0x231f3ea: call   1f52aa0 <GameCore::Definition::War::GetTypeName() const@plt>
    0x231f3ef: mov    rdi,rbx
    0x231f3f2: mov    rsi,r14
    0x231f3f5: mov    rdx,rax
    0x231f3f8: add    rsp,0x8
    0x231f3fc: pop    rbx
    0x231f3fd: pop    r14
    0x231f3ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::WarCollectionBuilder
// XP2 pending 0x221f6b0
GameCore::Definition::War * GameCore::Definition::WarCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f6b0: push   r14
    0x221f6b2: push   rbx
    0x221f6b3: push   rax
    0x221f6b4: mov    r14,rdi
    0x221f6b7: mov    edi,0x48
    0x221f6bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221f6c1: mov    rbx,rax
    0x221f6c4: xorps  xmm0,xmm0
    0x221f6c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221f6cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f6cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f6d3: movaps XMMWORD PTR [rbx],xmm0
    0x221f6d6: mov    QWORD PTR [rbx+0x40],0x0
    0x221f6de: mov    rdi,rbx
    0x221f6e1: call   1e7f910 <GameCore::Definition::War::War()@plt>
    0x221f6e6: mov    rax,QWORD PTR [r14]
    0x221f6e9: xor    esi,esi
    0x221f6eb: mov    rdi,r14
    0x221f6ee: call   QWORD PTR [rax+0xf8]
    0x221f6f4: mov    rdi,rbx
    0x221f6f7: mov    esi,eax
    0x221f6f9: call   1f97a90 <GameCore::Definition::War::SetDatabaseRowId(int)@plt>
    0x221f6fe: mov    rax,QWORD PTR [r14]
    0x221f701: mov    esi,0x1
    0x221f706: mov    rdi,r14
    0x221f709: call   QWORD PTR [rax+0xd0]
    0x221f70f: cmp    eax,0x5
    0x221f712: jne    221f71b
    0x221f714: xor    esi,esi
    0x221f716: mov    rdi,rbx
    0x221f719: jmp    221f732
    0x221f71b: mov    rax,QWORD PTR [r14]
    0x221f71e: mov    esi,0x1
    0x221f723: mov    rdi,r14
    0x221f726: call   QWORD PTR [rax+0xe8]
    0x221f72c: mov    rdi,rbx
    0x221f72f: mov    rsi,rax
    0x221f732: call   1f30240 <GameCore::Definition::War::SetDescription(char const*)@plt>
    0x221f737: mov    rax,QWORD PTR [r14]
    0x221f73a: mov    esi,0x2
    0x221f73f: mov    rdi,r14
    0x221f742: call   QWORD PTR [rax+0xd0]
    0x221f748: cmp    eax,0x5
    0x221f74b: jne    221f754
    0x221f74d: xor    esi,esi
    0x221f74f: mov    rdi,rbx
    0x221f752: jmp    221f76b
    0x221f754: mov    rax,QWORD PTR [r14]
    0x221f757: mov    esi,0x2
    0x221f75c: mov    rdi,r14
    0x221f75f: call   QWORD PTR [rax+0xe8]
    0x221f765: mov    rdi,rbx
    0x221f768: mov    rsi,rax
    0x221f76b: call   1f14c70 <GameCore::Definition::War::SetName(char const*)@plt>
    0x221f770: mov    rax,QWORD PTR [r14]
    0x221f773: mov    esi,0x3
    0x221f778: mov    rdi,r14
    0x221f77b: call   QWORD PTR [rax+0xe8]
    0x221f781: mov    rdi,rbx
    0x221f784: mov    rsi,rax
    0x221f787: call   1f80f50 <GameCore::Definition::War::SetWarType(char const*)@plt>
    0x221f78c: mov    rax,rbx
    0x221f78f: add    rsp,0x8
    0x221f793: pop    rbx
    0x221f794: pop    r14
    0x221f796: ret
    0x221f797: mov    r14,rax
    0x221f79a: mov    rdi,rbx
    0x221f79d: call   1e79f60 <operator delete(void*)@plt>
    0x221f7a2: mov    rdi,r14
    0x221f7a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f6b0";
}
// XP2 pending 0x221f7b0
const char * GameCore::Definition::WarCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f7b0: lea    rax,[rip+0xc24351]        # 2e43b08 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdee8>
    0x221f7b7: ret
    */
    throw "TODO: reconstruct 0x221f7b0";
}
// XP2 pending 0x221f7c0
const char * GameCore::Definition::WarCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f7c0: lea    rax,[rip+0xc2435b]        # 2e43b22 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf02>
    0x221f7c7: ret
    */
    throw "TODO: reconstruct 0x221f7c0";
}
#endif // XP2 scaffold
