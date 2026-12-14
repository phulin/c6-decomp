
#if 0 // XP2 scaffold
// GameCore::Lua::XP1::ICity
// XP2 pending 0x2cea070
GameCore::Lua::XP1::ICity::ICity() {
    /* XP2 assembly
    0x2cea070: push   rbx
    0x2cea071: mov    rbx,rdi
    0x2cea074: call   1e59170 <GameCore::Lua::ICity::ICity()@plt>
    0x2cea079: mov    rax,QWORD PTR [rip+0xe311e0]        # 3b1b260 <vtable for GameCore::Lua::XP1::ICity+0x27ba0>
    0x2cea080: add    rax,0x10
    0x2cea084: mov    QWORD PTR [rbx],rax
    0x2cea087: pop    rbx
    0x2cea088: ret
    */
    throw "TODO: reconstruct 0x2cea070";
}
// XP2 pending 0x2ce9f60
void GameCore::Lua::XP1::ICity::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce9f60: push   r14
    0x2ce9f62: push   rbx
    0x2ce9f63: push   rax
    0x2ce9f64: mov    r14,QWORD PTR [rip+0xe37ff5]        # 3b21f60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::ms_pkInitializer-0xe5178>
    0x2ce9f6b: cmp    QWORD PTR [r14],0x0
    0x2ce9f6f: je     2ce9f79
    0x2ce9f71: add    rsp,0x8
    0x2ce9f75: pop    rbx
    0x2ce9f76: pop    r14
    0x2ce9f78: ret
    0x2ce9f79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ce9f7e: lea    rdx,[rip+0x2990c6]        # 2f8304b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x74b>
    0x2ce9f85: mov    edi,0x8
    0x2ce9f8a: mov    ecx,0x1c
    0x2ce9f8f: mov    r8d,0x33
    0x2ce9f95: xor    r9d,r9d
    0x2ce9f98: mov    esi,eax
    0x2ce9f9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ce9f9f: mov    rbx,rax
    0x2ce9fa2: mov    QWORD PTR [rbx],0x0
    0x2ce9fa9: mov    rdi,rbx
    0x2ce9fac: call   1e93170 <GameCore::Lua::XP1::ICity::ICity()@plt>
    0x2ce9fb1: mov    rdi,QWORD PTR [r14]
    0x2ce9fb4: mov    QWORD PTR [r14],rbx
    0x2ce9fb7: test   rdi,rdi
    0x2ce9fba: je     2ce9f71
    0x2ce9fbc: add    rsp,0x8
    0x2ce9fc0: pop    rbx
    0x2ce9fc1: pop    r14
    0x2ce9fc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce9f60";
}
// XP2 pending 0x2ce9fd0
void GameCore::Lua::XP1::ICity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ce9fd0: push   rbp
    0x2ce9fd1: push   rbx
    0x2ce9fd2: push   rax
    0x2ce9fd3: mov    ebp,edx
    0x2ce9fd5: mov    rbx,rsi
    0x2ce9fd8: call   1f19910 <GameCore::Lua::ICity::PushMethods(lua_State*, int)@plt>
    0x2ce9fdd: mov    rsi,QWORD PTR [rip+0xe2de94]        # 3b17e78 <GameCore::Lua::XP1::ICity::lChangeLoyalty(lua_State*)+0xe2de68>
    0x2ce9fe4: lea    rcx,[rip+0x2990ad]        # 2f83098 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x798>
    0x2ce9feb: xor    edx,edx
    0x2ce9fed: xor    r8d,r8d
    0x2ce9ff0: mov    rdi,rbx
    0x2ce9ff3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce9ff8: lea    rdx,[rip+0x29909a]        # 2f83099 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x799>
    0x2ce9fff: mov    rdi,rbx
    0x2cea002: mov    esi,ebp
    0x2cea004: add    rsp,0x8
    0x2cea008: pop    rbx
    0x2cea009: pop    rbp
    0x2cea00a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce9fd0";
}
// XP2 pending 0x2cea010
int32 GameCore::Lua::XP1::ICity::lChangeLoyalty(lua_State * L) {
    /* XP2 assembly
    0x2cea010: push   rbp
    0x2cea011: push   r14
    0x2cea013: push   rbx
    0x2cea014: sub    rsp,0x10
    0x2cea018: mov    rbx,rdi
    0x2cea01b: mov    esi,0x1
    0x2cea020: mov    edx,0x1
    0x2cea025: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cea02a: mov    r14,rax
    0x2cea02d: mov    esi,0x2
    0x2cea032: mov    rdi,rbx
    0x2cea035: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cea03a: mov    ebp,eax
    0x2cea03c: mov    rdi,r14
    0x2cea03f: call   1f0cbe0 <GameCore::City::Instance::EditCulturalIdentity()@plt>
    0x2cea044: mov    rbx,rax
    0x2cea047: lea    r14,[rsp+0x8]
    0x2cea04c: mov    rdi,r14
    0x2cea04f: mov    esi,ebp
    0x2cea051: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cea056: mov    rdi,rbx
    0x2cea059: mov    rsi,r14
    0x2cea05c: call   1e69cd0 <GameCore::City::CulturalIdentity::ChangeLoyalty(FixedPointT<8u>)@plt>
    0x2cea061: xor    eax,eax
    0x2cea063: add    rsp,0x10
    0x2cea067: pop    rbx
    0x2cea068: pop    r14
    0x2cea06a: pop    rbp
    0x2cea06b: ret
    */
    throw "TODO: reconstruct 0x2cea010";
}
#endif // XP2 scaffold
