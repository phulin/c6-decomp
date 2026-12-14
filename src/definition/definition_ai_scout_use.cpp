
#if 0 // XP2 scaffold
// GameCore::Definition::AiScoutUse
// XP2 pending 0x2221810
GameCore::Definition::AiScoutUse::AiScoutUse() {
    /* XP2 assembly
    0x2221810: push   r14
    0x2221812: push   rbx
    0x2221813: push   rax
    0x2221814: mov    rbx,rdi
    0x2221817: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222181c: mov    rax,QWORD PTR [rip+0x18f14ad]        # 3b12cd0 <vtable for GameCore::Definition::AiScoutUse+0xef6a8>
    0x2221823: add    rax,0x10
    0x2221827: mov    QWORD PTR [rbx],rax
    0x222182a: lea    rdi,[rbx+0x20]
    0x222182e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221833: add    rsp,0x8
    0x2221837: pop    rbx
    0x2221838: pop    r14
    0x222183a: ret
    0x222183b: mov    r14,rax
    0x222183e: mov    rdi,rbx
    0x2221841: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221846: mov    rdi,r14
    0x2221849: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2221810";
}
// XP2 pending 0x2278510
GameCore::Definition::AiScoutUse::~AiScoutUse() {
    /* XP2 assembly
    0x2278510: push   rbx
    0x2278511: mov    rbx,rdi
    0x2278514: mov    rax,QWORD PTR [rip+0x189a7b5]        # 3b12cd0 <vtable for GameCore::Definition::AiScoutUse+0xef6a8>
    0x227851b: add    rax,0x10
    0x227851f: mov    QWORD PTR [rbx],rax
    0x2278522: lea    rdi,[rbx+0x20]
    0x2278526: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227852b: mov    rdi,rbx
    0x227852e: pop    rbx
    0x227852f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278510";
}
// XP2 pending 0x2278540
GameCore::Definition::AiScoutUse::~AiScoutUse() {
    /* XP2 assembly
    0x2278540: push   rbx
    0x2278541: mov    rbx,rdi
    0x2278544: call   1eab840 <GameCore::Definition::AiScoutUse::~AiScoutUse()@plt>
    0x2278549: mov    rdi,rbx
    0x227854c: pop    rbx
    0x227854d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278540";
}
// XP2 pending 0x210f9c0
int32 GameCore::Definition::AiScoutUse::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210f9c0: mov    eax,DWORD PTR [rdi+0x10]
    0x210f9c3: ret
    */
    throw "TODO: reconstruct 0x210f9c0";
}
// XP2 pending 0x2221850
void GameCore::Definition::AiScoutUse::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2221850: mov    DWORD PTR [rdi+0x10],esi
    0x2221853: ret
    */
    throw "TODO: reconstruct 0x2221850";
}
// XP2 pending 0x22a9a90
void GameCore::Definition::AiScoutUse::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22a9a90: mov    DWORD PTR [rdi+0x14],esi
    0x22a9a93: ret
    */
    throw "TODO: reconstruct 0x22a9a90";
}
// XP2 pending 0x231ab80
const char * GameCore::Definition::AiScoutUse::GetTypeName() const {
    /* XP2 assembly
    0x231ab80: add    rdi,0x20
    0x231ab84: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ab80";
}
// XP2 pending 0x21e8cf0
void GameCore::Definition::AiScoutUse::SetScoutUseType(const char * scoutUseType) {
    /* XP2 assembly
    0x21e8cf0: push   r14
    0x21e8cf2: push   rbx
    0x21e8cf3: push   rax
    0x21e8cf4: mov    rbx,rsi
    0x21e8cf7: mov    r14,rdi
    0x21e8cfa: lea    rdi,[r14+0x20]
    0x21e8cfe: test   rbx,rbx
    0x21e8d01: je     21e8d15
    0x21e8d03: mov    rsi,rbx
    0x21e8d06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e8d0b: mov    rdi,rbx
    0x21e8d0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e8d13: jmp    21e8d1c
    0x21e8d15: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e8d1a: xor    eax,eax
    0x21e8d1c: mov    DWORD PTR [r14+0x18],eax
    0x21e8d20: add    rsp,0x8
    0x21e8d24: pop    rbx
    0x21e8d25: pop    r14
    0x21e8d27: ret
    */
    throw "TODO: reconstruct 0x21e8cf0";
}
// XP2 pending 0x231ab50
void GameCore::Definition::AiScoutUse::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ab50: push   r14
    0x231ab52: push   rbx
    0x231ab53: push   rax
    0x231ab54: mov    r14,rsi
    0x231ab57: mov    rbx,rdi
    0x231ab5a: call   1e05520 <GameCore::Definition::AiScoutUse::GetTypeName() const@plt>
    0x231ab5f: mov    rdi,rbx
    0x231ab62: mov    rsi,r14
    0x231ab65: mov    rdx,rax
    0x231ab68: add    rsp,0x8
    0x231ab6c: pop    rbx
    0x231ab6d: pop    r14
    0x231ab6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ab50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiScoutUseCollectionBuilder
