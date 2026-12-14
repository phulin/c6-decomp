
#if 0 // XP2 scaffold
// GameCore::Definition::BoostName
// XP2 pending 0x22245e0
GameCore::Definition::BoostName::BoostName() {
    /* XP2 assembly
    0x22245e0: push   r14
    0x22245e2: push   rbx
    0x22245e3: push   rax
    0x22245e4: mov    rbx,rdi
    0x22245e7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22245ec: mov    rax,QWORD PTR [rip+0x18f81bd]        # 3b1c7b0 <vtable for GameCore::Definition::BoostName+0xf8cc8>
    0x22245f3: add    rax,0x10
    0x22245f7: mov    QWORD PTR [rbx],rax
    0x22245fa: lea    rdi,[rbx+0x20]
    0x22245fe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224603: add    rsp,0x8
    0x2224607: pop    rbx
    0x2224608: pop    r14
    0x222460a: ret
    0x222460b: mov    r14,rax
    0x222460e: mov    rdi,rbx
    0x2224611: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2224616: mov    rdi,r14
    0x2224619: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22245e0";
}
// XP2 pending 0x2278e40
GameCore::Definition::BoostName::~BoostName() {
    /* XP2 assembly
    0x2278e40: push   rbx
    0x2278e41: mov    rbx,rdi
    0x2278e44: mov    rax,QWORD PTR [rip+0x18a3965]        # 3b1c7b0 <vtable for GameCore::Definition::BoostName+0xf8cc8>
    0x2278e4b: add    rax,0x10
    0x2278e4f: mov    QWORD PTR [rbx],rax
    0x2278e52: lea    rdi,[rbx+0x20]
    0x2278e56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278e5b: mov    rdi,rbx
    0x2278e5e: pop    rbx
    0x2278e5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278e40";
}
// XP2 pending 0x2278e70
GameCore::Definition::BoostName::~BoostName() {
    /* XP2 assembly
    0x2278e70: push   rbx
    0x2278e71: mov    rbx,rdi
    0x2278e74: call   1ee42c0 <GameCore::Definition::BoostName::~BoostName()@plt>
    0x2278e79: mov    rdi,rbx
    0x2278e7c: pop    rbx
    0x2278e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278e70";
}
// XP2 pending 0x2284330
int32 GameCore::Definition::BoostName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284330: mov    eax,DWORD PTR [rdi+0x10]
    0x2284333: ret
    */
    throw "TODO: reconstruct 0x2284330";
}
// XP2 pending 0x2224620
void GameCore::Definition::BoostName::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2224620: mov    DWORD PTR [rdi+0x10],esi
    0x2224623: ret
    */
    throw "TODO: reconstruct 0x2224620";
}
// XP2 pending 0x22b01c0
void GameCore::Definition::BoostName::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b01c0: mov    DWORD PTR [rdi+0x14],esi
    0x22b01c3: ret
    */
    throw "TODO: reconstruct 0x22b01c0";
}
// XP2 pending 0x22b06e0
uint32 GameCore::Definition::BoostName::GetTypeHash() const {
    /* XP2 assembly
    0x22b06e0: mov    eax,DWORD PTR [rdi+0x18]
    0x22b06e3: ret
    */
    throw "TODO: reconstruct 0x22b06e0";
}
// XP2 pending 0x231af90
const char * GameCore::Definition::BoostName::GetTypeName() const {
    /* XP2 assembly
    0x231af90: add    rdi,0x20
    0x231af94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231af90";
}
// XP2 pending 0x21ec570
void GameCore::Definition::BoostName::SetBoostType(const char * boostType) {
    /* XP2 assembly
    0x21ec570: push   r14
    0x21ec572: push   rbx
    0x21ec573: push   rax
    0x21ec574: mov    rbx,rsi
    0x21ec577: mov    r14,rdi
    0x21ec57a: lea    rdi,[r14+0x20]
    0x21ec57e: test   rbx,rbx
    0x21ec581: je     21ec595
    0x21ec583: mov    rsi,rbx
    0x21ec586: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec58b: mov    rdi,rbx
    0x21ec58e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec593: jmp    21ec59c
    0x21ec595: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ec59a: xor    eax,eax
    0x21ec59c: mov    DWORD PTR [r14+0x18],eax
    0x21ec5a0: add    rsp,0x8
    0x21ec5a4: pop    rbx
    0x21ec5a5: pop    r14
    0x21ec5a7: ret
    */
    throw "TODO: reconstruct 0x21ec570";
}
// XP2 pending 0x2224630
void GameCore::Definition::BoostName::SetBoostValue(int32 boostValue) {
    /* XP2 assembly
    0x2224630: mov    DWORD PTR [rdi+0x1c],esi
    0x2224633: ret
    */
    throw "TODO: reconstruct 0x2224630";
}
// XP2 pending 0x231af60
void GameCore::Definition::BoostName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231af60: push   r14
    0x231af62: push   rbx
    0x231af63: push   rax
    0x231af64: mov    r14,rsi
    0x231af67: mov    rbx,rdi
    0x231af6a: call   1fa2ae0 <GameCore::Definition::BoostName::GetTypeName() const@plt>
    0x231af6f: mov    rdi,rbx
    0x231af72: mov    rsi,r14
    0x231af75: mov    rdx,rax
    0x231af78: add    rsp,0x8
    0x231af7c: pop    rbx
    0x231af7d: pop    r14
    0x231af7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231af60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostNameCollectionBuilder
