
#if 0 // XP2 scaffold
// GameCore::Definition::Project_MODE
// XP2 pending 0x2243500
GameCore::Definition::Project_MODE::Project_MODE() {
    /* XP2 assembly
    0x2243500: push   r15
    0x2243502: push   r14
    0x2243504: push   r12
    0x2243506: push   rbx
    0x2243507: push   rax
    0x2243508: mov    rbx,rdi
    0x224350b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243510: mov    rax,QWORD PTR [rip+0x18dcad9]        # 3b1fff0 <vtable for GameCore::Definition::Project_MODE+0xf9708>
    0x2243517: add    rax,0x10
    0x224351b: mov    QWORD PTR [rbx],rax
    0x224351e: lea    r14,[rbx+0x28]
    0x2243522: mov    rdi,r14
    0x2243525: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224352a: lea    r12,[rbx+0x30]
    0x224352e: mov    rdi,r12
    0x2243531: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2243536: lea    rdi,[rbx+0x40]
    0x224353a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224353f: add    rsp,0x8
    0x2243543: pop    rbx
    0x2243544: pop    r12
    0x2243546: pop    r14
    0x2243548: pop    r15
    0x224354a: ret
    0x224354b: mov    r15,rax
    0x224354e: mov    rdi,r12
    0x2243551: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2243556: jmp    224355b
    0x2243558: mov    r15,rax
    0x224355b: mov    rdi,r14
    0x224355e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243563: jmp    2243568
    0x2243565: mov    r15,rax
    0x2243568: mov    rdi,rbx
    0x224356b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243570: mov    rdi,r15
    0x2243573: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2243500";
}
// XP2 pending 0x227ed50
GameCore::Definition::Project_MODE::~Project_MODE() {
    /* XP2 assembly
    0x227ed50: push   rbx
    0x227ed51: mov    rbx,rdi
    0x227ed54: mov    rax,QWORD PTR [rip+0x18a1295]        # 3b1fff0 <vtable for GameCore::Definition::Project_MODE+0xf9708>
    0x227ed5b: add    rax,0x10
    0x227ed5f: mov    QWORD PTR [rbx],rax
    0x227ed62: lea    rdi,[rbx+0x40]
    0x227ed66: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ed6b: lea    rdi,[rbx+0x30]
    0x227ed6f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ed74: lea    rdi,[rbx+0x28]
    0x227ed78: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed7d: mov    rdi,rbx
    0x227ed80: pop    rbx
    0x227ed81: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ed50";
}
// XP2 pending 0x227ed90
GameCore::Definition::Project_MODE::~Project_MODE() {
    /* XP2 assembly
    0x227ed90: push   rbx
    0x227ed91: mov    rbx,rdi
    0x227ed94: call   1f7a250 <GameCore::Definition::Project_MODE::~Project_MODE()@plt>
    0x227ed99: mov    rdi,rbx
    0x227ed9c: pop    rbx
    0x227ed9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ed90";
}
// XP2 pending 0x2243580
void GameCore::Definition::Project_MODE::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2243580: mov    DWORD PTR [rdi+0x10],esi
    0x2243583: ret
    */
    throw "TODO: reconstruct 0x2243580";
}
// XP2 pending 0x22f1f60
void GameCore::Definition::Project_MODE::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f1f60: mov    DWORD PTR [rdi+0x14],esi
    0x22f1f63: ret
    */
    throw "TODO: reconstruct 0x22f1f60";
}
// XP2 pending 0x231d600
const char * GameCore::Definition::Project_MODE::GetTypeName() const {
    /* XP2 assembly
    0x231d600: add    rdi,0x28
    0x231d604: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d600";
}
// XP2 pending 0x2206b60
void GameCore::Definition::Project_MODE::SetPrereqImprovement(const char * prereqImprovement) {
    /* XP2 assembly
    0x2206b60: push   r15
    0x2206b62: push   r14
    0x2206b64: push   rbx
    0x2206b65: sub    rsp,0x10
    0x2206b69: mov    rbx,rsi
    0x2206b6c: mov    r14,rdi
    0x2206b6f: test   rbx,rbx
    0x2206b72: je     2206ba4
    0x2206b74: lea    r15,[rsp+0x8]
    0x2206b79: mov    rdi,r15
    0x2206b7c: mov    rsi,rbx
    0x2206b7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206b84: lea    rdi,[r14+0x30]
    0x2206b88: mov    rsi,r15
    0x2206b8b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206b90: lea    rdi,[rsp+0x8]
    0x2206b95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206b9a: mov    rdi,rbx
    0x2206b9d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206ba2: jmp    2206baf
    0x2206ba4: lea    rdi,[r14+0x30]
    0x2206ba8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2206bad: xor    eax,eax
    0x2206baf: mov    DWORD PTR [r14+0x1c],eax
    0x2206bb3: add    rsp,0x10
    0x2206bb7: pop    rbx
    0x2206bb8: pop    r14
    0x2206bba: pop    r15
    0x2206bbc: ret
    0x2206bbd: mov    rbx,rax
    0x2206bc0: lea    rdi,[rsp+0x8]
    0x2206bc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206bca: mov    rdi,rbx
    0x2206bcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206b60";
}
// XP2 pending 0x2206be0
void GameCore::Definition::Project_MODE::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206be0: push   r14
    0x2206be2: push   rbx
    0x2206be3: push   rax
    0x2206be4: mov    rbx,rsi
    0x2206be7: mov    r14,rdi
    0x2206bea: lea    rdi,[r14+0x28]
    0x2206bee: test   rbx,rbx
    0x2206bf1: je     2206c05
    0x2206bf3: mov    rsi,rbx
    0x2206bf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2206bfb: mov    rdi,rbx
    0x2206bfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206c03: jmp    2206c0c
    0x2206c05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2206c0a: xor    eax,eax
    0x2206c0c: mov    DWORD PTR [r14+0x18],eax
    0x2206c10: add    rsp,0x8
    0x2206c14: pop    rbx
    0x2206c15: pop    r14
    0x2206c17: ret
    */
    throw "TODO: reconstruct 0x2206be0";
}
// XP2 pending 0x2206c20
void GameCore::Definition::Project_MODE::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2206c20: push   r15
    0x2206c22: push   r14
    0x2206c24: push   rbx
    0x2206c25: sub    rsp,0x10
    0x2206c29: mov    rbx,rsi
    0x2206c2c: mov    r14,rdi
    0x2206c2f: test   rbx,rbx
    0x2206c32: je     2206c64
    0x2206c34: lea    r15,[rsp+0x8]
    0x2206c39: mov    rdi,r15
    0x2206c3c: mov    rsi,rbx
    0x2206c3f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2206c44: lea    rdi,[r14+0x40]
    0x2206c48: mov    rsi,r15
    0x2206c4b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2206c50: lea    rdi,[rsp+0x8]
    0x2206c55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206c5a: mov    rdi,rbx
    0x2206c5d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2206c62: jmp    2206c6f
    0x2206c64: lea    rdi,[r14+0x40]
    0x2206c68: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2206c6d: xor    eax,eax
    0x2206c6f: mov    DWORD PTR [r14+0x20],eax
    0x2206c73: add    rsp,0x10
    0x2206c77: pop    rbx
    0x2206c78: pop    r14
    0x2206c7a: pop    r15
    0x2206c7c: ret
    0x2206c7d: mov    rbx,rax
    0x2206c80: lea    rdi,[rsp+0x8]
    0x2206c85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2206c8a: mov    rdi,rbx
    0x2206c8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206c20";
}
// XP2 pending 0x231d5d0
void GameCore::Definition::Project_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d5d0: push   r14
    0x231d5d2: push   rbx
    0x231d5d3: push   rax
    0x231d5d4: mov    r14,rsi
    0x231d5d7: mov    rbx,rdi
    0x231d5da: call   1f6ecb0 <GameCore::Definition::Project_MODE::GetTypeName() const@plt>
    0x231d5df: mov    rdi,rbx
    0x231d5e2: mov    rsi,r14
    0x231d5e5: mov    rdx,rax
    0x231d5e8: add    rsp,0x8
    0x231d5ec: pop    rbx
    0x231d5ed: pop    r14
    0x231d5ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Project_MODECollectionBuilder
