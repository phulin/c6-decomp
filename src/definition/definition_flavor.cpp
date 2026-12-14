
#if 0 // XP2 scaffold
// GameCore::Definition::Flavor
// XP2 pending 0x2235050
GameCore::Definition::Flavor::Flavor() {
    /* XP2 assembly
    0x2235050: push   r14
    0x2235052: push   rbx
    0x2235053: push   rax
    0x2235054: mov    rbx,rdi
    0x2235057: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223505c: mov    rax,QWORD PTR [rip+0x18e66fd]        # 3b1b760 <vtable for GameCore::Definition::Flavor+0xf6778>
    0x2235063: add    rax,0x10
    0x2235067: mov    QWORD PTR [rbx],rax
    0x223506a: lea    rdi,[rbx+0x20]
    0x223506e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235073: add    rsp,0x8
    0x2235077: pop    rbx
    0x2235078: pop    r14
    0x223507a: ret
    0x223507b: mov    r14,rax
    0x223507e: mov    rdi,rbx
    0x2235081: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235086: mov    rdi,r14
    0x2235089: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235050";
}
// XP2 pending 0x227c090
GameCore::Definition::Flavor::~Flavor() {
    /* XP2 assembly
    0x227c090: push   rbx
    0x227c091: mov    rbx,rdi
    0x227c094: mov    rax,QWORD PTR [rip+0x189f6c5]        # 3b1b760 <vtable for GameCore::Definition::Flavor+0xf6778>
    0x227c09b: add    rax,0x10
    0x227c09f: mov    QWORD PTR [rbx],rax
    0x227c0a2: lea    rdi,[rbx+0x20]
    0x227c0a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c0ab: mov    rdi,rbx
    0x227c0ae: pop    rbx
    0x227c0af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c090";
}
// XP2 pending 0x227c0c0
GameCore::Definition::Flavor::~Flavor() {
    /* XP2 assembly
    0x227c0c0: push   rbx
    0x227c0c1: mov    rbx,rdi
    0x227c0c4: call   1e123b0 <GameCore::Definition::Flavor::~Flavor()@plt>
    0x227c0c9: mov    rdi,rbx
    0x227c0cc: pop    rbx
    0x227c0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c0c0";
}
// XP2 pending 0x2235090
void GameCore::Definition::Flavor::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235090: mov    DWORD PTR [rdi+0x10],esi
    0x2235093: ret
    */
    throw "TODO: reconstruct 0x2235090";
}
// XP2 pending 0x22cd590
void GameCore::Definition::Flavor::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22cd590: mov    DWORD PTR [rdi+0x14],esi
    0x22cd593: ret
    */
    throw "TODO: reconstruct 0x22cd590";
}
// XP2 pending 0x22cdac0
uint32 GameCore::Definition::Flavor::GetTypeHash() const {
    /* XP2 assembly
    0x22cdac0: mov    eax,DWORD PTR [rdi+0x18]
    0x22cdac3: ret
    */
    throw "TODO: reconstruct 0x22cdac0";
}
// XP2 pending 0x231c0d0
const char * GameCore::Definition::Flavor::GetTypeName() const {
    /* XP2 assembly
    0x231c0d0: add    rdi,0x20
    0x231c0d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c0d0";
}
// XP2 pending 0x21f9970
void GameCore::Definition::Flavor::SetFlavorType(const char * flavorType) {
    /* XP2 assembly
    0x21f9970: push   r14
    0x21f9972: push   rbx
    0x21f9973: push   rax
    0x21f9974: mov    rbx,rsi
    0x21f9977: mov    r14,rdi
    0x21f997a: lea    rdi,[r14+0x20]
    0x21f997e: test   rbx,rbx
    0x21f9981: je     21f9995
    0x21f9983: mov    rsi,rbx
    0x21f9986: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f998b: mov    rdi,rbx
    0x21f998e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9993: jmp    21f999c
    0x21f9995: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f999a: xor    eax,eax
    0x21f999c: mov    DWORD PTR [r14+0x18],eax
    0x21f99a0: add    rsp,0x8
    0x21f99a4: pop    rbx
    0x21f99a5: pop    r14
    0x21f99a7: ret
    */
    throw "TODO: reconstruct 0x21f9970";
}
// XP2 pending 0x231c0a0
void GameCore::Definition::Flavor::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c0a0: push   r14
    0x231c0a2: push   rbx
    0x231c0a3: push   rax
    0x231c0a4: mov    r14,rsi
    0x231c0a7: mov    rbx,rdi
    0x231c0aa: call   1f0dce0 <GameCore::Definition::Flavor::GetTypeName() const@plt>
    0x231c0af: mov    rdi,rbx
    0x231c0b2: mov    rsi,r14
    0x231c0b5: mov    rdx,rax
    0x231c0b8: add    rsp,0x8
    0x231c0bc: pop    rbx
    0x231c0bd: pop    r14
    0x231c0bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FlavorCollectionBuilder
// XP2 pending 0x21f99b0
GameCore::Definition::Flavor * GameCore::Definition::FlavorCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f99b0: push   r14
    0x21f99b2: push   rbx
    0x21f99b3: push   rax
    0x21f99b4: mov    r14,rdi
    0x21f99b7: mov    edi,0x28
    0x21f99bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f99c1: mov    rbx,rax
    0x21f99c4: xorps  xmm0,xmm0
    0x21f99c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f99cb: movaps XMMWORD PTR [rbx],xmm0
    0x21f99ce: mov    QWORD PTR [rbx+0x20],0x0
    0x21f99d6: mov    rdi,rbx
    0x21f99d9: call   1e94fe0 <GameCore::Definition::Flavor::Flavor()@plt>
    0x21f99de: mov    rax,QWORD PTR [r14]
    0x21f99e1: xor    esi,esi
    0x21f99e3: mov    rdi,r14
    0x21f99e6: call   QWORD PTR [rax+0xf8]
    0x21f99ec: mov    rdi,rbx
    0x21f99ef: mov    esi,eax
    0x21f99f1: call   1e02180 <GameCore::Definition::Flavor::SetDatabaseRowId(int)@plt>
    0x21f99f6: mov    rax,QWORD PTR [r14]
    0x21f99f9: mov    esi,0x1
    0x21f99fe: mov    rdi,r14
    0x21f9a01: call   QWORD PTR [rax+0xe8]
    0x21f9a07: mov    rdi,rbx
    0x21f9a0a: mov    rsi,rax
    0x21f9a0d: call   1f13f40 <GameCore::Definition::Flavor::SetFlavorType(char const*)@plt>
    0x21f9a12: mov    rax,rbx
    0x21f9a15: add    rsp,0x8
    0x21f9a19: pop    rbx
    0x21f9a1a: pop    r14
    0x21f9a1c: ret
    0x21f9a1d: mov    r14,rax
    0x21f9a20: mov    rdi,rbx
    0x21f9a23: call   1e79f60 <operator delete(void*)@plt>
    0x21f9a28: mov    rdi,r14
    0x21f9a2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f99b0";
}
// XP2 pending 0x21f9a30
const char * GameCore::Definition::FlavorCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9a30: lea    rax,[rip+0xc416d7]        # 2e3b10e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x54ee>
    0x21f9a37: ret
    */
    throw "TODO: reconstruct 0x21f9a30";
}
// XP2 pending 0x21f9a40
const char * GameCore::Definition::FlavorCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9a40: lea    rax,[rip+0xc416e4]        # 2e3b12b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x550b>
    0x21f9a47: ret
    */
    throw "TODO: reconstruct 0x21f9a40";
}
#endif // XP2 scaffold
