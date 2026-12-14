
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerGovernors
// XP2 pending 0x2cd9eb0
GameCore::Lua::IPlayerGovernors::IPlayerGovernors() {
    /* XP2 assembly
    0x2cd9eb0: mov    rax,QWORD PTR [rip+0xe2e691]        # 3b08548 <vtable for GameCore::Lua::IPlayerGovernors+0x150b8>
    0x2cd9eb7: add    rax,0x10
    0x2cd9ebb: mov    QWORD PTR [rdi],rax
    0x2cd9ebe: ret
    */
    throw "TODO: reconstruct 0x2cd9eb0";
}
// XP2 pending 0x2cd9d90
void GameCore::Lua::IPlayerGovernors::Register(lua_State * L) {
    /* XP2 assembly
    0x2cd9d90: push   r14
    0x2cd9d92: push   rbx
    0x2cd9d93: push   rax
    0x2cd9d94: mov    r14,QWORD PTR [rip+0xe41a35]        # 3b1b7d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::ms_pkInitializer-0xeba08>
    0x2cd9d9b: cmp    QWORD PTR [r14],0x0
    0x2cd9d9f: je     2cd9da9
    0x2cd9da1: add    rsp,0x8
    0x2cd9da5: pop    rbx
    0x2cd9da6: pop    r14
    0x2cd9da8: ret
    0x2cd9da9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cd9dae: lea    rdx,[rip+0x2a8330]        # 2f820e5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0x65>
    0x2cd9db5: mov    edi,0x8
    0x2cd9dba: mov    ecx,0x18
    0x2cd9dbf: mov    r8d,0x33
    0x2cd9dc5: xor    r9d,r9d
    0x2cd9dc8: mov    esi,eax
    0x2cd9dca: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cd9dcf: mov    rbx,rax
    0x2cd9dd2: mov    QWORD PTR [rbx],0x0
    0x2cd9dd9: mov    rdi,rbx
    0x2cd9ddc: call   1ef8a90 <GameCore::Lua::IPlayerGovernors::IPlayerGovernors()@plt>
    0x2cd9de1: mov    rdi,QWORD PTR [r14]
    0x2cd9de4: mov    QWORD PTR [r14],rbx
    0x2cd9de7: test   rdi,rdi
    0x2cd9dea: je     2cd9da1
    0x2cd9dec: add    rsp,0x8
    0x2cd9df0: pop    rbx
    0x2cd9df1: pop    r14
    0x2cd9df3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9d90";
}
// XP2 pending 0x2cd9e10
void GameCore::Lua::IPlayerGovernors::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd9e10: push   rbp
    0x2cd9e11: push   rbx
    0x2cd9e12: push   rax
    0x2cd9e13: mov    ebp,edx
    0x2cd9e15: mov    rbx,rsi
    0x2cd9e18: mov    rsi,QWORD PTR [rip+0xe39d49]        # 3b13b68 <GameCore::Lua::IPlayerGovernors::lGetGovernorPoints(lua_State*)+0xe39c98>
    0x2cd9e1f: lea    rcx,[rip+0x23741d]        # 2f11243 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xb3>
    0x2cd9e26: xor    edx,edx
    0x2cd9e28: xor    r8d,r8d
    0x2cd9e2b: mov    rdi,rbx
    0x2cd9e2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9e33: lea    rdx,[rip+0x23740a]        # 2f11244 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0xb4>
    0x2cd9e3a: mov    rdi,rbx
    0x2cd9e3d: mov    esi,ebp
    0x2cd9e3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd9e44: mov    rsi,QWORD PTR [rip+0xe40025]        # 3b19e70 <GameCore::Lua::IPlayerGovernors::lChangeGovernorPoints(lua_State*)+0xe3ff90>
    0x2cd9e4b: lea    rcx,[rip+0x2a82e7]        # 2f82139 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0xb9>
    0x2cd9e52: xor    edx,edx
    0x2cd9e54: xor    r8d,r8d
    0x2cd9e57: mov    rdi,rbx
    0x2cd9e5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9e5f: lea    rdx,[rip+0x2a82d4]        # 2f8213a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>+0xba>
    0x2cd9e66: mov    rdi,rbx
    0x2cd9e69: mov    esi,ebp
    0x2cd9e6b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd9e70: mov    rsi,QWORD PTR [rip+0xe37f29]        # 3b11da0 <GameCore::Lua::IPlayerGovernors::lGetGovernorPointsSpent(lua_State*)+0xe37eb0>
    0x2cd9e77: lea    rcx,[rip+0x23741c]        # 2f1129a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x10a>
    0x2cd9e7e: xor    edx,edx
    0x2cd9e80: xor    r8d,r8d
    0x2cd9e83: mov    rdi,rbx
    0x2cd9e86: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9e8b: lea    rdx,[rip+0x237409]        # 2f1129b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x10b>
    0x2cd9e92: mov    rdi,rbx
    0x2cd9e95: mov    esi,ebp
    0x2cd9e97: add    rsp,0x8
    0x2cd9e9b: pop    rbx
    0x2cd9e9c: pop    rbp
    0x2cd9e9d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9e10";
}
// XP2 pending 0x2cd9e00
void GameCore::Lua::IPlayerGovernors::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd9e00: jmp    1e8d690 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9e00";
}
// XP2 pending 0x2cda050
const char * GameCore::Lua::IPlayerGovernors::GetTypeName() {
    /* XP2 assembly
    0x2cda050: lea    rax,[rip+0x237364]        # 2f113bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x22b>
    0x2cda057: ret
    */
    throw "TODO: reconstruct 0x2cda050";
}
// XP2 pending 0x2cd9ed0
int32 GameCore::Lua::IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    /* XP2 assembly
    0x2cd9ed0: mov    rsi,QWORD PTR [rip+0xe2dfa9]        # 3b07e80 <GameCore::Player::Governors::GetGovernorPoints() const+0x132fdb0>
    0x2cd9ed7: xor    edx,edx
    0x2cd9ed9: jmp    1faa400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9ed0";
}
// XP2 pending 0x2cd9ee0
int32 GameCore::Lua::IPlayerGovernors::lChangeGovernorPoints(lua_State * L) {
    /* XP2 assembly
    0x2cd9ee0: mov    rsi,QWORD PTR [rip+0xe353b9]        # 3b0f2a0 <GameCore::Player::Governors::ChangeGovernorPoints(int)+0x1002bc0>
    0x2cd9ee7: xor    edx,edx
    0x2cd9ee9: jmp    1f48980 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Governors::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cd9ee0";
}
// XP2 pending 0x2cd9ef0
int32 GameCore::Lua::IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    /* XP2 assembly
    0x2cd9ef0: mov    rsi,QWORD PTR [rip+0xe3fc01]        # 3b19af8 <GameCore::Player::Governors::GetGovernorPointsSpent() const+0x100f8b8>
    0x2cd9ef7: xor    edx,edx
    0x2cd9ef9: jmp    1faa400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Player::Governors::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd9ef0";
}
#endif // XP2 scaffold