// XP2 pending 0x21ec5b0
GameCore::Definition::BoostName * GameCore::Definition::BoostNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ec5b0: push   r14
    0x21ec5b2: push   rbx
    0x21ec5b3: push   rax
    0x21ec5b4: mov    r14,rdi
    0x21ec5b7: mov    edi,0x28
    0x21ec5bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21ec5c1: mov    rbx,rax
    0x21ec5c4: xorps  xmm0,xmm0
    0x21ec5c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ec5cb: movaps XMMWORD PTR [rbx],xmm0
    0x21ec5ce: mov    QWORD PTR [rbx+0x20],0x0
    0x21ec5d6: mov    rdi,rbx
    0x21ec5d9: call   1ee9c20 <GameCore::Definition::BoostName::BoostName()@plt>
    0x21ec5de: mov    rax,QWORD PTR [r14]
    0x21ec5e1: xor    esi,esi
    0x21ec5e3: mov    rdi,r14
    0x21ec5e6: call   QWORD PTR [rax+0xf8]
    0x21ec5ec: mov    rdi,rbx
    0x21ec5ef: mov    esi,eax
    0x21ec5f1: call   1f82f40 <GameCore::Definition::BoostName::SetDatabaseRowId(int)@plt>
    0x21ec5f6: mov    rax,QWORD PTR [r14]
    0x21ec5f9: mov    esi,0x1
    0x21ec5fe: mov    rdi,r14
    0x21ec601: call   QWORD PTR [rax+0xe8]
    0x21ec607: mov    rdi,rbx
    0x21ec60a: mov    rsi,rax
    0x21ec60d: call   1e1a350 <GameCore::Definition::BoostName::SetBoostType(char const*)@plt>
    0x21ec612: mov    rax,QWORD PTR [r14]
    0x21ec615: mov    esi,0x2
    0x21ec61a: mov    rdi,r14
    0x21ec61d: call   QWORD PTR [rax+0xf8]
    0x21ec623: mov    rdi,rbx
    0x21ec626: mov    esi,eax
    0x21ec628: call   1f85ac0 <GameCore::Definition::BoostName::SetBoostValue(int)@plt>
    0x21ec62d: mov    rax,rbx
    0x21ec630: add    rsp,0x8
    0x21ec634: pop    rbx
    0x21ec635: pop    r14
    0x21ec637: ret
    0x21ec638: mov    r14,rax
    0x21ec63b: mov    rdi,rbx
    0x21ec63e: call   1e79f60 <operator delete(void*)@plt>
    0x21ec643: mov    rdi,r14
    0x21ec646: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ec5b0";
}
// XP2 pending 0x21ec650
const char * GameCore::Definition::BoostNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ec650: lea    rax,[rip+0xc4a9fb]        # 2e37052 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1432>
    0x21ec657: ret
    */
    throw "TODO: reconstruct 0x21ec650";
}
// XP2 pending 0x21ec660
const char * GameCore::Definition::BoostNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ec660: lea    rax,[rip+0xc4aa0b]        # 2e37072 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1452>
    0x21ec667: ret
    */
    throw "TODO: reconstruct 0x21ec660";
}
#endif // XP2 scaffold
