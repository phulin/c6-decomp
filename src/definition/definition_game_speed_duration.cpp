
#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_Duration
// XP2 pending 0x22353e0
GameCore::Definition::GameSpeed_Duration::GameSpeed_Duration() {
    /* XP2 assembly
    0x22353e0: push   r14
    0x22353e2: push   rbx
    0x22353e3: push   rax
    0x22353e4: mov    rbx,rdi
    0x22353e7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22353ec: mov    rax,QWORD PTR [rip+0x18e7f6d]        # 3b1d360 <vtable for GameCore::Definition::GameSpeed_Duration+0xf82f8>
    0x22353f3: add    rax,0x10
    0x22353f7: mov    QWORD PTR [rbx],rax
    0x22353fa: lea    rdi,[rbx+0x20]
    0x22353fe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235403: add    rsp,0x8
    0x2235407: pop    rbx
    0x2235408: pop    r14
    0x223540a: ret
    0x223540b: mov    r14,rax
    0x223540e: mov    rdi,rbx
    0x2235411: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235416: mov    rdi,r14
    0x2235419: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22353e0";
}
// XP2 pending 0x227c1d0
GameCore::Definition::GameSpeed_Duration::~GameSpeed_Duration() {
    /* XP2 assembly
    0x227c1d0: push   rbx
    0x227c1d1: mov    rbx,rdi
    0x227c1d4: mov    rax,QWORD PTR [rip+0x18a1185]        # 3b1d360 <vtable for GameCore::Definition::GameSpeed_Duration+0xf82f8>
    0x227c1db: add    rax,0x10
    0x227c1df: mov    QWORD PTR [rbx],rax
    0x227c1e2: lea    rdi,[rbx+0x20]
    0x227c1e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c1eb: mov    rdi,rbx
    0x227c1ee: pop    rbx
    0x227c1ef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c1d0";
}
// XP2 pending 0x227c200
GameCore::Definition::GameSpeed_Duration::~GameSpeed_Duration() {
    /* XP2 assembly
    0x227c200: push   rbx
    0x227c201: mov    rbx,rdi
    0x227c204: call   1e13160 <GameCore::Definition::GameSpeed_Duration::~GameSpeed_Duration()@plt>
    0x227c209: mov    rdi,rbx
    0x227c20c: pop    rbx
    0x227c20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c200";
}
// XP2 pending 0x2294240
int32 GameCore::Definition::GameSpeed_Duration::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294240: mov    eax,DWORD PTR [rdi+0x10]
    0x2294243: ret
    */
    throw "TODO: reconstruct 0x2294240";
}
// XP2 pending 0x2235420
void GameCore::Definition::GameSpeed_Duration::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235420: mov    DWORD PTR [rdi+0x10],esi
    0x2235423: ret
    */
    throw "TODO: reconstruct 0x2235420";
}
// XP2 pending 0x22ce5c0
void GameCore::Definition::GameSpeed_Duration::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ce5c0: mov    DWORD PTR [rdi+0x14],esi
    0x22ce5c3: ret
    */
    throw "TODO: reconstruct 0x22ce5c0";
}
// XP2 pending 0x21f9d20
void GameCore::Definition::GameSpeed_Duration::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    /* XP2 assembly
    0x21f9d20: add    rdi,0x20
    0x21f9d24: test   rsi,rsi
    0x21f9d27: je     21f9d2e
    0x21f9d29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9d2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f9d20";
}
// XP2 pending 0x2235430
void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsOnStandard(int32 numberOfTurnsOnStandard) {
    /* XP2 assembly
    0x2235430: mov    DWORD PTR [rdi+0x18],esi
    0x2235433: ret
    */
    throw "TODO: reconstruct 0x2235430";
}
// XP2 pending 0x2235440
void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsScaled(int32 numberOfTurnsScaled) {
    /* XP2 assembly
    0x2235440: mov    DWORD PTR [rdi+0x1c],esi
    0x2235443: ret
    */
    throw "TODO: reconstruct 0x2235440";
}
// XP2 pending 0x231c140
void GameCore::Definition::GameSpeed_Duration::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c140: ret
    */
    throw "TODO: reconstruct 0x231c140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_DurationCollectionBuilder
