
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGame
// XP2 pending 0x2812740
GameCore::Cache::Lua::XP2::IGame::IGame() {
    /* XP2 assembly
    0x2812740: push   rbx
    0x2812741: mov    rbx,rdi
    0x2812744: call   1e85b80 <GameCore::Cache::Lua::XP1::IGame::IGame()@plt>
    0x2812749: mov    rax,QWORD PTR [rip+0x12f8d68]        # 3b0b4b8 <vtable for GameCore::Cache::Lua::XP2::IGame+0x52848>
    0x2812750: add    rax,0x10
    0x2812754: mov    QWORD PTR [rbx],rax
    0x2812757: pop    rbx
    0x2812758: ret
    */
    throw "TODO: reconstruct 0x2812740";
}
// XP2 pending 0x2812670
void GameCore::Cache::Lua::XP2::IGame::Register(lua_State * L) {
    /* XP2 assembly
    0x2812670: push   r15
    0x2812672: push   r14
    0x2812674: push   rbx
    0x2812675: mov    r14,rdi
    0x2812678: mov    r15,QWORD PTR [rip+0x12f70b1]        # 3b09730 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::ms_pkInitializer-0xf93a0>
    0x281267f: cmp    QWORD PTR [r15],0x0
    0x2812683: jne    28126cd
    0x2812685: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281268a: lea    rdx,[rip+0x7043ae]        # 2f16a3f <typeinfo name for GameCore::Cache::Lua::XP2::IGameFalloutManager+0x2f>
    0x2812691: mov    edi,0x8
    0x2812696: mov    ecx,0x14
    0x281269b: mov    r8d,0x33
    0x28126a1: xor    r9d,r9d
    0x28126a4: mov    esi,eax
    0x28126a6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28126ab: mov    rbx,rax
    0x28126ae: mov    QWORD PTR [rbx],0x0
    0x28126b5: mov    rdi,rbx
    0x28126b8: call   1e90f20 <GameCore::Cache::Lua::XP2::IGame::IGame()@plt>
    0x28126bd: mov    rdi,QWORD PTR [r15]
    0x28126c0: mov    QWORD PTR [r15],rbx
    0x28126c3: test   rdi,rdi
    0x28126c6: je     28126cd
    0x28126c8: call   1e79f60 <operator delete(void*)@plt>
    0x28126cd: mov    rdi,r14
    0x28126d0: pop    rbx
    0x28126d1: pop    r14
    0x28126d3: pop    r15
    0x28126d5: jmp    1ee8390 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2812670";
}
// XP2 pending 0x28126e0
void GameCore::Cache::Lua::XP2::IGame::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x28126e0: push   rbx
    0x28126e1: mov    rbx,rsi
    0x28126e4: call   1f3ac60 <GameCore::Cache::Lua::XP1::IGame::RegisterMembers(lua_State*)@plt>
    0x28126e9: mov    rsi,QWORD PTR [rip+0x12fed10]        # 3b11400 <GameCore::Cache::Lua::XP2::IGame::lGetWorldCongress(lua_State*)+0x12fed00>
    0x28126f0: lea    rdx,[rip+0x70439d]        # 2f16a94 <typeinfo name for GameCore::Cache::Lua::XP2::IGameFalloutManager+0x84>
    0x28126f7: mov    rdi,rbx
    0x28126fa: pop    rbx
    0x28126fb: jmp    1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x28126e0";
}
// XP2 pending 0x2812700
int32 GameCore::Cache::Lua::XP2::IGame::lGetWorldCongress(lua_State * L) {
    /* XP2 assembly
    0x2812700: push   rbp
    0x2812701: push   rbx
    0x2812702: push   rax
    0x2812703: mov    rbx,rdi
    0x2812706: xor    ebp,ebp
    0x2812708: xor    esi,esi
    0x281270a: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x281270f: test   rax,rax
    0x2812712: je     2812729
    0x2812714: call   1e88480 <GameCore::Cache::Congress::Manager::Edit()@plt>
    0x2812719: mov    rdi,rbx
    0x281271c: mov    rsi,rax
    0x281271f: call   1eb9fd0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>::Push(lua_State*, GameCore::Cache::Congress::Manager*)@plt>
    0x2812724: mov    ebp,0x1
    0x2812729: mov    eax,ebp
    0x281272b: add    rsp,0x8
    0x281272f: pop    rbx
    0x2812730: pop    rbp
    0x2812731: ret
    */
    throw "TODO: reconstruct 0x2812700";
}
#endif // XP2 scaffold
