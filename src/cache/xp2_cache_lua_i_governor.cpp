
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGovernor
// XP2 pending 0x2813020
GameCore::Cache::Lua::XP2::IGovernor::IGovernor() {
    /* XP2 assembly
    0x2813020: push   rbx
    0x2813021: mov    rbx,rdi
    0x2813024: call   1eb67c0 <GameCore::Cache::Lua::IGovernor::IGovernor()@plt>
    0x2813029: mov    rax,QWORD PTR [rip+0x12feb50]        # 3b11b80 <vtable for GameCore::Cache::Lua::XP2::IGovernor+0x58e90>
    0x2813030: add    rax,0x10
    0x2813034: mov    QWORD PTR [rbx],rax
    0x2813037: pop    rbx
    0x2813038: ret
    */
    throw "TODO: reconstruct 0x2813020";
}
// XP2 pending 0x2812f70
void GameCore::Cache::Lua::XP2::IGovernor::Register(lua_State * L) {
    /* XP2 assembly
    0x2812f70: push   r14
    0x2812f72: push   rbx
    0x2812f73: push   rax
    0x2812f74: mov    r14,QWORD PTR [rip+0x130dc65]        # 3b20be0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::ms_pkInitializer-0xe1fa0>
    0x2812f7b: cmp    QWORD PTR [r14],0x0
    0x2812f7f: je     2812f89
    0x2812f81: add    rsp,0x8
    0x2812f85: pop    rbx
    0x2812f86: pop    r14
    0x2812f88: ret
    0x2812f89: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2812f8e: lea    rdx,[rip+0x703c15]        # 2f16baa <typeinfo name for GameCore::Cache::Lua::XP2::IGameDiplomacy+0x2a>
    0x2812f95: mov    edi,0x8
    0x2812f9a: mov    ecx,0x12
    0x2812f9f: mov    r8d,0x33
    0x2812fa5: xor    r9d,r9d
    0x2812fa8: mov    esi,eax
    0x2812faa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2812faf: mov    rbx,rax
    0x2812fb2: mov    QWORD PTR [rbx],0x0
    0x2812fb9: mov    rdi,rbx
    0x2812fbc: call   1e05ce0 <GameCore::Cache::Lua::XP2::IGovernor::IGovernor()@plt>
    0x2812fc1: mov    rdi,QWORD PTR [r14]
    0x2812fc4: mov    QWORD PTR [r14],rbx
    0x2812fc7: test   rdi,rdi
    0x2812fca: je     2812f81
    0x2812fcc: add    rsp,0x8
    0x2812fd0: pop    rbx
    0x2812fd1: pop    r14
    0x2812fd3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2812f70";
}
// XP2 pending 0x2812fe0
void GameCore::Cache::Lua::XP2::IGovernor::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2812fe0: push   rbp
    0x2812fe1: push   rbx
    0x2812fe2: push   rax
    0x2812fe3: mov    ebp,edx
    0x2812fe5: mov    rbx,rsi
    0x2812fe8: call   1f4da70 <GameCore::Cache::Lua::IGovernor::PushMethods(lua_State*, int)@plt>
    0x2812fed: mov    rsi,QWORD PTR [rip+0x12f6edc]        # 3b09ed0 <GameCore::Cache::Lua::XP2::IGovernor::lCanAssignToMajorCiv(lua_State*)+0x12f6e90>
    0x2812ff4: lea    rcx,[rip+0x703c08]        # 2f16c03 <typeinfo name for GameCore::Cache::Lua::XP2::IGameDiplomacy+0x83>
    0x2812ffb: xor    edx,edx
    0x2812ffd: xor    r8d,r8d
    0x2813000: mov    rdi,rbx
    0x2813003: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813008: lea    rdx,[rip+0x703bf5]        # 2f16c04 <typeinfo name for GameCore::Cache::Lua::XP2::IGameDiplomacy+0x84>
    0x281300f: mov    rdi,rbx
    0x2813012: mov    esi,ebp
    0x2813014: add    rsp,0x8
    0x2813018: pop    rbx
    0x2813019: pop    rbp
    0x281301a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2812fe0";
}
// XP2 pending 0x2813040
int32 GameCore::Cache::Lua::XP2::IGovernor::lCanAssignToMajorCiv(lua_State * L) {
    /* XP2 assembly
    0x2813040: mov    rsi,QWORD PTR [rip+0x12f2cc1]        # 3b05d08 <GameCore::Cache::Governor::Instance::CanAssignToMajorCiv() const+0x12f2cb8>
    0x2813047: xor    edx,edx
    0x2813049: jmp    1e662b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2813040";
}
#endif // XP2 scaffold