// XP2 pending 0x21e8d30
GameCore::Definition::AiScoutUse * GameCore::Definition::AiScoutUseCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8d30: push   r14
    0x21e8d32: push   rbx
    0x21e8d33: push   rax
    0x21e8d34: mov    r14,rdi
    0x21e8d37: mov    edi,0x28
    0x21e8d3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8d41: mov    rbx,rax
    0x21e8d44: xorps  xmm0,xmm0
    0x21e8d47: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8d4b: movaps XMMWORD PTR [rbx],xmm0
    0x21e8d4e: mov    QWORD PTR [rbx+0x20],0x0
    0x21e8d56: mov    rdi,rbx
    0x21e8d59: call   1f6cd60 <GameCore::Definition::AiScoutUse::AiScoutUse()@plt>
    0x21e8d5e: mov    rax,QWORD PTR [r14]
    0x21e8d61: xor    esi,esi
    0x21e8d63: mov    rdi,r14
    0x21e8d66: call   QWORD PTR [rax+0xf8]
    0x21e8d6c: mov    rdi,rbx
    0x21e8d6f: mov    esi,eax
    0x21e8d71: call   1f9a8d0 <GameCore::Definition::AiScoutUse::SetDatabaseRowId(int)@plt>
    0x21e8d76: mov    rax,QWORD PTR [r14]
    0x21e8d79: mov    esi,0x1
    0x21e8d7e: mov    rdi,r14
    0x21e8d81: call   QWORD PTR [rax+0xe8]
    0x21e8d87: mov    rdi,rbx
    0x21e8d8a: mov    rsi,rax
    0x21e8d8d: call   1f4e520 <GameCore::Definition::AiScoutUse::SetScoutUseType(char const*)@plt>
    0x21e8d92: mov    rax,rbx
    0x21e8d95: add    rsp,0x8
    0x21e8d99: pop    rbx
    0x21e8d9a: pop    r14
    0x21e8d9c: ret
    0x21e8d9d: mov    r14,rax
    0x21e8da0: mov    rdi,rbx
    0x21e8da3: call   1e79f60 <operator delete(void*)@plt>
    0x21e8da8: mov    rdi,r14
    0x21e8dab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e8d30";
}
// XP2 pending 0x21e8db0
const char * GameCore::Definition::AiScoutUseCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8db0: lea    rax,[rip+0xc4d553]        # 2e3630a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ea>
    0x21e8db7: ret
    */
    throw "TODO: reconstruct 0x21e8db0";
}
// XP2 pending 0x21e8dc0
const char * GameCore::Definition::AiScoutUseCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8dc0: lea    rax,[rip+0xc4d564]        # 2e3632b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x70b>
    0x21e8dc7: ret
    */
    throw "TODO: reconstruct 0x21e8dc0";
}
#endif // XP2 scaffold
