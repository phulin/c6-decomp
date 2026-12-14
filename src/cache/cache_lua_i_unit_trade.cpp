
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitTrade
// XP2 pending 0x27b4a70
GameCore::Cache::Lua::IUnitTrade::IUnitTrade() {
    /* XP2 assembly
    0x27b4a70: mov    rax,QWORD PTR [rip+0x136c831]        # 3b212a8 <vtable for GameCore::Cache::Lua::IUnitTrade+0x697a8>
    0x27b4a77: add    rax,0x10
    0x27b4a7b: mov    QWORD PTR [rdi],rax
    0x27b4a7e: ret
    */
    throw "TODO: reconstruct 0x27b4a70";
}
// XP2 pending 0x27b4900
void GameCore::Cache::Lua::IUnitTrade::Register(lua_State * L) {
    /* XP2 assembly
    0x27b4900: push   r14
    0x27b4902: push   rbx
    0x27b4903: push   rax
    0x27b4904: mov    r14,QWORD PTR [rip+0x13662fd]        # 3b1ac08 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::ms_pkInitializer-0xe8148>
    0x27b490b: cmp    QWORD PTR [r14],0x0
    0x27b490f: je     27b4919
    0x27b4911: add    rsp,0x8
    0x27b4915: pop    rbx
    0x27b4916: pop    r14
    0x27b4918: ret
    0x27b4919: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27b491e: lea    rdx,[rip+0x75fc3a]        # 2f1455f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x9f>
    0x27b4925: mov    edi,0x8
    0x27b492a: mov    ecx,0x1a
    0x27b492f: mov    r8d,0x33
    0x27b4935: xor    r9d,r9d
    0x27b4938: mov    esi,eax
    0x27b493a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27b493f: mov    rbx,rax
    0x27b4942: mov    QWORD PTR [rbx],0x0
    0x27b4949: mov    rdi,rbx
    0x27b494c: call   1e4de90 <GameCore::Cache::Lua::IUnitTrade::IUnitTrade()@plt>
    0x27b4951: mov    rdi,QWORD PTR [r14]
    0x27b4954: mov    QWORD PTR [r14],rbx
    0x27b4957: test   rdi,rdi
    0x27b495a: je     27b4911
    0x27b495c: add    rsp,0x8
    0x27b4960: pop    rbx
    0x27b4961: pop    r14
    0x27b4963: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27b4900";
}
// XP2 pending 0x27b4980
void GameCore::Cache::Lua::IUnitTrade::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27b4980: push   rbp
    0x27b4981: push   rbx
    0x27b4982: push   rax
    0x27b4983: mov    ebp,edx
    0x27b4985: mov    rbx,rsi
    0x27b4988: mov    rsi,QWORD PTR [rip+0x1351401]        # 3b05d90 <GameCore::Cache::Lua::IUnitTrade::lGetLastOriginTradeCityComponentID(lua_State*)+0x13513a0>
    0x27b498f: lea    rcx,[rip+0x75fc20]        # 2f145b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0xf6>
    0x27b4996: xor    edx,edx
    0x27b4998: xor    r8d,r8d
    0x27b499b: mov    rdi,rbx
    0x27b499e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b49a3: lea    rdx,[rip+0x75fc0d]        # 2f145b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0xf7>
    0x27b49aa: mov    rdi,rbx
    0x27b49ad: mov    esi,ebp
    0x27b49af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b49b4: mov    rsi,QWORD PTR [rip+0x136715d]        # 3b1bb18 <GameCore::Cache::Lua::IUnitTrade::lGetLastDestinationTradeCityComponentID(lua_State*)+0x13670e8>
    0x27b49bb: lea    rcx,[rip+0x75fc17]        # 2f145d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x119>
    0x27b49c2: xor    edx,edx
    0x27b49c4: xor    r8d,r8d
    0x27b49c7: mov    rdi,rbx
    0x27b49ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b49cf: lea    rdx,[rip+0x75fc04]        # 2f145da <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x11a>
    0x27b49d6: mov    rdi,rbx
    0x27b49d9: mov    esi,ebp
    0x27b49db: add    rsp,0x8
    0x27b49df: pop    rbx
    0x27b49e0: pop    rbp
    0x27b49e1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b4980";
}
// XP2 pending 0x27b4970
void GameCore::Cache::Lua::IUnitTrade::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b4970: jmp    1fa2190 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27b4970";
}
// XP2 pending 0x27af6d0
const char * GameCore::Cache::Lua::IUnitTrade::GetTypeName() {
    /* XP2 assembly
    0x27af6d0: lea    rax,[rip+0x764369]        # 2f13a40 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x490>
    0x27af6d7: ret
    */
    throw "TODO: reconstruct 0x27af6d0";
}
// XP2 pending 0x27b49f0
int32 GameCore::Cache::Lua::IUnitTrade::lGetLastOriginTradeCityComponentID(lua_State * L) {
    /* XP2 assembly
    0x27b49f0: push   r14
    0x27b49f2: push   rbx
    0x27b49f3: push   rax
    0x27b49f4: mov    rbx,rdi
    0x27b49f7: mov    esi,0x1
    0x27b49fc: mov    edx,0x1
    0x27b4a01: call   1e8d820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x27b4a06: mov    r14,rsp
    0x27b4a09: mov    rdi,r14
    0x27b4a0c: mov    rsi,rax
    0x27b4a0f: call   1e768c0 <GameCore::Cache::Unit::Trade::GetLastOriginTradeCityComponentID() const@plt>
    0x27b4a14: mov    rdi,rbx
    0x27b4a17: mov    rsi,r14
    0x27b4a1a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27b4a1f: mov    eax,0x1
    0x27b4a24: add    rsp,0x8
    0x27b4a28: pop    rbx
    0x27b4a29: pop    r14
    0x27b4a2b: ret
    */
    throw "TODO: reconstruct 0x27b49f0";
}
// XP2 pending 0x27b4a30
int32 GameCore::Cache::Lua::IUnitTrade::lGetLastDestinationTradeCityComponentID(lua_State * L) {
    /* XP2 assembly
    0x27b4a30: push   r14
    0x27b4a32: push   rbx
    0x27b4a33: push   rax
    0x27b4a34: mov    rbx,rdi
    0x27b4a37: mov    esi,0x1
    0x27b4a3c: mov    edx,0x1
    0x27b4a41: call   1e8d820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::GetInstance(lua_State*, int, bool)@plt>
    0x27b4a46: mov    r14,rsp
    0x27b4a49: mov    rdi,r14
    0x27b4a4c: mov    rsi,rax
    0x27b4a4f: call   1ee3730 <GameCore::Cache::Unit::Trade::GetLastDestinationTradeCityComponentID() const@plt>
    0x27b4a54: mov    rdi,rbx
    0x27b4a57: mov    rsi,r14
    0x27b4a5a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27b4a5f: mov    eax,0x1
    0x27b4a64: add    rsp,0x8
    0x27b4a68: pop    rbx
    0x27b4a69: pop    r14
    0x27b4a6b: ret
    */
    throw "TODO: reconstruct 0x27b4a30";
}
#endif // XP2 scaffold
