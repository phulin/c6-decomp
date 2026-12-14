
#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP1
// XP2 pending 0x2232e80
GameCore::Definition::Era_XP1::Era_XP1() {
    /* XP2 assembly
    0x2232e80: push   r14
    0x2232e82: push   rbx
    0x2232e83: push   rax
    0x2232e84: mov    rbx,rdi
    0x2232e87: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232e8c: mov    rax,QWORD PTR [rip+0x18d677d]        # 3b09610 <vtable for GameCore::Definition::Era_XP1+0xe49a8>
    0x2232e93: add    rax,0x10
    0x2232e97: mov    QWORD PTR [rbx],rax
    0x2232e9a: lea    rdi,[rbx+0x20]
    0x2232e9e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232ea3: lea    rdi,[rbx+0x28]
    0x2232ea7: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232eac: lea    rdi,[rbx+0x30]
    0x2232eb0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232eb5: add    rsp,0x8
    0x2232eb9: pop    rbx
    0x2232eba: pop    r14
    0x2232ebc: ret
    0x2232ebd: mov    r14,rax
    0x2232ec0: mov    rdi,rbx
    0x2232ec3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232ec8: mov    rdi,r14
    0x2232ecb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2232e80";
}
// XP2 pending 0x227ba60
GameCore::Definition::Era_XP1::~Era_XP1() {
    /* XP2 assembly
    0x227ba60: push   rbx
    0x227ba61: mov    rbx,rdi
    0x227ba64: mov    rax,QWORD PTR [rip+0x188dba5]        # 3b09610 <vtable for GameCore::Definition::Era_XP1+0xe49a8>
    0x227ba6b: add    rax,0x10
    0x227ba6f: mov    QWORD PTR [rbx],rax
    0x227ba72: lea    rdi,[rbx+0x30]
    0x227ba76: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ba7b: mov    rdi,rbx
    0x227ba7e: pop    rbx
    0x227ba7f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ba60";
}
// XP2 pending 0x227ba90
GameCore::Definition::Era_XP1::~Era_XP1() {
    /* XP2 assembly
    0x227ba90: push   rbx
    0x227ba91: mov    rbx,rdi
    0x227ba94: call   1ed96b0 <GameCore::Definition::Era_XP1::~Era_XP1()@plt>
    0x227ba99: mov    rdi,rbx
    0x227ba9c: pop    rbx
    0x227ba9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ba90";
}
// XP2 pending 0x2232ed0
void GameCore::Definition::Era_XP1::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2232ed0: mov    DWORD PTR [rdi+0x10],esi
    0x2232ed3: ret
    */
    throw "TODO: reconstruct 0x2232ed0";
}
// XP2 pending 0x22c8ca0
void GameCore::Definition::Era_XP1::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c8ca0: mov    DWORD PTR [rdi+0x14],esi
    0x22c8ca3: ret
    */
    throw "TODO: reconstruct 0x22c8ca0";
}
// XP2 pending 0x231be20
const char * GameCore::Definition::Era_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231be20: add    rdi,0x30
    0x231be24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231be20";
}
// XP2 pending 0x21f7f40
void GameCore::Definition::Era_XP1::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21f7f40: push   r14
    0x21f7f42: push   rbx
    0x21f7f43: push   rax
    0x21f7f44: mov    rbx,rsi
    0x21f7f47: mov    r14,rdi
    0x21f7f4a: lea    rdi,[r14+0x30]
    0x21f7f4e: test   rbx,rbx
    0x21f7f51: je     21f7f65
    0x21f7f53: mov    rsi,rbx
    0x21f7f56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f7f5b: mov    rdi,rbx
    0x21f7f5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7f63: jmp    21f7f6c
    0x21f7f65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f7f6a: xor    eax,eax
    0x21f7f6c: mov    DWORD PTR [r14+0x18],eax
    0x21f7f70: add    rsp,0x8
    0x21f7f74: pop    rbx
    0x21f7f75: pop    r14
    0x21f7f77: ret
    */
    throw "TODO: reconstruct 0x21f7f40";
}
// XP2 pending 0x2232ee0
void GameCore::Definition::Era_XP1::SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns) {
    /* XP2 assembly
    0x2232ee0: add    rdi,0x20
    0x2232ee4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2232ee0";
}
// XP2 pending 0x2232ef0
void GameCore::Definition::Era_XP1::SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns) {
    /* XP2 assembly
    0x2232ef0: add    rdi,0x28
    0x2232ef4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2232ef0";
}
// XP2 pending 0x2232f00
void GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int32 liberatedEnvoys) {
    /* XP2 assembly
    0x2232f00: mov    DWORD PTR [rdi+0x1c],esi
    0x2232f03: ret
    */
    throw "TODO: reconstruct 0x2232f00";
}
// XP2 pending 0x231bdf0
void GameCore::Definition::Era_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bdf0: push   r14
    0x231bdf2: push   rbx
    0x231bdf3: push   rax
    0x231bdf4: mov    r14,rsi
    0x231bdf7: mov    rbx,rdi
    0x231bdfa: call   1ee8650 <GameCore::Definition::Era_XP1::GetTypeName() const@plt>
    0x231bdff: mov    rdi,rbx
    0x231be02: mov    rsi,r14
    0x231be05: mov    rdx,rax
    0x231be08: add    rsp,0x8
    0x231be0c: pop    rbx
    0x231be0d: pop    r14
    0x231be0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231bdf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Era_XP1CollectionBuilder