// XP2 pending 0x21f9d40
GameCore::Definition::GameSpeed_Duration * GameCore::Definition::GameSpeed_DurationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9d40: push   r14
    0x21f9d42: push   rbx
    0x21f9d43: push   rax
    0x21f9d44: mov    r14,rdi
    0x21f9d47: mov    edi,0x28
    0x21f9d4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9d51: mov    rbx,rax
    0x21f9d54: xorps  xmm0,xmm0
    0x21f9d57: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f9d5b: movaps XMMWORD PTR [rbx],xmm0
    0x21f9d5e: mov    QWORD PTR [rbx+0x20],0x0
    0x21f9d66: mov    rdi,rbx
    0x21f9d69: call   1e87e30 <GameCore::Definition::GameSpeed_Duration::GameSpeed_Duration()@plt>
    0x21f9d6e: mov    rax,QWORD PTR [r14]
    0x21f9d71: xor    esi,esi
    0x21f9d73: mov    rdi,r14
    0x21f9d76: call   QWORD PTR [rax+0xf8]
    0x21f9d7c: mov    rdi,rbx
    0x21f9d7f: mov    esi,eax
    0x21f9d81: call   1f7b5b0 <GameCore::Definition::GameSpeed_Duration::SetDatabaseRowId(int)@plt>
    0x21f9d86: mov    rax,QWORD PTR [r14]
    0x21f9d89: mov    esi,0x1
    0x21f9d8e: mov    rdi,r14
    0x21f9d91: call   QWORD PTR [rax+0xe8]
    0x21f9d97: mov    rdi,rbx
    0x21f9d9a: mov    rsi,rax
    0x21f9d9d: call   1e98df0 <GameCore::Definition::GameSpeed_Duration::SetGameSpeedScalingType(char const*)@plt>
    0x21f9da2: mov    rax,QWORD PTR [r14]
    0x21f9da5: mov    esi,0x2
    0x21f9daa: mov    rdi,r14
    0x21f9dad: call   QWORD PTR [rax+0xf8]
    0x21f9db3: mov    rdi,rbx
    0x21f9db6: mov    esi,eax
    0x21f9db8: call   1e91ba0 <GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsOnStandard(int)@plt>
    0x21f9dbd: mov    rax,QWORD PTR [r14]
    0x21f9dc0: mov    esi,0x3
    0x21f9dc5: mov    rdi,r14
    0x21f9dc8: call   QWORD PTR [rax+0xf8]
    0x21f9dce: mov    rdi,rbx
    0x21f9dd1: mov    esi,eax
    0x21f9dd3: call   1e3a100 <GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsScaled(int)@plt>
    0x21f9dd8: mov    rax,rbx
    0x21f9ddb: add    rsp,0x8
    0x21f9ddf: pop    rbx
    0x21f9de0: pop    r14
    0x21f9de2: ret
    0x21f9de3: mov    r14,rax
    0x21f9de6: mov    rdi,rbx
    0x21f9de9: call   1e79f60 <operator delete(void*)@plt>
    0x21f9dee: mov    rdi,r14
    0x21f9df1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9d40";
}
// XP2 pending 0x21f9e00
const char * GameCore::Definition::GameSpeed_DurationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9e00: lea    rax,[rip+0xc41417]        # 2e3b21e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x55fe>
    0x21f9e07: ret
    */
    throw "TODO: reconstruct 0x21f9e00";
}
// XP2 pending 0x21f9e10
const char * GameCore::Definition::GameSpeed_DurationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9e10: lea    rax,[rip+0xc41430]        # 2e3b247 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5627>
    0x21f9e17: ret
    */
    throw "TODO: reconstruct 0x21f9e10";
}
#endif // XP2 scaffold