// XP2 pending 0x2206ca0
GameCore::Definition::Project_MODE * GameCore::Definition::Project_MODECollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206ca0: push   r14
    0x2206ca2: push   rbx
    0x2206ca3: push   rax
    0x2206ca4: mov    rbx,rdi
    0x2206ca7: mov    edi,0x50
    0x2206cac: call   1e72570 <operator new(unsigned long)@plt>
    0x2206cb1: mov    r14,rax
    0x2206cb4: xorps  xmm0,xmm0
    0x2206cb7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2206cbc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2206cc1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2206cc6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2206ccb: movaps XMMWORD PTR [r14],xmm0
    0x2206ccf: mov    rdi,r14
    0x2206cd2: call   1f34810 <GameCore::Definition::Project_MODE::Project_MODE()@plt>
    0x2206cd7: mov    rax,QWORD PTR [rbx]
    0x2206cda: xor    esi,esi
    0x2206cdc: mov    rdi,rbx
    0x2206cdf: call   QWORD PTR [rax+0xf8]
    0x2206ce5: mov    rdi,r14
    0x2206ce8: mov    esi,eax
    0x2206cea: call   1f52980 <GameCore::Definition::Project_MODE::SetDatabaseRowId(int)@plt>
    0x2206cef: mov    rax,QWORD PTR [rbx]
    0x2206cf2: mov    esi,0x1
    0x2206cf7: mov    rdi,rbx
    0x2206cfa: call   QWORD PTR [rax+0xd0]
    0x2206d00: cmp    eax,0x5
    0x2206d03: jne    2206d0c
    0x2206d05: xor    esi,esi
    0x2206d07: mov    rdi,r14
    0x2206d0a: jmp    2206d23
    0x2206d0c: mov    rax,QWORD PTR [rbx]
    0x2206d0f: mov    esi,0x1
    0x2206d14: mov    rdi,rbx
    0x2206d17: call   QWORD PTR [rax+0xe8]
    0x2206d1d: mov    rdi,r14
    0x2206d20: mov    rsi,rax
    0x2206d23: call   1f919a0 <GameCore::Definition::Project_MODE::SetPrereqImprovement(char const*)@plt>
    0x2206d28: mov    rax,QWORD PTR [rbx]
    0x2206d2b: mov    esi,0x2
    0x2206d30: mov    rdi,rbx
    0x2206d33: call   QWORD PTR [rax+0xe8]
    0x2206d39: mov    rdi,r14
    0x2206d3c: mov    rsi,rax
    0x2206d3f: call   1e3ef60 <GameCore::Definition::Project_MODE::SetProjectType(char const*)@plt>
    0x2206d44: mov    rax,QWORD PTR [rbx]
    0x2206d47: mov    esi,0x3
    0x2206d4c: mov    rdi,rbx
    0x2206d4f: call   QWORD PTR [rax+0xd0]
    0x2206d55: cmp    eax,0x5
    0x2206d58: jne    2206d61
    0x2206d5a: xor    esi,esi
    0x2206d5c: mov    rdi,r14
    0x2206d5f: jmp    2206d78
    0x2206d61: mov    rax,QWORD PTR [rbx]
    0x2206d64: mov    esi,0x3
    0x2206d69: mov    rdi,rbx
    0x2206d6c: call   QWORD PTR [rax+0xe8]
    0x2206d72: mov    rdi,r14
    0x2206d75: mov    rsi,rax
    0x2206d78: call   1f762d0 <GameCore::Definition::Project_MODE::SetResourceType(char const*)@plt>
    0x2206d7d: mov    rax,r14
    0x2206d80: add    rsp,0x8
    0x2206d84: pop    rbx
    0x2206d85: pop    r14
    0x2206d87: ret
    0x2206d88: mov    rbx,rax
    0x2206d8b: mov    rdi,r14
    0x2206d8e: call   1e79f60 <operator delete(void*)@plt>
    0x2206d93: mov    rdi,rbx
    0x2206d96: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206ca0";
}
// XP2 pending 0x2206da0
const char * GameCore::Definition::Project_MODECollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206da0: lea    rax,[rip+0xc386b9]        # 2e3f460 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9840>
    0x2206da7: ret
    */
    throw "TODO: reconstruct 0x2206da0";
}
// XP2 pending 0x2206db0
const char * GameCore::Definition::Project_MODECollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206db0: lea    rax,[rip+0xc386cc]        # 2e3f483 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9863>
    0x2206db7: ret
    */
    throw "TODO: reconstruct 0x2206db0";
}
#endif // XP2 scaffold
