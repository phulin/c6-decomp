
#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IGame
// XP2 pending 0x2cea4d0
GameCore::Lua::XP1::IGame::IGame() {
    /* XP2 assembly
    0x2cea4d0: push   rbx
    0x2cea4d1: mov    rbx,rdi
    0x2cea4d4: call   1f7f280 <GameCore::Lua::IGame::IGame()@plt>
    0x2cea4d9: mov    rax,QWORD PTR [rip+0xe2a3c8]        # 3b148a8 <vtable for GameCore::Lua::XP1::IGame+0x21168>
    0x2cea4e0: add    rax,0x10
    0x2cea4e4: mov    QWORD PTR [rbx],rax
    0x2cea4e7: pop    rbx
    0x2cea4e8: ret
    */
    throw "TODO: reconstruct 0x2cea4d0";
}
// XP2 pending 0x2cea400
void GameCore::Lua::XP1::IGame::Register(lua_State * L) {
    /* XP2 assembly
    0x2cea400: push   r15
    0x2cea402: push   r14
    0x2cea404: push   rbx
    0x2cea405: mov    r14,rdi
    0x2cea408: mov    r15,QWORD PTR [rip+0xe2a849]        # 3b14c58 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::ms_pkInitializer-0xf24b0>
    0x2cea40f: cmp    QWORD PTR [r15],0x0
    0x2cea413: jne    2cea45d
    0x2cea415: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cea41a: lea    rdx,[rip+0x298d31]        # 2f83152 <typeinfo name for GameCore::Lua::XP1::ICityManager+0x22>
    0x2cea421: mov    edi,0x8
    0x2cea426: mov    ecx,0x16
    0x2cea42b: mov    r8d,0x33
    0x2cea431: xor    r9d,r9d
    0x2cea434: mov    esi,eax
    0x2cea436: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cea43b: mov    rbx,rax
    0x2cea43e: mov    QWORD PTR [rbx],0x0
    0x2cea445: mov    rdi,rbx
    0x2cea448: call   1ef98c0 <GameCore::Lua::XP1::IGame::IGame()@plt>
    0x2cea44d: mov    rdi,QWORD PTR [r15]
    0x2cea450: mov    QWORD PTR [r15],rbx
    0x2cea453: test   rdi,rdi
    0x2cea456: je     2cea45d
    0x2cea458: call   1e79f60 <operator delete(void*)@plt>
    0x2cea45d: mov    rdi,r14
    0x2cea460: pop    rbx
    0x2cea461: pop    r14
    0x2cea463: pop    r15
    0x2cea465: jmp    1f15660 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cea400";
}
// XP2 pending 0x2cea470
void GameCore::Lua::XP1::IGame::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cea470: push   rbx
    0x2cea471: mov    rbx,rsi
    0x2cea474: call   1f65f80 <GameCore::Lua::IGame::RegisterMembers(lua_State*)@plt>
    0x2cea479: mov    rsi,QWORD PTR [rip+0xe1e3c0]        # 3b08840 <GameCore::Lua::XP1::IGame::lGetEras(lua_State*)+0xe1e3b0>
    0x2cea480: lea    rdx,[rip+0x297319]        # 2f817a0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfe0>
    0x2cea487: mov    rdi,rbx
    0x2cea48a: pop    rbx
    0x2cea48b: jmp    1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cea470";
}
// XP2 pending 0x2cea490
int32 GameCore::Lua::XP1::IGame::lGetEras(lua_State * L) {
    /* XP2 assembly
    0x2cea490: push   rbp
    0x2cea491: push   rbx
    0x2cea492: push   rax
    0x2cea493: mov    rbx,rdi
    0x2cea496: xor    ebp,ebp
    0x2cea498: xor    esi,esi
    0x2cea49a: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cea49f: test   rax,rax
    0x2cea4a2: je     2cea4b9
    0x2cea4a4: call   1f724a0 <GameCore::Game::Eras::Edit()@plt>
    0x2cea4a9: mov    rdi,rbx
    0x2cea4ac: mov    rsi,rax
    0x2cea4af: call   1e538b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>::Push(lua_State*, GameCore::Game::Eras*)@plt>
    0x2cea4b4: mov    ebp,0x1
    0x2cea4b9: mov    eax,ebp
    0x2cea4bb: add    rsp,0x8
    0x2cea4bf: pop    rbx
    0x2cea4c0: pop    rbp
    0x2cea4c1: ret
    */
    throw "TODO: reconstruct 0x2cea490";
}
#endif // XP2 scaffold