// XP2 pending 0x21f7f80
GameCore::Definition::Era_XP1 * GameCore::Definition::Era_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f7f80: push   r15
    0x21f7f82: push   r14
    0x21f7f84: push   rbx
    0x21f7f85: sub    rsp,0x10
    0x21f7f89: mov    rbx,rdi
    0x21f7f8c: mov    edi,0x38
    0x21f7f91: call   1e72570 <operator new(unsigned long)@plt>
    0x21f7f96: mov    r14,rax
    0x21f7f99: xorps  xmm0,xmm0
    0x21f7f9c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f7fa1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f7fa6: movaps XMMWORD PTR [r14],xmm0
    0x21f7faa: mov    QWORD PTR [r14+0x30],0x0
    0x21f7fb2: mov    rdi,r14
    0x21f7fb5: call   1ec5690 <GameCore::Definition::Era_XP1::Era_XP1()@plt>
    0x21f7fba: mov    rax,QWORD PTR [rbx]
    0x21f7fbd: xor    esi,esi
    0x21f7fbf: mov    rdi,rbx
    0x21f7fc2: call   QWORD PTR [rax+0xf8]
    0x21f7fc8: mov    rdi,r14
    0x21f7fcb: mov    esi,eax
    0x21f7fcd: call   1e95d40 <GameCore::Definition::Era_XP1::SetDatabaseRowId(int)@plt>
    0x21f7fd2: mov    rax,QWORD PTR [rbx]
    0x21f7fd5: mov    esi,0x1
    0x21f7fda: mov    rdi,rbx
    0x21f7fdd: call   QWORD PTR [rax+0xe8]
    0x21f7fe3: mov    rdi,r14
    0x21f7fe6: mov    rsi,rax
    0x21f7fe9: call   1f93770 <GameCore::Definition::Era_XP1::SetEraType(char const*)@plt>
    0x21f7fee: mov    rax,QWORD PTR [rbx]
    0x21f7ff1: mov    esi,0x2
    0x21f7ff6: mov    rdi,rbx
    0x21f7ff9: call   QWORD PTR [rax+0xd0]
    0x21f7fff: cmp    eax,0x5
    0x21f8002: jne    21f801e
    0x21f8004: mov    QWORD PTR [rsp],0x0
    0x21f800c: lea    r15,[rsp+0x8]
    0x21f8011: mov    rsi,rsp
    0x21f8014: mov    rdi,r15
    0x21f8017: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f801c: jmp    21f8042
    0x21f801e: mov    rax,QWORD PTR [rbx]
    0x21f8021: mov    esi,0x2
    0x21f8026: mov    rdi,rbx
    0x21f8029: call   QWORD PTR [rax+0xf8]
    0x21f802f: mov    DWORD PTR [rsp],eax
    0x21f8032: lea    r15,[rsp+0x8]
    0x21f8037: mov    rsi,rsp
    0x21f803a: mov    rdi,r15
    0x21f803d: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f8042: mov    rdi,r14
    0x21f8045: mov    rsi,r15
    0x21f8048: call   1e69f80 <GameCore::Definition::Era_XP1::SetGameEraMaximumTurns(GameCore::Optional<int> const&)@plt>
    0x21f804d: mov    rax,QWORD PTR [rbx]
    0x21f8050: mov    esi,0x3
    0x21f8055: mov    rdi,rbx
    0x21f8058: call   QWORD PTR [rax+0xd0]
    0x21f805e: cmp    eax,0x5
    0x21f8061: jne    21f807d
    0x21f8063: mov    QWORD PTR [rsp],0x0
    0x21f806b: lea    r15,[rsp+0x8]
    0x21f8070: mov    rsi,rsp
    0x21f8073: mov    rdi,r15
    0x21f8076: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f807b: jmp    21f80a1
    0x21f807d: mov    rax,QWORD PTR [rbx]
    0x21f8080: mov    esi,0x3
    0x21f8085: mov    rdi,rbx
    0x21f8088: call   QWORD PTR [rax+0xf8]
    0x21f808e: mov    DWORD PTR [rsp],eax
    0x21f8091: lea    r15,[rsp+0x8]
    0x21f8096: mov    rsi,rsp
    0x21f8099: mov    rdi,r15
    0x21f809c: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f80a1: mov    rdi,r14
    0x21f80a4: mov    rsi,r15
    0x21f80a7: call   1e01240 <GameCore::Definition::Era_XP1::SetGameEraMinimumTurns(GameCore::Optional<int> const&)@plt>
    0x21f80ac: mov    rax,QWORD PTR [rbx]
    0x21f80af: mov    esi,0x4
    0x21f80b4: mov    rdi,rbx
    0x21f80b7: call   QWORD PTR [rax+0xf8]
    0x21f80bd: mov    rdi,r14
    0x21f80c0: mov    esi,eax
    0x21f80c2: call   1e78130 <GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int)@plt>
    0x21f80c7: mov    rax,r14
    0x21f80ca: add    rsp,0x10
    0x21f80ce: pop    rbx
    0x21f80cf: pop    r14
    0x21f80d1: pop    r15
    0x21f80d3: ret
    0x21f80d4: mov    rbx,rax
    0x21f80d7: mov    rdi,r14
    0x21f80da: call   1e79f60 <operator delete(void*)@plt>
    0x21f80df: mov    rdi,rbx
    0x21f80e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f7f80";
}
// XP2 pending 0x21f80f0
const char * GameCore::Definition::Era_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f80f0: lea    rax,[rip+0xc4271b]        # 2e3a812 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4bf2>
    0x21f80f7: ret
    */
    throw "TODO: reconstruct 0x21f80f0";
}
// XP2 pending 0x21f8100
const char * GameCore::Definition::Era_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8100: lea    rax,[rip+0xc42729]        # 2e3a830 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4c10>
    0x21f8107: ret
    */
    throw "TODO: reconstruct 0x21f8100";
}
#endif // XP2 scaffold
