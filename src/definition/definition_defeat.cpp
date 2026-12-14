
#if 0 // XP2 scaffold
// GameCore::Definition::Defeat
// XP2 pending 0x222b5c0
GameCore::Definition::Defeat::Defeat() {
    /* XP2 assembly
    0x222b5c0: push   r15
    0x222b5c2: push   r14
    0x222b5c4: push   r13
    0x222b5c6: push   r12
    0x222b5c8: push   rbx
    0x222b5c9: mov    rbx,rdi
    0x222b5cc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b5d1: mov    rax,QWORD PTR [rip+0x18e4d90]        # 3b10368 <vtable for GameCore::Definition::Defeat+0xebf80>
    0x222b5d8: add    rax,0x10
    0x222b5dc: mov    QWORD PTR [rbx],rax
    0x222b5df: lea    r14,[rbx+0x20]
    0x222b5e3: mov    rdi,r14
    0x222b5e6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b5eb: lea    r15,[rbx+0x28]
    0x222b5ef: mov    rdi,r15
    0x222b5f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b5f7: lea    r13,[rbx+0x30]
    0x222b5fb: mov    rdi,r13
    0x222b5fe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b603: lea    rdi,[rbx+0x38]
    0x222b607: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b60c: add    rbx,0x41
    0x222b610: mov    rdi,rbx
    0x222b613: pop    rbx
    0x222b614: pop    r12
    0x222b616: pop    r13
    0x222b618: pop    r14
    0x222b61a: pop    r15
    0x222b61c: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x222b621: mov    r12,rax
    0x222b624: mov    rdi,r13
    0x222b627: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b62c: jmp    222b631
    0x222b62e: mov    r12,rax
    0x222b631: mov    rdi,r15
    0x222b634: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b639: jmp    222b63e
    0x222b63b: mov    r12,rax
    0x222b63e: mov    rdi,r14
    0x222b641: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b646: jmp    222b64b
    0x222b648: mov    r12,rax
    0x222b64b: mov    rdi,rbx
    0x222b64e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b653: mov    rdi,r12
    0x222b656: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222b5c0";
}
// XP2 pending 0x227a4d0
GameCore::Definition::Defeat::~Defeat() {
    /* XP2 assembly
    0x227a4d0: push   rbx
    0x227a4d1: mov    rbx,rdi
    0x227a4d4: mov    rax,QWORD PTR [rip+0x1895e8d]        # 3b10368 <vtable for GameCore::Definition::Defeat+0xebf80>
    0x227a4db: add    rax,0x10
    0x227a4df: mov    QWORD PTR [rbx],rax
    0x227a4e2: lea    rdi,[rbx+0x38]
    0x227a4e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a4eb: lea    rdi,[rbx+0x30]
    0x227a4ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a4f4: lea    rdi,[rbx+0x28]
    0x227a4f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a4fd: lea    rdi,[rbx+0x20]
    0x227a501: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a506: mov    rdi,rbx
    0x227a509: pop    rbx
    0x227a50a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a4d0";
}
// XP2 pending 0x227a510
GameCore::Definition::Defeat::~Defeat() {
    /* XP2 assembly
    0x227a510: push   rbx
    0x227a511: mov    rbx,rdi
    0x227a514: call   1eab6a0 <GameCore::Definition::Defeat::~Defeat()@plt>
    0x227a519: mov    rdi,rbx
    0x227a51c: pop    rbx
    0x227a51d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a510";
}
// XP2 pending 0x222b660
void GameCore::Definition::Defeat::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222b660: mov    DWORD PTR [rdi+0x10],esi
    0x222b663: ret
    */
    throw "TODO: reconstruct 0x222b660";
}
// XP2 pending 0x22bbaf0
void GameCore::Definition::Defeat::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bbaf0: mov    DWORD PTR [rdi+0x14],esi
    0x22bbaf3: ret
    */
    throw "TODO: reconstruct 0x22bbaf0";
}
// XP2 pending 0x21f1cd0
void GameCore::Definition::Defeat::SetBlurb(const char * blurb) {
    /* XP2 assembly
    0x21f1cd0: add    rdi,0x20
    0x21f1cd4: test   rsi,rsi
    0x21f1cd7: je     21f1cde
    0x21f1cd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1cde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f1cd0";
}
// XP2 pending 0x21f1cf0
void GameCore::Definition::Defeat::SetDefeatType(const char * defeatType) {
    /* XP2 assembly
    0x21f1cf0: push   r14
    0x21f1cf2: push   rbx
    0x21f1cf3: push   rax
    0x21f1cf4: mov    rbx,rsi
    0x21f1cf7: mov    r14,rdi
    0x21f1cfa: lea    rdi,[r14+0x28]
    0x21f1cfe: test   rbx,rbx
    0x21f1d01: je     21f1d15
    0x21f1d03: mov    rsi,rbx
    0x21f1d06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1d0b: mov    rdi,rbx
    0x21f1d0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f1d13: jmp    21f1d1c
    0x21f1d15: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f1d1a: xor    eax,eax
    0x21f1d1c: mov    DWORD PTR [r14+0x18],eax
    0x21f1d20: add    rsp,0x8
    0x21f1d24: pop    rbx
    0x21f1d25: pop    r14
    0x21f1d27: ret
    */
    throw "TODO: reconstruct 0x21f1cf0";
}
// XP2 pending 0x222b670
void GameCore::Definition::Defeat::SetIsEnabledByDefault(bool enabledByDefault) {
    /* XP2 assembly
    0x222b670: mov    al,BYTE PTR [rdi+0x40]
    0x222b673: and    al,0xfe
    0x222b675: or     al,sil
    0x222b678: mov    BYTE PTR [rdi+0x40],al
    0x222b67b: ret
    */
    throw "TODO: reconstruct 0x222b670";
}
// XP2 pending 0x222b680
void GameCore::Definition::Defeat::SetIsGlobal(bool global) {
    /* XP2 assembly
    0x222b680: mov    al,BYTE PTR [rdi+0x40]
    0x222b683: add    sil,sil
    0x222b686: and    al,0xfd
    0x222b688: or     al,sil
    0x222b68b: mov    BYTE PTR [rdi+0x40],al
    0x222b68e: ret
    */
    throw "TODO: reconstruct 0x222b680";
}
// XP2 pending 0x295c8c0
const char * GameCore::Definition::Defeat::GetName() const {
    /* XP2 assembly
    0x295c8c0: add    rdi,0x30
    0x295c8c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295c8c0";
}
// XP2 pending 0x21f1d30
void GameCore::Definition::Defeat::SetName(const char * name) {
    /* XP2 assembly
    0x21f1d30: add    rdi,0x30
    0x21f1d34: test   rsi,rsi
    0x21f1d37: je     21f1d3e
    0x21f1d39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1d3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f1d30";
}
// XP2 pending 0x222b690
void GameCore::Definition::Defeat::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    /* XP2 assembly
    0x222b690: add    rdi,0x41
    0x222b694: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x222b690";
}
// XP2 pending 0x21f1d50
void GameCore::Definition::Defeat::SetRequirementSetId(const char * requirementSetId) {
    /* XP2 assembly
    0x21f1d50: add    rdi,0x38
    0x21f1d54: test   rsi,rsi
    0x21f1d57: je     21f1d5e
    0x21f1d59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1d5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f1d50";
}
// XP2 pending 0x231b660
void GameCore::Definition::Defeat::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b660: push   r14
    0x231b662: push   rbx
    0x231b663: push   rax
    0x231b664: mov    r14,rsi
    0x231b667: mov    rbx,rdi
    0x231b66a: call   1f91c20 <GameCore::Definition::Defeat::GetTypeName() const@plt>
    0x231b66f: mov    rdi,rbx
    0x231b672: mov    rsi,r14
    0x231b675: mov    rdx,rax
    0x231b678: add    rsp,0x8
    0x231b67c: pop    rbx
    0x231b67d: pop    r14
    0x231b67f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefeatCollectionBuilder
// XP2 pending 0x21f1d70
GameCore::Definition::Defeat * GameCore::Definition::DefeatCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1d70: push   r15
    0x21f1d72: push   r14
    0x21f1d74: push   rbx
    0x21f1d75: sub    rsp,0x20
    0x21f1d79: mov    rbx,rdi
    0x21f1d7c: mov    edi,0x48
    0x21f1d81: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1d86: mov    r14,rax
    0x21f1d89: xorps  xmm0,xmm0
    0x21f1d8c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f1d91: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f1d96: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f1d9b: movaps XMMWORD PTR [r14],xmm0
    0x21f1d9f: mov    QWORD PTR [r14+0x40],0x0
    0x21f1da7: mov    rdi,r14
    0x21f1daa: call   1f2fee0 <GameCore::Definition::Defeat::Defeat()@plt>
    0x21f1daf: mov    rax,QWORD PTR [rbx]
    0x21f1db2: xor    esi,esi
    0x21f1db4: mov    rdi,rbx
    0x21f1db7: call   QWORD PTR [rax+0xf8]
    0x21f1dbd: mov    rdi,r14
    0x21f1dc0: mov    esi,eax
    0x21f1dc2: call   1fb7880 <GameCore::Definition::Defeat::SetDatabaseRowId(int)@plt>
    0x21f1dc7: mov    rax,QWORD PTR [rbx]
    0x21f1dca: mov    esi,0x1
    0x21f1dcf: mov    rdi,rbx
    0x21f1dd2: call   QWORD PTR [rax+0xe8]
    0x21f1dd8: mov    rdi,r14
    0x21f1ddb: mov    rsi,rax
    0x21f1dde: call   1e8c490 <GameCore::Definition::Defeat::SetBlurb(char const*)@plt>
    0x21f1de3: mov    rax,QWORD PTR [rbx]
    0x21f1de6: mov    esi,0x2
    0x21f1deb: mov    rdi,rbx
    0x21f1dee: call   QWORD PTR [rax+0xe8]
    0x21f1df4: mov    rdi,r14
    0x21f1df7: mov    rsi,rax
    0x21f1dfa: call   1f07b40 <GameCore::Definition::Defeat::SetDefeatType(char const*)@plt>
    0x21f1dff: mov    rax,QWORD PTR [rbx]
    0x21f1e02: mov    esi,0x3
    0x21f1e07: mov    rdi,rbx
    0x21f1e0a: call   QWORD PTR [rax+0xf0]
    0x21f1e10: movzx  esi,al
    0x21f1e13: mov    rdi,r14
    0x21f1e16: call   1ed2b80 <GameCore::Definition::Defeat::SetIsEnabledByDefault(bool)@plt>
    0x21f1e1b: mov    rax,QWORD PTR [rbx]
    0x21f1e1e: mov    esi,0x4
    0x21f1e23: mov    rdi,rbx
    0x21f1e26: call   QWORD PTR [rax+0xf0]
    0x21f1e2c: movzx  esi,al
    0x21f1e2f: mov    rdi,r14
    0x21f1e32: call   1e1a450 <GameCore::Definition::Defeat::SetIsGlobal(bool)@plt>
    0x21f1e37: mov    rax,QWORD PTR [rbx]
    0x21f1e3a: mov    esi,0x5
    0x21f1e3f: mov    rdi,rbx
    0x21f1e42: call   QWORD PTR [rax+0xe8]
    0x21f1e48: mov    rdi,r14
    0x21f1e4b: mov    rsi,rax
    0x21f1e4e: call   1e36e20 <GameCore::Definition::Defeat::SetName(char const*)@plt>
    0x21f1e53: mov    rax,QWORD PTR [rbx]
    0x21f1e56: mov    esi,0x6
    0x21f1e5b: mov    rdi,rbx
    0x21f1e5e: call   QWORD PTR [rax+0xd0]
    0x21f1e64: cmp    eax,0x5
    0x21f1e67: jne    21f1e86
    0x21f1e69: mov    QWORD PTR [rsp+0x18],0x0
    0x21f1e72: lea    r15,[rsp+0x10]
    0x21f1e77: lea    rsi,[rsp+0x18]
    0x21f1e7c: mov    rdi,r15
    0x21f1e7f: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21f1e84: jmp    21f1ead
    0x21f1e86: mov    rax,QWORD PTR [rbx]
    0x21f1e89: mov    esi,0x6
    0x21f1e8e: mov    rdi,rbx
    0x21f1e91: call   QWORD PTR [rax+0xf0]
    0x21f1e97: mov    BYTE PTR [rsp+0x7],al
    0x21f1e9b: lea    r15,[rsp+0x8]
    0x21f1ea0: lea    rsi,[rsp+0x7]
    0x21f1ea5: mov    rdi,r15
    0x21f1ea8: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21f1ead: mov    rdi,r14
    0x21f1eb0: mov    rsi,r15
    0x21f1eb3: call   1f43840 <GameCore::Definition::Defeat::SetIsOneMoreTurn(GameCore::Optional<bool> const&)@plt>
    0x21f1eb8: mov    rax,QWORD PTR [rbx]
    0x21f1ebb: mov    esi,0x7
    0x21f1ec0: mov    rdi,rbx
    0x21f1ec3: call   QWORD PTR [rax+0xe8]
    0x21f1ec9: mov    rdi,r14
    0x21f1ecc: mov    rsi,rax
    0x21f1ecf: call   1e4fc20 <GameCore::Definition::Defeat::SetRequirementSetId(char const*)@plt>
    0x21f1ed4: mov    rax,r14
    0x21f1ed7: add    rsp,0x20
    0x21f1edb: pop    rbx
    0x21f1edc: pop    r14
    0x21f1ede: pop    r15
    0x21f1ee0: ret
    0x21f1ee1: mov    rbx,rax
    0x21f1ee4: mov    rdi,r14
    0x21f1ee7: call   1e79f60 <operator delete(void*)@plt>
    0x21f1eec: mov    rdi,rbx
    0x21f1eef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f1d70";
}
// XP2 pending 0x21f1f00
const char * GameCore::Definition::DefeatCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1f00: lea    rax,[rip+0xc46b64]        # 2e38a6b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2e4b>
    0x21f1f07: ret
    */
    throw "TODO: reconstruct 0x21f1f00";
}
// XP2 pending 0x21f1f10
const char * GameCore::Definition::DefeatCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1f10: lea    rax,[rip+0xc46b71]        # 2e38a88 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2e68>
    0x21f1f17: ret
    */
    throw "TODO: reconstruct 0x21f1f10";
}
#endif // XP2 scaffold
