
#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentBonusName
// XP2 pending 0x2236300
GameCore::Definition::GovernmentBonusName::GovernmentBonusName() {
    /* XP2 assembly
    0x2236300: push   r14
    0x2236302: push   rbx
    0x2236303: push   rax
    0x2236304: mov    rbx,rdi
    0x2236307: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223630c: mov    rax,QWORD PTR [rip+0x18d5515]        # 3b0b828 <vtable for GameCore::Definition::GovernmentBonusName+0xe65c0>
    0x2236313: add    rax,0x10
    0x2236317: mov    QWORD PTR [rbx],rax
    0x223631a: lea    rdi,[rbx+0x20]
    0x223631e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236323: add    rsp,0x8
    0x2236327: pop    rbx
    0x2236328: pop    r14
    0x223632a: ret
    0x223632b: mov    r14,rax
    0x223632e: mov    rdi,rbx
    0x2236331: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236336: mov    rdi,r14
    0x2236339: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236300";
}
// XP2 pending 0x227c5b0
GameCore::Definition::GovernmentBonusName::~GovernmentBonusName() {
    /* XP2 assembly
    0x227c5b0: push   rbx
    0x227c5b1: mov    rbx,rdi
    0x227c5b4: mov    rax,QWORD PTR [rip+0x188f26d]        # 3b0b828 <vtable for GameCore::Definition::GovernmentBonusName+0xe65c0>
    0x227c5bb: add    rax,0x10
    0x227c5bf: mov    QWORD PTR [rbx],rax
    0x227c5c2: lea    rdi,[rbx+0x20]
    0x227c5c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c5cb: mov    rdi,rbx
    0x227c5ce: pop    rbx
    0x227c5cf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c5b0";
}
// XP2 pending 0x227c5e0
GameCore::Definition::GovernmentBonusName::~GovernmentBonusName() {
    /* XP2 assembly
    0x227c5e0: push   rbx
    0x227c5e1: mov    rbx,rdi
    0x227c5e4: call   1f692e0 <GameCore::Definition::GovernmentBonusName::~GovernmentBonusName()@plt>
    0x227c5e9: mov    rdi,rbx
    0x227c5ec: pop    rbx
    0x227c5ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c5e0";
}
// XP2 pending 0x2236340
void GameCore::Definition::GovernmentBonusName::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2236340: mov    DWORD PTR [rdi+0x10],esi
    0x2236343: ret
    */
    throw "TODO: reconstruct 0x2236340";
}
// XP2 pending 0x22d2800
void GameCore::Definition::GovernmentBonusName::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d2800: mov    DWORD PTR [rdi+0x14],esi
    0x22d2803: ret
    */
    throw "TODO: reconstruct 0x22d2800";
}
// XP2 pending 0x231c400
const char * GameCore::Definition::GovernmentBonusName::GetTypeName() const {
    /* XP2 assembly
    0x231c400: add    rdi,0x20
    0x231c404: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c400";
}
// XP2 pending 0x21fae50
void GameCore::Definition::GovernmentBonusName::SetGovernmentBonusType(const char * governmentBonusType) {
    /* XP2 assembly
    0x21fae50: push   r14
    0x21fae52: push   rbx
    0x21fae53: push   rax
    0x21fae54: mov    rbx,rsi
    0x21fae57: mov    r14,rdi
    0x21fae5a: lea    rdi,[r14+0x20]
    0x21fae5e: test   rbx,rbx
    0x21fae61: je     21fae75
    0x21fae63: mov    rsi,rbx
    0x21fae66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fae6b: mov    rdi,rbx
    0x21fae6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fae73: jmp    21fae7c
    0x21fae75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fae7a: xor    eax,eax
    0x21fae7c: mov    DWORD PTR [r14+0x18],eax
    0x21fae80: add    rsp,0x8
    0x21fae84: pop    rbx
    0x21fae85: pop    r14
    0x21fae87: ret
    */
    throw "TODO: reconstruct 0x21fae50";
}
// XP2 pending 0x231c3d0
void GameCore::Definition::GovernmentBonusName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c3d0: push   r14
    0x231c3d2: push   rbx
    0x231c3d3: push   rax
    0x231c3d4: mov    r14,rsi
    0x231c3d7: mov    rbx,rdi
    0x231c3da: call   1e3d640 <GameCore::Definition::GovernmentBonusName::GetTypeName() const@plt>
    0x231c3df: mov    rdi,rbx
    0x231c3e2: mov    rsi,r14
    0x231c3e5: mov    rdx,rax
    0x231c3e8: add    rsp,0x8
    0x231c3ec: pop    rbx
    0x231c3ed: pop    r14
    0x231c3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentBonusNameCollectionBuilder
// XP2 pending 0x21fae90
GameCore::Definition::GovernmentBonusName * GameCore::Definition::GovernmentBonusNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fae90: push   r14
    0x21fae92: push   rbx
    0x21fae93: push   rax
    0x21fae94: mov    r14,rdi
    0x21fae97: mov    edi,0x28
    0x21fae9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21faea1: mov    rbx,rax
    0x21faea4: xorps  xmm0,xmm0
    0x21faea7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21faeab: movaps XMMWORD PTR [rbx],xmm0
    0x21faeae: mov    QWORD PTR [rbx+0x20],0x0
    0x21faeb6: mov    rdi,rbx
    0x21faeb9: call   1e22d80 <GameCore::Definition::GovernmentBonusName::GovernmentBonusName()@plt>
    0x21faebe: mov    rax,QWORD PTR [r14]
    0x21faec1: xor    esi,esi
    0x21faec3: mov    rdi,r14
    0x21faec6: call   QWORD PTR [rax+0xf8]
    0x21faecc: mov    rdi,rbx
    0x21faecf: mov    esi,eax
    0x21faed1: call   1f39590 <GameCore::Definition::GovernmentBonusName::SetDatabaseRowId(int)@plt>
    0x21faed6: mov    rax,QWORD PTR [r14]
    0x21faed9: mov    esi,0x1
    0x21faede: mov    rdi,r14
    0x21faee1: call   QWORD PTR [rax+0xe8]
    0x21faee7: mov    rdi,rbx
    0x21faeea: mov    rsi,rax
    0x21faeed: call   1eb6700 <GameCore::Definition::GovernmentBonusName::SetGovernmentBonusType(char const*)@plt>
    0x21faef2: mov    rax,rbx
    0x21faef5: add    rsp,0x8
    0x21faef9: pop    rbx
    0x21faefa: pop    r14
    0x21faefc: ret
    0x21faefd: mov    r14,rax
    0x21faf00: mov    rdi,rbx
    0x21faf03: call   1e79f60 <operator delete(void*)@plt>
    0x21faf08: mov    rdi,r14
    0x21faf0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fae90";
}
// XP2 pending 0x21faf10
const char * GameCore::Definition::GovernmentBonusNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21faf10: lea    rax,[rip+0xc408b4]        # 2e3b7cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5bab>
    0x21faf17: ret
    */
    throw "TODO: reconstruct 0x21faf10";
}
// XP2 pending 0x21faf20
const char * GameCore::Definition::GovernmentBonusNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21faf20: lea    rax,[rip+0xc408ce]        # 2e3b7f5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5bd5>
    0x21faf27: ret
    */
    throw "TODO: reconstruct 0x21faf20";
}
#endif // XP2 scaffold
