
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IGame
// XP2 pending 0x280e070
GameCore::Cache::Lua::XP1::IGame::IGame() {
    /* XP2 assembly
    0x280e070: push   rbx
    0x280e071: mov    rbx,rdi
    0x280e074: call   1e6c140 <GameCore::Cache::Lua::IGame::IGame()@plt>
    0x280e079: mov    rax,QWORD PTR [rip+0x130d468]        # 3b1b4e8 <vtable for GameCore::Cache::Lua::XP1::IGame+0x62b78>
    0x280e080: add    rax,0x10
    0x280e084: mov    QWORD PTR [rbx],rax
    0x280e087: pop    rbx
    0x280e088: ret
    */
    throw "TODO: reconstruct 0x280e070";
}
// XP2 pending 0x280def0
void GameCore::Cache::Lua::XP1::IGame::Register(lua_State * L) {
    /* XP2 assembly
    0x280def0: push   r15
    0x280def2: push   r14
    0x280def4: push   rbx
    0x280def5: mov    r14,rdi
    0x280def8: mov    r15,QWORD PTR [rip+0x12fb831]        # 3b09730 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::ms_pkInitializer-0xf93a0>
    0x280deff: cmp    QWORD PTR [r15],0x0
    0x280df03: jne    280df4d
    0x280df05: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280df0a: lea    rdx,[rip+0x708216]        # 2f16127 <typeinfo name for GameCore::Cache::Lua::XP1::ICityGrowth+0x27>
    0x280df11: mov    edi,0x8
    0x280df16: mov    ecx,0x16
    0x280df1b: mov    r8d,0x33
    0x280df21: xor    r9d,r9d
    0x280df24: mov    esi,eax
    0x280df26: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280df2b: mov    rbx,rax
    0x280df2e: mov    QWORD PTR [rbx],0x0
    0x280df35: mov    rdi,rbx
    0x280df38: call   1e85b80 <GameCore::Cache::Lua::XP1::IGame::IGame()@plt>
    0x280df3d: mov    rdi,QWORD PTR [r15]
    0x280df40: mov    QWORD PTR [r15],rbx
    0x280df43: test   rdi,rdi
    0x280df46: je     280df4d
    0x280df48: call   1e79f60 <operator delete(void*)@plt>
    0x280df4d: mov    rdi,r14
    0x280df50: pop    rbx
    0x280df51: pop    r14
    0x280df53: pop    r15
    0x280df55: jmp    1ee8390 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280def0";
}
// XP2 pending 0x280df60
void GameCore::Cache::Lua::XP1::IGame::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x280df60: push   rbx
    0x280df61: mov    rbx,rsi
    0x280df64: call   1f70a80 <GameCore::Cache::Lua::IGame::RegisterMembers(lua_State*)@plt>
    0x280df69: mov    rsi,QWORD PTR [rip+0x1306290]        # 3b14200 <GameCore::Cache::Lua::XP1::IGame::lGetHistoryManager(lua_State*)+0x1306250>
    0x280df70: lea    rdx,[rip+0x708205]        # 2f1617c <typeinfo name for GameCore::Cache::Lua::XP1::ICityGrowth+0x7c>
    0x280df77: mov    rdi,rbx
    0x280df7a: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x280df7f: mov    rsi,QWORD PTR [rip+0x130bc0a]        # 3b19b90 <GameCore::Cache::Lua::XP1::IGame::lGetEras(lua_State*)+0x130bba0>
    0x280df86: lea    rdx,[rip+0x773813]        # 2f817a0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfe0>
    0x280df8d: mov    rdi,rbx
    0x280df90: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x280df95: mov    rsi,QWORD PTR [rip+0x130febc]        # 3b1de58 <GameCore::Cache::Lua::XP1::IGame::lGetEmergencyManager(lua_State*)+0x130fe28>
    0x280df9c: lea    rdx,[rip+0x7081eb]        # 2f1618e <typeinfo name for GameCore::Cache::Lua::XP1::ICityGrowth+0x8e>
    0x280dfa3: mov    rdi,rbx
    0x280dfa6: pop    rbx
    0x280dfa7: jmp    1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x280df60";
}
// XP2 pending 0x280dfb0
int32 GameCore::Cache::Lua::XP1::IGame::lGetHistoryManager(lua_State * L) {
    /* XP2 assembly
    0x280dfb0: push   rbp
    0x280dfb1: push   rbx
    0x280dfb2: push   rax
    0x280dfb3: mov    rbx,rdi
    0x280dfb6: xor    ebp,ebp
    0x280dfb8: xor    esi,esi
    0x280dfba: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x280dfbf: test   rax,rax
    0x280dfc2: je     280dfdc
    0x280dfc4: mov    rdi,rax
    0x280dfc7: call   1f6efb0 <GameCore::Cache::Game::Instance::GetHistoryManager() const@plt>
    0x280dfcc: mov    rdi,rbx
    0x280dfcf: mov    rsi,rax
    0x280dfd2: call   1e579c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::Push(lua_State*, GameCore::Cache::Game::History::Manager*)@plt>
    0x280dfd7: mov    ebp,0x1
    0x280dfdc: mov    eax,ebp
    0x280dfde: add    rsp,0x8
    0x280dfe2: pop    rbx
    0x280dfe3: pop    rbp
    0x280dfe4: ret
    */
    throw "TODO: reconstruct 0x280dfb0";
}
// XP2 pending 0x280dff0
int32 GameCore::Cache::Lua::XP1::IGame::lGetEras(lua_State * L) {
    /* XP2 assembly
    0x280dff0: push   rbp
    0x280dff1: push   rbx
    0x280dff2: push   rax
    0x280dff3: mov    rbx,rdi
    0x280dff6: xor    ebp,ebp
    0x280dff8: xor    esi,esi
    0x280dffa: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x280dfff: test   rax,rax
    0x280e002: je     280e01c
    0x280e004: mov    rdi,rax
    0x280e007: call   1f3a0f0 <GameCore::Cache::Game::Instance::GetEras() const@plt>
    0x280e00c: mov    rdi,rbx
    0x280e00f: mov    rsi,rax
    0x280e012: call   1ea78f0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::Push(lua_State*, GameCore::Cache::Game::Eras*)@plt>
    0x280e017: mov    ebp,0x1
    0x280e01c: mov    eax,ebp
    0x280e01e: add    rsp,0x8
    0x280e022: pop    rbx
    0x280e023: pop    rbp
    0x280e024: ret
    */
    throw "TODO: reconstruct 0x280dff0";
}
// XP2 pending 0x280e030
int32 GameCore::Cache::Lua::XP1::IGame::lGetEmergencyManager(lua_State * L) {
    /* XP2 assembly
    0x280e030: push   rbp
    0x280e031: push   rbx
    0x280e032: push   rax
    0x280e033: mov    rbx,rdi
    0x280e036: xor    ebp,ebp
    0x280e038: xor    esi,esi
    0x280e03a: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x280e03f: test   rax,rax
    0x280e042: je     280e05c
    0x280e044: mov    rdi,rax
    0x280e047: call   1f644b0 <GameCore::Cache::Game::Instance::GetEmergencyManager()@plt>
    0x280e04c: mov    rdi,rbx
    0x280e04f: mov    rsi,rax
    0x280e052: call   1ebbab0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>::Push(lua_State*, GameCore::Cache::Emergency::Manager*)@plt>
    0x280e057: mov    ebp,0x1
    0x280e05c: mov    eax,ebp
    0x280e05e: add    rsp,0x8
    0x280e062: pop    rbx
    0x280e063: pop    rbp
    0x280e064: ret
    */
    throw "TODO: reconstruct 0x280e030";
}
#endif // XP2 scaffold
