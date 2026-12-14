
#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerStats
// XP2 pending 0x2cebbc0
GameCore::Lua::XP2::IPlayerStats::IPlayerStats() {
    /* XP2 assembly
    0x2cebbc0: push   rbx
    0x2cebbc1: mov    rbx,rdi
    0x2cebbc4: call   1f8d900 <GameCore::Lua::IPlayerStats::IPlayerStats()@plt>
    0x2cebbc9: mov    rax,QWORD PTR [rip+0xe21560]        # 3b0d130 <vtable for GameCore::Lua::XP2::IPlayerStats+0x197e0>
    0x2cebbd0: add    rax,0x10
    0x2cebbd4: mov    QWORD PTR [rbx],rax
    0x2cebbd7: pop    rbx
    0x2cebbd8: ret
    */
    throw "TODO: reconstruct 0x2cebbc0";
}
// XP2 pending 0x2cebb10
void GameCore::Lua::XP2::IPlayerStats::Register(lua_State * L) {
    /* XP2 assembly
    0x2cebb10: push   r14
    0x2cebb12: push   rbx
    0x2cebb13: push   rax
    0x2cebb14: mov    r14,QWORD PTR [rip+0xe25d55]        # 3b11870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::ms_pkInitializer-0xf5928>
    0x2cebb1b: cmp    QWORD PTR [r14],0x0
    0x2cebb1f: je     2cebb29
    0x2cebb21: add    rsp,0x8
    0x2cebb25: pop    rbx
    0x2cebb26: pop    r14
    0x2cebb28: ret
    0x2cebb29: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cebb2e: lea    rdx,[rip+0x297a61]        # 2f83596 <typeinfo name for GameCore::Lua::XP2::IPlayerResources+0x26>
    0x2cebb35: mov    edi,0x8
    0x2cebb3a: mov    ecx,0x1a
    0x2cebb3f: mov    r8d,0x33
    0x2cebb45: xor    r9d,r9d
    0x2cebb48: mov    esi,eax
    0x2cebb4a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cebb4f: mov    rbx,rax
    0x2cebb52: mov    QWORD PTR [rbx],0x0
    0x2cebb59: mov    rdi,rbx
    0x2cebb5c: call   1f5c700 <GameCore::Lua::XP2::IPlayerStats::IPlayerStats()@plt>
    0x2cebb61: mov    rdi,QWORD PTR [r14]
    0x2cebb64: mov    QWORD PTR [r14],rbx
    0x2cebb67: test   rdi,rdi
    0x2cebb6a: je     2cebb21
    0x2cebb6c: add    rsp,0x8
    0x2cebb70: pop    rbx
    0x2cebb71: pop    r14
    0x2cebb73: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cebb10";
}
// XP2 pending 0x2cebb80
void GameCore::Lua::XP2::IPlayerStats::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cebb80: push   rbp
    0x2cebb81: push   rbx
    0x2cebb82: push   rax
    0x2cebb83: mov    ebp,edx
    0x2cebb85: mov    rbx,rsi
    0x2cebb88: call   1f1b560 <GameCore::Lua::IPlayerStats::PushMethods(lua_State*, int)@plt>
    0x2cebb8d: mov    rsi,QWORD PTR [rip+0xe2d80c]        # 3b193a0 <GameCore::Lua::XP2::IPlayerStats::lChangeScienceVictoryPoints(lua_State*)+0xe2d7c0>
    0x2cebb94: lea    rcx,[rip+0x297a4f]        # 2f835ea <typeinfo name for GameCore::Lua::XP2::IPlayerResources+0x7a>
    0x2cebb9b: xor    edx,edx
    0x2cebb9d: xor    r8d,r8d
    0x2cebba0: mov    rdi,rbx
    0x2cebba3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cebba8: lea    rdx,[rip+0x297a3c]        # 2f835eb <typeinfo name for GameCore::Lua::XP2::IPlayerResources+0x7b>
    0x2cebbaf: mov    rdi,rbx
    0x2cebbb2: mov    esi,ebp
    0x2cebbb4: add    rsp,0x8
    0x2cebbb8: pop    rbx
    0x2cebbb9: pop    rbp
    0x2cebbba: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cebb80";
}
// XP2 pending 0x2cebbe0
int32 GameCore::Lua::XP2::IPlayerStats::lChangeScienceVictoryPoints(lua_State * L) {
    /* XP2 assembly
    0x2cebbe0: mov    rsi,QWORD PTR [rip+0xe1bb61]        # 3b07748 <GameCore::Player::Stats::ChangeScienceVictoryPoints(FixedPointT<8u>)+0xf87568>
    0x2cebbe7: xor    edx,edx
    0x2cebbe9: jmp    1e4c0f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Stats::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cebbe0";
}
#endif // XP2 scaffold
