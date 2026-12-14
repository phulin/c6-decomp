
#if 0 // XP2 scaffold
// GameCore::Lua::IGameEras
// XP2 pending 0x2cbd1c0
GameCore::Lua::IGameEras::IGameEras() {
    /* XP2 assembly
    0x2cbd1c0: mov    rax,QWORD PTR [rip+0xe4fdf9]        # 3b0cfc0 <vtable for GameCore::Lua::IGameEras+0x19f50>
    0x2cbd1c7: add    rax,0x10
    0x2cbd1cb: mov    QWORD PTR [rdi],rax
    0x2cbd1ce: ret
    */
    throw "TODO: reconstruct 0x2cbd1c0";
}
// XP2 pending 0x2cbd080
void GameCore::Lua::IGameEras::Register(lua_State * L) {
    /* XP2 assembly
    0x2cbd080: push   r14
    0x2cbd082: push   rbx
    0x2cbd083: push   rax
    0x2cbd084: mov    r14,QWORD PTR [rip+0xe55e7d]        # 3b12f08 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::ms_pkInitializer-0xf4250>
    0x2cbd08b: cmp    QWORD PTR [r14],0x0
    0x2cbd08f: je     2cbd099
    0x2cbd091: add    rsp,0x8
    0x2cbd095: pop    rbx
    0x2cbd096: pop    r14
    0x2cbd098: ret
    0x2cbd099: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cbd09e: lea    rdx,[rip+0x2c2e57]        # 2f7fefc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance>+0x4c>
    0x2cbd0a5: mov    edi,0x8
    0x2cbd0aa: mov    ecx,0x15
    0x2cbd0af: mov    r8d,0x33
    0x2cbd0b5: xor    r9d,r9d
    0x2cbd0b8: mov    esi,eax
    0x2cbd0ba: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cbd0bf: mov    rbx,rax
    0x2cbd0c2: mov    QWORD PTR [rbx],0x0
    0x2cbd0c9: mov    rdi,rbx
    0x2cbd0cc: call   1efd2f0 <GameCore::Lua::IGameEras::IGameEras()@plt>
    0x2cbd0d1: mov    rdi,QWORD PTR [r14]
    0x2cbd0d4: mov    QWORD PTR [r14],rbx
    0x2cbd0d7: test   rdi,rdi
    0x2cbd0da: je     2cbd091
    0x2cbd0dc: add    rsp,0x8
    0x2cbd0e0: pop    rbx
    0x2cbd0e1: pop    r14
    0x2cbd0e3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cbd080";
}
// XP2 pending 0x2cbd100
void GameCore::Lua::IGameEras::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cbd100: push   rbp
    0x2cbd101: push   rbx
    0x2cbd102: push   rax
    0x2cbd103: mov    ebp,edx
    0x2cbd105: mov    rbx,rsi
    0x2cbd108: mov    rsi,QWORD PTR [rip+0xe5b861]        # 3b18970 <GameCore::Lua::IGameEras::lGetCurrentEra(lua_State*)+0xe5b790>
    0x2cbd10f: lea    rcx,[rip+0x2507ee]        # 2f0d904 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xe4>
    0x2cbd116: xor    edx,edx
    0x2cbd118: xor    r8d,r8d
    0x2cbd11b: mov    rdi,rbx
    0x2cbd11e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd123: lea    rdx,[rip+0x2507db]        # 2f0d905 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xe5>
    0x2cbd12a: mov    rdi,rbx
    0x2cbd12d: mov    esi,ebp
    0x2cbd12f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbd134: mov    rsi,QWORD PTR [rip+0xe4a015]        # 3b07150 <GameCore::Lua::IGameEras::lChangePlayerEraScore(lua_State*)+0xe49fe0>
    0x2cbd13b: lea    rcx,[rip+0x2c2e07]        # 2f7ff49 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance>+0x99>
    0x2cbd142: xor    edx,edx
    0x2cbd144: xor    r8d,r8d
    0x2cbd147: mov    rdi,rbx
    0x2cbd14a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbd14f: lea    rdx,[rip+0x2c2df4]        # 2f7ff4a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance>+0x9a>
    0x2cbd156: mov    rdi,rbx
    0x2cbd159: mov    esi,ebp
    0x2cbd15b: add    rsp,0x8
    0x2cbd15f: pop    rbx
    0x2cbd160: pop    rbp
    0x2cbd161: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cbd100";
}
// XP2 pending 0x2cbd0f0
void GameCore::Lua::IGameEras::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cbd0f0: jmp    1e30bf0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cbd0f0";
}
// XP2 pending 0x2cbd340
const char * GameCore::Lua::IGameEras::GetTypeName() {
    /* XP2 assembly
    0x2cbd340: lea    rax,[rip+0x251044]        # 2f0e38b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xb6b>
    0x2cbd347: ret
    */
    throw "TODO: reconstruct 0x2cbd340";
}
// XP2 pending 0x2cbd1e0
int32 GameCore::Lua::IGameEras::lGetCurrentEra(lua_State * L) {
    /* XP2 assembly
    0x2cbd1e0: mov    rsi,QWORD PTR [rip+0xe57da9]        # 3b14f90 <GameCore::Game::Eras::GetCurrentEra() const+0x1a36ba0>
    0x2cbd1e7: xor    edx,edx
    0x2cbd1e9: jmp    1edeee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>::BasicLuaMethod<GameCore::EraTypes>(lua_State*, GameCore::EraTypes (GameCore::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cbd1e0";
}
// XP2 pending 0x2cbd170
int32 GameCore::Lua::IGameEras::lChangePlayerEraScore(lua_State * L) {
    /* XP2 assembly
    0x2cbd170: push   rbp
    0x2cbd171: push   rbx
    0x2cbd172: push   rax
    0x2cbd173: mov    rbp,rdi
    0x2cbd176: mov    esi,0x2
    0x2cbd17b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbd180: mov    ebx,eax
    0x2cbd182: mov    esi,0x3
    0x2cbd187: mov    rdi,rbp
    0x2cbd18a: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cbd18f: mov    ebp,eax
    0x2cbd191: call   1eebae0 <GameCore::Game::IsInstanced()@plt>
    0x2cbd196: test   al,al
    0x2cbd198: je     2cbd1ad
    0x2cbd19a: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x2cbd19f: xor    ecx,ecx
    0x2cbd1a1: mov    rdi,rax
    0x2cbd1a4: mov    esi,ebx
    0x2cbd1a6: mov    edx,ebp
    0x2cbd1a8: call   1e70230 <GameCore::Game::Eras::ChangeEraScore(GameCore::PlayerTypes, int, GameCore::Game::Eras::EraScoreTypes)@plt>
    0x2cbd1ad: xor    eax,eax
    0x2cbd1af: add    rsp,0x8
    0x2cbd1b3: pop    rbx
    0x2cbd1b4: pop    rbp
    0x2cbd1b5: ret
    */
    throw "TODO: reconstruct 0x2cbd170";
}
#endif // XP2 scaffold
