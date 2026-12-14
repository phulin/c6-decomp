
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGame
// XP2 pending 0x27886f0
GameCore::Cache::Lua::IGame::IGame() {
    /* XP2 assembly
    0x27886f0: mov    rax,QWORD PTR [rip+0x1381f91]        # 3b0a688 <vtable for GameCore::Cache::Lua::IGame+0x53e68>
    0x27886f7: add    rax,0x10
    0x27886fb: mov    QWORD PTR [rdi],rax
    0x27886fe: ret
    */
    throw "TODO: reconstruct 0x27886f0";
}
// XP2 pending 0x2786af0
void GameCore::Cache::Lua::IGame::Register(lua_State * L) {
    /* XP2 assembly
    0x2786af0: push   r15
    0x2786af2: push   r14
    0x2786af4: push   rbx
    0x2786af5: mov    r14,rdi
    0x2786af8: mov    r15,QWORD PTR [rip+0x1382c31]        # 3b09730 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::ms_pkInitializer-0xf93a0>
    0x2786aff: cmp    QWORD PTR [r15],0x0
    0x2786b03: jne    2786b4d
    0x2786b05: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2786b0a: lea    rdx,[rip+0x78639d]        # 2f0ceae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x5e>
    0x2786b11: mov    edi,0x8
    0x2786b16: mov    ecx,0x4f
    0x2786b1b: mov    r8d,0x33
    0x2786b21: xor    r9d,r9d
    0x2786b24: mov    esi,eax
    0x2786b26: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2786b2b: mov    rbx,rax
    0x2786b2e: mov    QWORD PTR [rbx],0x0
    0x2786b35: mov    rdi,rbx
    0x2786b38: call   1e6c140 <GameCore::Cache::Lua::IGame::IGame()@plt>
    0x2786b3d: mov    rdi,QWORD PTR [r15]
    0x2786b40: mov    QWORD PTR [r15],rbx
    0x2786b43: test   rdi,rdi
    0x2786b46: je     2786b4d
    0x2786b48: call   1e79f60 <operator delete(void*)@plt>
    0x2786b4d: mov    rdi,r14
    0x2786b50: pop    rbx
    0x2786b51: pop    r14
    0x2786b53: pop    r15
    0x2786b55: jmp    1ee8390 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2786af0";
}
// XP2 pending 0x278b1d0
const char * GameCore::Cache::Lua::IGame::GetInstanceName() {
    /* XP2 assembly
    0x278b1d0: lea    rax,[rip+0x7deda9]        # 2f69f80 <RecycledIDContainerVersion_Current+0x36c>
    0x278b1d7: ret
    */
    throw "TODO: reconstruct 0x278b1d0";
}
// XP2 pending 0x2786b60
GameCore::Cache::Game::Instance * GameCore::Cache::Lua::IGame::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2786b60: push   rax
    0x2786b61: call   1f50830 <GameCore::Cache::Context::GetGame()@plt>
    0x2786b66: pop    rcx
    0x2786b67: ret
    */
    throw "TODO: reconstruct 0x2786b60";
}
// XP2 pending 0x2786b70
void GameCore::Cache::Lua::IGame::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2786b70: push   rbx
    0x2786b71: mov    rbx,rsi
    0x2786b74: xor    edi,edi
    0x2786b76: mov    esi,0x1
    0x2786b7b: call   1f7cab0 <Platform::GetTime(bool, bool)@plt>
    0x2786b80: lea    rdi,[rip+0x147bf39]        # 3c02ac0 <GameCore::Cache::Lua::ms_Random>
    0x2786b87: mov    esi,eax
    0x2786b89: call   1e24610 <Math::RandomPCG32::Seed(unsigned int)@plt>
    0x2786b8e: mov    rsi,QWORD PTR [rip+0x13857ab]        # 3b0c340 <GameCore::Cache::Lua::IGame::lGetComponentID(lua_State*)+0x1385370>
    0x2786b95: lea    rdx,[rip+0x7833f3]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2786b9c: mov    rdi,rbx
    0x2786b9f: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786ba4: mov    rsi,QWORD PTR [rip+0x13820dd]        # 3b08c88 <GameCore::Cache::Lua::IGame::lGetCurrentGameTurn(lua_State*)+0x1380538>
    0x2786bab: lea    rdx,[rip+0x78634e]        # 2f0cf00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xb0>
    0x2786bb2: mov    rdi,rbx
    0x2786bb5: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786bba: mov    rsi,QWORD PTR [rip+0x1394377]        # 3b1af38 <GameCore::Cache::Lua::IGame::lGetMaxGameTurns(lua_State*)+0x13927d8>
    0x2786bc1: lea    rdx,[rip+0x78634b]        # 2f0cf13 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xc3>
    0x2786bc8: mov    rdi,rbx
    0x2786bcb: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786bd0: mov    rsi,QWORD PTR [rip+0x13964a9]        # 3b1d080 <GameCore::Cache::Lua::IGame::lGetGameEndTurn(lua_State*)+0x1394910>
    0x2786bd7: lea    rdx,[rip+0x786345]        # 2f0cf23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xd3>
    0x2786bde: mov    rdi,rbx
    0x2786be1: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786be6: mov    rsi,QWORD PTR [rip+0x1386ddb]        # 3b0d9c8 <GameCore::Cache::Lua::IGame::lGetLocalPlayer(lua_State*)+0x1385248>
    0x2786bed: lea    rdx,[rip+0x78633e]        # 2f0cf32 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xe2>
    0x2786bf4: mov    rdi,rbx
    0x2786bf7: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786bfc: mov    rsi,QWORD PTR [rip+0x1381c55]        # 3b08858 <GameCore::Cache::Lua::IGame::lGetLocalObserver(lua_State*)+0x13800c8>
    0x2786c03: lea    rdx,[rip+0x786337]        # 2f0cf41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xf1>
    0x2786c0a: mov    rdi,rbx
    0x2786c0d: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c12: mov    rsi,QWORD PTR [rip+0x138e07f]        # 3b14c98 <GameCore::Cache::Lua::IGame::lObserverCanSeePlayer(lua_State*)+0x138c4f8>
    0x2786c19: lea    rdx,[rip+0x786332]        # 2f0cf52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x102>
    0x2786c20: mov    rdi,rbx
    0x2786c23: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c28: mov    rsi,QWORD PTR [rip+0x13961a1]        # 3b1cdd0 <GameCore::Cache::Lua::IGame::lGetTradeManager(lua_State*)+0x1395dc0>
    0x2786c2f: lea    rdx,[rip+0x786331]        # 2f0cf67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x117>
    0x2786c36: mov    rdi,rbx
    0x2786c39: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c3e: mov    rsi,QWORD PTR [rip+0x1381bf3]        # 3b08838 <GameCore::Cache::Lua::IGame::lGetGreatPeople(lua_State*)+0x13817f8>
    0x2786c45: lea    rdx,[rip+0x78632b]        # 2f0cf77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x127>
    0x2786c4c: mov    rdi,rbx
    0x2786c4f: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c54: mov    rsi,QWORD PTR [rip+0x139803d]        # 3b1ec98 <GameCore::Cache::Lua::IGame::lGetQuestsManager(lua_State*)+0x1397c28>
    0x2786c5b: lea    rdx,[rip+0x786324]        # 2f0cf86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x136>
    0x2786c62: mov    rdi,rbx
    0x2786c65: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c6a: mov    rsi,QWORD PTR [rip+0x1388fd7]        # 3b0fc48 <GameCore::Cache::Lua::IGame::lGetGossipManager(lua_State*)+0x1388ba8>
    0x2786c71: lea    rdx,[rip+0x78631f]        # 2f0cf97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x147>
    0x2786c78: mov    rdi,rbx
    0x2786c7b: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c80: mov    rsi,QWORD PTR [rip+0x139a9f1]        # 3b21678 <GameCore::Cache::Lua::IGame::lGetReligion(lua_State*)+0x139a5a8>
    0x2786c87: lea    rdx,[rip+0x783215]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x2786c8e: mov    rdi,rbx
    0x2786c91: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786c96: mov    rsi,QWORD PTR [rip+0x139a10b]        # 3b20da8 <GameCore::Cache::Lua::IGame::lGetGameDiplomacy(lua_State*)+0x1399ca8>
    0x2786c9d: lea    rdx,[rip+0x786304]        # 2f0cfa8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x158>
    0x2786ca4: mov    rdi,rbx
    0x2786ca7: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786cac: mov    rsi,QWORD PTR [rip+0x1399c1d]        # 3b208d0 <GameCore::Cache::Lua::IGame::lGetFalloutManager(lua_State*)+0x13997a0>
    0x2786cb3: lea    rdx,[rip+0x7862ff]        # 2f0cfb9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x169>
    0x2786cba: mov    rdi,rbx
    0x2786cbd: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786cc2: mov    rsi,QWORD PTR [rip+0x138c17f]        # 3b12e48 <GameCore::Cache::Lua::IGame::lGetNationalParks(lua_State*)+0x138bce8>
    0x2786cc9: lea    rdx,[rip+0x7862fb]        # 2f0cfcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x17b>
    0x2786cd0: mov    rdi,rbx
    0x2786cd3: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786cd8: mov    rsi,QWORD PTR [rip+0x13984d1]        # 3b1f1b0 <GameCore::Cache::Lua::IGame::lIsAllowStrategicCommands(lua_State*)+0x1396a00>
    0x2786cdf: lea    rdx,[rip+0x7862f6]        # 2f0cfdc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x18c>
    0x2786ce6: mov    rdi,rbx
    0x2786ce9: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786cee: mov    rsi,QWORD PTR [rip+0x138ddfb]        # 3b14af0 <GameCore::Cache::Lua::IGame::lIsAllowTacticalCommands(lua_State*)+0x138c330>
    0x2786cf5: lea    rdx,[rip+0x7862f9]        # 2f0cff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1a5>
    0x2786cfc: mov    rdi,rbx
    0x2786cff: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d04: mov    rsi,QWORD PTR [rip+0x1394c9d]        # 3b1b9a8 <GameCore::Cache::Lua::IGame::lGetPhaseName(lua_State*)+0x1394818>
    0x2786d0b: lea    rdx,[rip+0x7862fb]        # 2f0d00d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1bd>
    0x2786d12: mov    rdi,rbx
    0x2786d15: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d1a: mov    rsi,QWORD PTR [rip+0x139034f]        # 3b17070 <GameCore::Cache::Lua::IGame::lGetPhaseSound(lua_State*)+0x138feb0>
    0x2786d21: lea    rdx,[rip+0x7862f2]        # 2f0d01a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1ca>
    0x2786d28: mov    rdi,rbx
    0x2786d2b: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d30: mov    rsi,QWORD PTR [rip+0x1380201]        # 3b06f38 <GameCore::Cache::Lua::IGame::lGetCurrentTurnPhase(lua_State*)+0x137e768>
    0x2786d37: lea    rdx,[rip+0x7862ea]        # 2f0d028 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1d8>
    0x2786d3e: mov    rdi,rbx
    0x2786d41: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d46: mov    rsi,QWORD PTR [rip+0x137f0cb]        # 3b05e18 <GameCore::Cache::Lua::IGame::lGetCurrentTurnPhaseName(lua_State*)+0x137d638>
    0x2786d4d: lea    rdx,[rip+0x7862e8]        # 2f0d03c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1ec>
    0x2786d54: mov    rdi,rbx
    0x2786d57: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d5c: mov    rsi,QWORD PTR [rip+0x138f7cd]        # 3b16530 <GameCore::Cache::Lua::IGame::lGetCurrentTurnPhaseSound(lua_State*)+0x138dd40>
    0x2786d63: lea    rdx,[rip+0x7862ea]        # 2f0d054 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x204>
    0x2786d6a: mov    rdi,rbx
    0x2786d6d: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d72: mov    rsi,QWORD PTR [rip+0x13910df]        # 3b17e58 <GameCore::Cache::Lua::IGame::lGetCurrentTurnSegment(lua_State*)+0x138f658>
    0x2786d79: lea    rdx,[rip+0x7862ed]        # 2f0d06d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x21d>
    0x2786d80: mov    rdi,rbx
    0x2786d83: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d88: mov    rsi,QWORD PTR [rip+0x13848f9]        # 3b0b688 <GameCore::Cache::Lua::IGame::lGetCurrentTurnSegmentName(lua_State*)+0x1382e78>
    0x2786d8f: lea    rdx,[rip+0x7862ed]        # 2f0d083 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x233>
    0x2786d96: mov    rdi,rbx
    0x2786d99: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786d9e: mov    rsi,QWORD PTR [rip+0x1393543]        # 3b1a2e8 <GameCore::Cache::Lua::IGame::lGetPlayers(lua_State*)+0x13930f8>
    0x2786da5: lea    rdx,[rip+0x7862f1]        # 2f0d09d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x24d>
    0x2786dac: mov    rdi,rbx
    0x2786daf: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786db4: mov    rsi,QWORD PTR [rip+0x13828e5]        # 3b096a0 <GameCore::Cache::Lua::IGame::lGetUnits(lua_State*)+0x1382160>
    0x2786dbb: lea    rdx,[rip+0x7893f3]        # 2f101b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1f5>
    0x2786dc2: mov    rdi,rbx
    0x2786dc5: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786dca: mov    rsi,QWORD PTR [rip+0x1392677]        # 3b19448 <GameCore::Cache::Lua::IGame::lGetActivePlayerCount(lua_State*)+0x1391bd8>
    0x2786dd1: lea    rdx,[rip+0x7862d0]        # 2f0d0a8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x258>
    0x2786dd8: mov    rdi,rbx
    0x2786ddb: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786de0: mov    rsi,QWORD PTR [rip+0x13927a1]        # 3b19588 <GameCore::Cache::Lua::IGame::lGetGreatWorkType(lua_State*)+0x1391cf8>
    0x2786de7: lea    rdx,[rip+0x7862cf]        # 2f0d0bd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x26d>
    0x2786dee: mov    rdi,rbx
    0x2786df1: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786df6: mov    rsi,QWORD PTR [rip+0x138056b]        # 3b07368 <GameCore::Cache::Lua::IGame::lGetGreatWorkPlayer(lua_State*)+0x137fa68>
    0x2786dfd: lea    rdx,[rip+0x7862ca]        # 2f0d0ce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x27e>
    0x2786e04: mov    rdi,rbx
    0x2786e07: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e0c: mov    rsi,QWORD PTR [rip+0x138cb2d]        # 3b13940 <GameCore::Cache::Lua::IGame::lGetArtifactAtPlot(lua_State*)+0x138bfd0>
    0x2786e13: lea    rdx,[rip+0x7862c7]        # 2f0d0e1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x291>
    0x2786e1a: mov    rdi,rbx
    0x2786e1d: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e22: mov    rsi,QWORD PTR [rip+0x1392a17]        # 3b19840 <GameCore::Cache::Lua::IGame::lGetArtifactByIndex(lua_State*)+0x1391e90>
    0x2786e29: lea    rdx,[rip+0x7862c3]        # 2f0d0f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2a3>
    0x2786e30: mov    rdi,rbx
    0x2786e33: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e38: mov    rsi,QWORD PTR [rip+0x1383a79]        # 3b0a8b8 <GameCore::Cache::Lua::IGame::lIsVictoryEnabled(lua_State*)+0x1382ee8>
    0x2786e3f: lea    rdx,[rip+0x7862c0]        # 2f0d106 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2b6>
    0x2786e46: mov    rdi,rbx
    0x2786e49: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e4e: mov    rsi,QWORD PTR [rip+0x1389dbb]        # 3b10c10 <GameCore::Cache::Lua::IGame::lIsDefeatEnabled(lua_State*)+0x13891b0>
    0x2786e55: lea    rdx,[rip+0x7862bb]        # 2f0d117 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2c7>
    0x2786e5c: mov    rdi,rbx
    0x2786e5f: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e64: mov    rsi,QWORD PTR [rip+0x13974e5]        # 3b1e350 <GameCore::Cache::Lua::IGame::lGetDefeatRequirements(lua_State*)+0x1396860>
    0x2786e6b: lea    rdx,[rip+0x7862b5]        # 2f0d127 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2d7>
    0x2786e72: mov    rdi,rbx
    0x2786e75: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e7a: mov    rsi,QWORD PTR [rip+0x138a197]        # 3b11018 <GameCore::Cache::Lua::IGame::lGetVictoryRequirements(lua_State*)+0x1389448>
    0x2786e81: lea    rdx,[rip+0x7862b5]        # 2f0d13d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2ed>
    0x2786e88: mov    rdi,rbx
    0x2786e8b: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786e90: mov    rsi,QWORD PTR [rip+0x1399379]        # 3b20210 <GameCore::Cache::Lua::IGame::lGetVictoryProgressForTeam(lua_State*)+0x1398560>
    0x2786e97: lea    rdx,[rip+0x7862b6]        # 2f0d154 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x304>
    0x2786e9e: mov    rdi,rbx
    0x2786ea1: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786ea6: mov    rsi,QWORD PTR [rip+0x139641b]        # 3b1d2c8 <GameCore::Cache::Lua::IGame::lGetWinningTeam(lua_State*)+0x1395528>
    0x2786ead: lea    rdx,[rip+0x7862ba]        # 2f0d16e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x31e>
    0x2786eb4: mov    rdi,rbx
    0x2786eb7: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786ebc: mov    rsi,QWORD PTR [rip+0x138ef6d]        # 3b15e30 <GameCore::Cache::Lua::IGame::lGetGreatWorkTypeFromIndex(lua_State*)+0x138d610>
    0x2786ec3: lea    rdx,[rip+0x7836b9]        # 2f0a583 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x123>
    0x2786eca: mov    rdi,rbx
    0x2786ecd: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786ed2: mov    rsi,QWORD PTR [rip+0x138e42f]        # 3b15308 <GameCore::Cache::Lua::IGame::lGetGreatWorkDataFromIndex(lua_State*)+0x138d4e8>
    0x2786ed9: lea    rdx,[rip+0x78629d]        # 2f0d17d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x32d>
    0x2786ee0: mov    rdi,rbx
    0x2786ee3: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786ee8: mov    rsi,QWORD PTR [rip+0x13840a1]        # 3b0af90 <GameCore::Cache::Lua::IGame::lGetProperty(lua_State*)+0x1382f20>
    0x2786eef: lea    rdx,[rip+0x782f39]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2786ef6: mov    rdi,rbx
    0x2786ef9: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786efe: mov    rsi,QWORD PTR [rip+0x138bc8b]        # 3b12b90 <GameCore::Cache::Lua::IGame::lGetProperties(lua_State*)+0x138aa50>
    0x2786f05: lea    rdx,[rip+0x782f30]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x2786f0c: mov    rdi,rbx
    0x2786f0f: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f14: mov    rsi,QWORD PTR [rip+0x138a555]        # 3b11470 <GameCore::Cache::Lua::IGame::lGetUnitNamePrefix(lua_State*)+0x13892f0>
    0x2786f1b: lea    rdx,[rip+0x786275]        # 2f0d197 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x347>
    0x2786f22: mov    rdi,rbx
    0x2786f25: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f2a: mov    rsi,QWORD PTR [rip+0x13832b7]        # 3b0a1e8 <GameCore::Cache::Lua::IGame::lGetUnitNameSuffix(lua_State*)+0x1381fb8>
    0x2786f31: lea    rdx,[rip+0x786271]        # 2f0d1a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x359>
    0x2786f38: mov    rdi,rbx
    0x2786f3b: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f40: mov    rsi,QWORD PTR [rip+0x1384869]        # 3b0b7b0 <GameCore::Cache::Lua::IGame::lGenerateUnitName(lua_State*)+0x13834d0>
    0x2786f47: lea    rdx,[rip+0x78626d]        # 2f0d1bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x36b>
    0x2786f4e: mov    rdi,rbx
    0x2786f51: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f56: mov    rsi,QWORD PTR [rip+0x138d6cb]        # 3b14628 <GameCore::Cache::Lua::IGame::lGetTechs(lua_State*)+0x138c1c8>
    0x2786f5d: lea    rdx,[rip+0x7891b8]        # 2f1011c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x15c>
    0x2786f64: mov    rdi,rbx
    0x2786f67: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f6c: mov    rsi,QWORD PTR [rip+0x13816c5]        # 3b08638 <GameCore::Cache::Lua::IGame::lGetCulture(lua_State*)+0x13801a8>
    0x2786f73: lea    rdx,[rip+0x782f1d]        # 2f09e97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x187>
    0x2786f7a: mov    rdi,rbx
    0x2786f7d: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f82: mov    rsi,QWORD PTR [rip+0x1389637]        # 3b105c0 <GameCore::Cache::Lua::IGame::lGetHeroesManager(lua_State*)+0x1388100>
    0x2786f89: lea    rdx,[rip+0x78623c]        # 2f0d1cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x37c>
    0x2786f90: mov    rdi,rbx
    0x2786f93: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786f98: mov    rsi,QWORD PTR [rip+0x138a6c1]        # 3b11660 <GameCore::Cache::Lua::IGame::lGetEconomicManager(lua_State*)+0x1389170>
    0x2786f9f: lea    rdx,[rip+0x786237]        # 2f0d1dd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x38d>
    0x2786fa6: mov    rdi,rbx
    0x2786fa9: call   1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2786fae: mov    rsi,QWORD PTR [rip+0x138ef53]        # 3b15f08 <GameCore::Cache::Lua::IGame::lGetBarbarianManager(lua_State*)+0x138d9e8>
    0x2786fb5: lea    rdx,[rip+0x786234]        # 2f0d1f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3a0>
    0x2786fbc: mov    rdi,rbx
    0x2786fbf: pop    rbx
    0x2786fc0: jmp    1e67640 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2786b70";
}
// XP2 pending 0x2786ad0
GameCore::IntRange GameCore::Cache::Lua::IGame::GetRandNum(GameCore::IntRange iNum, const char * pszLog) {
    /* XP2 assembly
    0x2786ad0: push   rbx
    0x2786ad1: mov    ebx,edi
    0x2786ad3: lea    rdi,[rip+0x147bfe6]        # 3c02ac0 <GameCore::Cache::Lua::ms_Random>
    0x2786ada: call   1f9d700 <Math::RandomPCG32::Rand()@plt>
    0x2786adf: xor    edx,edx
    0x2786ae1: div    ebx
    0x2786ae3: mov    eax,edx
    0x2786ae5: pop    rbx
    0x2786ae6: ret
    */
    throw "TODO: reconstruct 0x2786ad0";
}
// XP2 pending 0x2788750
int32 GameCore::Cache::Lua::IGame::lGetCurrentGameTurn(lua_State * L) {
    /* XP2 assembly
    0x2788750: mov    rsi,QWORD PTR [rip+0x138b6b9]        # 3b13e10 <GameCore::Cache::Game::Instance::GetCurrentGameTurn() const+0x13ef640>
    0x2788757: xor    edx,edx
    0x2788759: jmp    1ea18e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788750";
}
// XP2 pending 0x2788760
int32 GameCore::Cache::Lua::IGame::lGetMaxGameTurns(lua_State * L) {
    /* XP2 assembly
    0x2788760: mov    rsi,QWORD PTR [rip+0x137e6b1]        # 3b06e18 <GameCore::Cache::Game::Instance::GetMaxGameTurns() const+0x137c0f8>
    0x2788767: xor    edx,edx
    0x2788769: jmp    1ea18e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788760";
}
// XP2 pending 0x2788770
int32 GameCore::Cache::Lua::IGame::lGetGameEndTurn(lua_State * L) {
    /* XP2 assembly
    0x2788770: mov    rsi,QWORD PTR [rip+0x138ee81]        # 3b175f8 <GameCore::Cache::Game::Instance::GetGameEndTurn() const+0x138c8c8>
    0x2788777: xor    edx,edx
    0x2788779: jmp    1ea18e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788770";
}
// XP2 pending 0x2788780
int32 GameCore::Cache::Lua::IGame::lGetLocalPlayer(lua_State * L) {
    /* XP2 assembly
    0x2788780: mov    rsi,QWORD PTR [rip+0x1380901]        # 3b09088 <GameCore::Cache::Game::Instance::GetLocalPlayer() const+0x13e6978>
    0x2788787: xor    edx,edx
    0x2788789: jmp    1e7ec30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788780";
}
// XP2 pending 0x2788790
int32 GameCore::Cache::Lua::IGame::lGetLocalObserver(lua_State * L) {
    /* XP2 assembly
    0x2788790: mov    rsi,QWORD PTR [rip+0x137da31]        # 3b061c8 <GameCore::Cache::Game::Instance::GetLocalObserver() const+0x13e3aa8>
    0x2788797: xor    edx,edx
    0x2788799: jmp    1e7ec30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788790";
}
// XP2 pending 0x27887a0
int32 GameCore::Cache::Lua::IGame::lObserverCanSeePlayer(lua_State * L) {
    /* XP2 assembly
    0x27887a0: mov    rsi,QWORD PTR [rip+0x138b2e1]        # 3b13a88 <GameCore::Cache::Game::Instance::ObserverCanSeePlayer(GameCore::PlayerTypes) const+0x13f1358>
    0x27887a7: xor    edx,edx
    0x27887a9: jmp    1e110a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27887a0";
}
// XP2 pending 0x2786fd0
int32 GameCore::Cache::Lua::IGame::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2786fd0: push   r14
    0x2786fd2: push   rbx
    0x2786fd3: push   rax
    0x2786fd4: mov    rbx,rdi
    0x2786fd7: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2786fdc: mov    r14,rsp
    0x2786fdf: mov    rdi,r14
    0x2786fe2: mov    rsi,rax
    0x2786fe5: call   1e46b60 <GameCore::Cache::Game::Instance::GetComponentID() const@plt>
    0x2786fea: mov    rdi,rbx
    0x2786fed: mov    rsi,r14
    0x2786ff0: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2786ff5: mov    eax,0x1
    0x2786ffa: add    rsp,0x8
    0x2786ffe: pop    rbx
    0x2786fff: pop    r14
    0x2787001: ret
    */
    throw "TODO: reconstruct 0x2786fd0";
}
// XP2 pending 0x2787010
int32 GameCore::Cache::Lua::IGame::lGetTradeManager(lua_State * L) {
    /* XP2 assembly
    0x2787010: push   rbx
    0x2787011: mov    rbx,rdi
    0x2787014: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787019: mov    rdi,rax
    0x278701c: call   1e5a850 <GameCore::Cache::Game::Instance::GetTradeManager() const@plt>
    0x2787021: mov    rdi,rbx
    0x2787024: mov    rsi,rax
    0x2787027: call   1e42c40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>::Push(lua_State*, GameCore::Cache::Trade::Manager*)@plt>
    0x278702c: mov    eax,0x1
    0x2787031: pop    rbx
    0x2787032: ret
    */
    throw "TODO: reconstruct 0x2787010";
}
// XP2 pending 0x2787040
int32 GameCore::Cache::Lua::IGame::lGetGreatPeople(lua_State * L) {
    /* XP2 assembly
    0x2787040: push   rbx
    0x2787041: mov    rbx,rdi
    0x2787044: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787049: mov    rdi,rax
    0x278704c: call   1efba30 <GameCore::Cache::Game::Instance::GetGreatPeople() const@plt>
    0x2787051: mov    rdi,rbx
    0x2787054: mov    rsi,rax
    0x2787057: call   1e285f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>::Push(lua_State*, GameCore::Cache::Game::GreatPeople*)@plt>
    0x278705c: mov    eax,0x1
    0x2787061: pop    rbx
    0x2787062: ret
    */
    throw "TODO: reconstruct 0x2787040";
}
// XP2 pending 0x2787070
int32 GameCore::Cache::Lua::IGame::lGetQuestsManager(lua_State * L) {
    /* XP2 assembly
    0x2787070: push   rbx
    0x2787071: mov    rbx,rdi
    0x2787074: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787079: mov    rdi,rax
    0x278707c: call   1e42430 <GameCore::Cache::Game::Instance::GetQuestsManager() const@plt>
    0x2787081: mov    rdi,rbx
    0x2787084: mov    rsi,rax
    0x2787087: call   1f41410 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>::Push(lua_State*, GameCore::Cache::Quests::Manager*)@plt>
    0x278708c: mov    eax,0x1
    0x2787091: pop    rbx
    0x2787092: ret
    */
    throw "TODO: reconstruct 0x2787070";
}
// XP2 pending 0x27870a0
int32 GameCore::Cache::Lua::IGame::lGetGossipManager(lua_State * L) {
    /* XP2 assembly
    0x27870a0: push   rbx
    0x27870a1: mov    rbx,rdi
    0x27870a4: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x27870a9: mov    rdi,rax
    0x27870ac: call   1ecbd00 <GameCore::Cache::Game::Instance::GetGossipManager() const@plt>
    0x27870b1: mov    rdi,rbx
    0x27870b4: mov    rsi,rax
    0x27870b7: call   1e55060 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>::Push(lua_State*, GameCore::Cache::Game::Gossip::Manager*)@plt>
    0x27870bc: mov    eax,0x1
    0x27870c1: pop    rbx
    0x27870c2: ret
    */
    throw "TODO: reconstruct 0x27870a0";
}
// XP2 pending 0x27870d0
int32 GameCore::Cache::Lua::IGame::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x27870d0: push   rbx
    0x27870d1: mov    rbx,rdi
    0x27870d4: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x27870d9: mov    rdi,rax
    0x27870dc: call   1ec2760 <GameCore::Cache::Game::Instance::GetReligion() const@plt>
    0x27870e1: mov    rdi,rbx
    0x27870e4: mov    rsi,rax
    0x27870e7: call   1f81de0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>::Push(lua_State*, GameCore::Cache::Game::Religion*)@plt>
    0x27870ec: mov    eax,0x1
    0x27870f1: pop    rbx
    0x27870f2: ret
    */
    throw "TODO: reconstruct 0x27870d0";
}
// XP2 pending 0x2787130
int32 GameCore::Cache::Lua::IGame::lGetFalloutManager(lua_State * L) {
    /* XP2 assembly
    0x2787130: push   rbx
    0x2787131: mov    rbx,rdi
    0x2787134: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787139: mov    rdi,rax
    0x278713c: call   1e46120 <GameCore::Cache::Game::Instance::GetFalloutManager() const@plt>
    0x2787141: mov    rdi,rbx
    0x2787144: mov    rsi,rax
    0x2787147: call   1f06090 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::Push(lua_State*, GameCore::Cache::Game::Fallout::Manager*)@plt>
    0x278714c: mov    eax,0x1
    0x2787151: pop    rbx
    0x2787152: ret
    */
    throw "TODO: reconstruct 0x2787130";
}
// XP2 pending 0x27884c0
int32 GameCore::Cache::Lua::IGame::lGetHeroesManager(lua_State * L) {
    /* XP2 assembly
    0x27884c0: push   rbx
    0x27884c1: mov    rbx,rdi
    0x27884c4: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x27884c9: mov    rdi,rax
    0x27884cc: call   1ef42c0 <GameCore::Cache::Game::Instance::GetHeroesManager() const@plt>
    0x27884d1: mov    rdi,rbx
    0x27884d4: mov    rsi,rax
    0x27884d7: call   1eb2cf0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>::Push(lua_State*, GameCore::Cache::Game::HeroesManager*)@plt>
    0x27884dc: mov    eax,0x1
    0x27884e1: pop    rbx
    0x27884e2: ret
    */
    throw "TODO: reconstruct 0x27884c0";
}
// XP2 pending 0x27884f0
int32 GameCore::Cache::Lua::IGame::lGetEconomicManager(lua_State * L) {
    /* XP2 assembly
    0x27884f0: push   rbx
    0x27884f1: mov    rbx,rdi
    0x27884f4: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x27884f9: mov    rdi,rax
    0x27884fc: call   1e089d0 <GameCore::Cache::Game::Instance::GetEconomicManager() const@plt>
    0x2788501: mov    rdi,rbx
    0x2788504: mov    rsi,rax
    0x2788507: call   1f9f850 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::Push(lua_State*, GameCore::Cache::Game::Economic::Manager*)@plt>
    0x278850c: mov    eax,0x1
    0x2788511: pop    rbx
    0x2788512: ret
    */
    throw "TODO: reconstruct 0x27884f0";
}
// XP2 pending 0x2787160
int32 GameCore::Cache::Lua::IGame::lGetNationalParks(lua_State * L) {
    /* XP2 assembly
    0x2787160: push   rbx
    0x2787161: mov    rbx,rdi
    0x2787164: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787169: mov    rdi,rax
    0x278716c: call   1ea3530 <GameCore::Cache::Game::Instance::GetNationalParks() const@plt>
    0x2787171: mov    rdi,rbx
    0x2787174: mov    rsi,rax
    0x2787177: call   1e84a70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>::Push(lua_State*, GameCore::Cache::Game::NationalParks*)@plt>
    0x278717c: mov    eax,0x1
    0x2787181: pop    rbx
    0x2787182: ret
    */
    throw "TODO: reconstruct 0x2787160";
}
// XP2 pending 0x2787100
int32 GameCore::Cache::Lua::IGame::lGetGameDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x2787100: push   rbx
    0x2787101: mov    rbx,rdi
    0x2787104: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787109: mov    rdi,rax
    0x278710c: call   1f39dc0 <GameCore::Cache::Game::Instance::GetGameDiplomacy() const@plt>
    0x2787111: mov    rdi,rbx
    0x2787114: mov    rsi,rax
    0x2787117: call   1f597c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::Push(lua_State*, GameCore::Cache::Game::DiplomaticRelations*)@plt>
    0x278711c: mov    eax,0x1
    0x2787121: pop    rbx
    0x2787122: ret
    */
    throw "TODO: reconstruct 0x2787100";
}
// XP2 pending 0x2788520
int32 GameCore::Cache::Lua::IGame::lGetBarbarianManager(lua_State * L) {
    /* XP2 assembly
    0x2788520: push   rbx
    0x2788521: mov    rbx,rdi
    0x2788524: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2788529: mov    rdi,rax
    0x278852c: call   1f75b60 <GameCore::Cache::Game::Instance::GetBarbarianManager() const@plt>
    0x2788531: mov    rdi,rbx
    0x2788534: mov    rsi,rax
    0x2788537: call   1f48c90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::Push(lua_State*, GameCore::Cache::Barbarian::Manager*)@plt>
    0x278853c: mov    eax,0x1
    0x2788541: pop    rbx
    0x2788542: ret
    */
    throw "TODO: reconstruct 0x2788520";
}
// XP2 pending 0x27887c0
int32 GameCore::Cache::Lua::IGame::lIsAllowTacticalCommands(lua_State * L) {
    /* XP2 assembly
    0x27887c0: mov    rsi,QWORD PTR [rip+0x1398989]        # 3b21150 <GameCore::Cache::Game::Instance::IsAllowTacticalCommands(GameCore::PlayerTypes)+0x13bd8a0>
    0x27887c7: xor    edx,edx
    0x27887c9: jmp    1faed10 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x27887c0";
}
// XP2 pending 0x27887b0
int32 GameCore::Cache::Lua::IGame::lIsAllowStrategicCommands(lua_State * L) {
    /* XP2 assembly
    0x27887b0: mov    rsi,QWORD PTR [rip+0x13883c1]        # 3b10b78 <GameCore::Cache::Game::Instance::IsAllowStrategicCommands(GameCore::PlayerTypes)+0x13ad2d8>
    0x27887b7: xor    edx,edx
    0x27887b9: jmp    1faed10 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x27887b0";
}
// XP2 pending 0x27887d0
int32 GameCore::Cache::Lua::IGame::lGetCurrentTurnPhase(lua_State * L) {
    /* XP2 assembly
    0x27887d0: mov    rsi,QWORD PTR [rip+0x138dfa1]        # 3b16778 <GameCore::Cache::Game::Instance::GetCurrentTurnPhase() const+0x13b2e88>
    0x27887d7: xor    edx,edx
    0x27887d9: jmp    1f380d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<GameCore::TurnPhaseTypes>(lua_State*, GameCore::TurnPhaseTypes (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27887d0";
}
// XP2 pending 0x27887e0
int32 GameCore::Cache::Lua::IGame::lGetCurrentTurnPhaseName(lua_State * L) {
    /* XP2 assembly
    0x27887e0: mov    rsi,QWORD PTR [rip+0x1395961]        # 3b1e148 <GameCore::Cache::Game::Instance::GetCurrentTurnPhaseName() const+0x13ba848>
    0x27887e7: xor    edx,edx
    0x27887e9: jmp    1f18ea0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27887e0";
}
// XP2 pending 0x27887f0
int32 GameCore::Cache::Lua::IGame::lGetCurrentTurnPhaseSound(lua_State * L) {
    /* XP2 assembly
    0x27887f0: mov    rsi,QWORD PTR [rip+0x1397079]        # 3b1f870 <GameCore::Cache::Game::Instance::GetCurrentTurnPhaseSound() const+0x13bbf60>
    0x27887f7: xor    edx,edx
    0x27887f9: jmp    1f18ea0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27887f0";
}
// XP2 pending 0x2788800
int32 GameCore::Cache::Lua::IGame::lGetCurrentTurnSegment(lua_State * L) {
    /* XP2 assembly
    0x2788800: mov    rsi,QWORD PTR [rip+0x138dc69]        # 3b16470 <GameCore::Cache::Game::Instance::GetCurrentTurnSegment() const+0x13b2b50>
    0x2788807: xor    edx,edx
    0x2788809: jmp    1e32620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<GameCore::TurnSegmentTypes>(lua_State*, GameCore::TurnSegmentTypes (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788800";
}
// XP2 pending 0x2788810
int32 GameCore::Cache::Lua::IGame::lGetCurrentTurnSegmentName(lua_State * L) {
    /* XP2 assembly
    0x2788810: mov    rsi,QWORD PTR [rip+0x13843c1]        # 3b0cbd8 <GameCore::Cache::Game::Instance::GetCurrentTurnSegmentName() const+0x13a92a8>
    0x2788817: xor    edx,edx
    0x2788819: jmp    1f18ea0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2788810";
}
// XP2 pending 0x2787190
int32 GameCore::Cache::Lua::IGame::lGetPhaseName(lua_State * L) {
    /* XP2 assembly
    0x2787190: push   rbx
    0x2787191: mov    rbx,rdi
    0x2787194: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787199: mov    rdi,rax
    0x278719c: call   1fb95d8 <GameCore::Cache::Game::Instance::GetCurrentTurnPhaseName() const@plt>
    0x27871a1: test   rax,rax
    0x27871a4: je     27871b8
    0x27871a6: mov    rdi,rbx
    0x27871a9: mov    rsi,rax
    0x27871ac: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27871b1: mov    eax,0x1
    0x27871b6: pop    rbx
    0x27871b7: ret
    0x27871b8: xor    eax,eax
    0x27871ba: pop    rbx
    0x27871bb: ret
    */
    throw "TODO: reconstruct 0x2787190";
}
// XP2 pending 0x27871c0
int32 GameCore::Cache::Lua::IGame::lGetPhaseSound(lua_State * L) {
    /* XP2 assembly
    0x27871c0: push   rbx
    0x27871c1: mov    rbx,rdi
    0x27871c4: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x27871c9: mov    rdi,rax
    0x27871cc: call   1fb9670 <GameCore::Cache::Game::Instance::GetCurrentTurnPhaseSound() const@plt>
    0x27871d1: test   rax,rax
    0x27871d4: je     27871e8
    0x27871d6: mov    rdi,rbx
    0x27871d9: mov    rsi,rax
    0x27871dc: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27871e1: mov    eax,0x1
    0x27871e6: pop    rbx
    0x27871e7: ret
    0x27871e8: xor    eax,eax
    0x27871ea: pop    rbx
    0x27871eb: ret
    */
    throw "TODO: reconstruct 0x27871c0";
}
// XP2 pending 0x27871f0
int32 GameCore::Cache::Lua::IGame::lGetPlayers(lua_State * L) {
    /* XP2 assembly
    0x27871f0: push   rbp
    0x27871f1: push   r15
    0x27871f3: push   r14
    0x27871f5: push   r13
    0x27871f7: push   r12
    0x27871f9: push   rbx
    0x27871fa: sub    rsp,0x18
    0x27871fe: mov    r13,rdi
    0x2787201: mov    esi,0x1
    0x2787206: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x278720b: test   eax,eax
    0x278720d: je     27873e8
    0x2787213: lea    rdx,[rip+0x6acfc7]        # 2e341e1 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x401>
    0x278721a: mov    esi,0x1
    0x278721f: mov    rdi,r13
    0x2787222: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2787227: mov    ebp,0xffffffff
    0x278722c: mov    esi,0xffffffff
    0x2787231: mov    rdi,r13
    0x2787234: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2787239: mov    r15d,0xffffffff
    0x278723f: test   eax,eax
    0x2787241: je     2787254
    0x2787243: mov    esi,0xffffffff
    0x2787248: mov    rdi,r13
    0x278724b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2787250: movzx  r15d,al
    0x2787254: lea    rdx,[rip+0x801a95]        # 2f88cf0 <GameSummaryRepository_CurrentVersion+0x1680>
    0x278725b: mov    esi,0x1
    0x2787260: mov    rdi,r13
    0x2787263: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2787268: mov    esi,0xffffffff
    0x278726d: mov    rdi,r13
    0x2787270: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2787275: test   eax,eax
    0x2787277: je     2787289
    0x2787279: mov    esi,0xffffffff
    0x278727e: mov    rdi,r13
    0x2787281: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2787286: movzx  ebp,al
    0x2787289: mov    DWORD PTR [rsp+0x4],ebp
    0x278728d: lea    rdx,[rip+0x7a8aaf]        # 2f2fd43 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x423>
    0x2787294: mov    esi,0x1
    0x2787299: mov    rdi,r13
    0x278729c: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27872a1: mov    r12d,0xffffffff
    0x27872a7: mov    esi,0xffffffff
    0x27872ac: mov    rdi,r13
    0x27872af: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27872b4: mov    ebp,0xffffffff
    0x27872b9: test   eax,eax
    0x27872bb: je     27872cd
    0x27872bd: mov    esi,0xffffffff
    0x27872c2: mov    rdi,r13
    0x27872c5: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27872ca: movzx  ebp,al
    0x27872cd: lea    rdx,[rip+0x785f30]        # 2f0d204 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3b4>
    0x27872d4: mov    esi,0x1
    0x27872d9: mov    rdi,r13
    0x27872dc: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x27872e1: mov    esi,0xffffffff
    0x27872e6: mov    rdi,r13
    0x27872e9: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27872ee: test   eax,eax
    0x27872f0: je     2787303
    0x27872f2: mov    esi,0xffffffff
    0x27872f7: mov    rdi,r13
    0x27872fa: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27872ff: movzx  r12d,al
    0x2787303: lea    rdx,[rip+0x7db4dd]        # 2f627e7 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x207>
    0x278730a: mov    esi,0x1
    0x278730f: mov    rdi,r13
    0x2787312: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2787317: mov    ebx,0xffffffff
    0x278731c: mov    esi,0xffffffff
    0x2787321: mov    rdi,r13
    0x2787324: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2787329: mov    r14d,0xffffffff
    0x278732f: test   eax,eax
    0x2787331: je     2787344
    0x2787333: mov    esi,0xffffffff
    0x2787338: mov    rdi,r13
    0x278733b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2787340: movzx  r14d,al
    0x2787344: lea    rdx,[rip+0x713513]        # 2e9a85e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x512e>
    0x278734b: mov    esi,0x1
    0x2787350: mov    rdi,r13
    0x2787353: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2787358: mov    esi,0xffffffff
    0x278735d: mov    rdi,r13
    0x2787360: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2787365: test   eax,eax
    0x2787367: je     2787379
    0x2787369: mov    esi,0xffffffff
    0x278736e: mov    rdi,r13
    0x2787371: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2787376: movzx  ebx,al
    0x2787379: mov    ecx,DWORD PTR [rsp+0x4]
    0x278737d: mov    eax,ecx
    0x278737f: and    eax,r15d
    0x2787382: cmp    eax,0xffffffff
    0x2787385: sete   al
    0x2787388: cmp    r15d,0x1
    0x278738c: sete   r15b
    0x2787390: or     r15b,al
    0x2787393: cmp    ecx,0x1
    0x2787396: sete   cl
    0x2787399: or     cl,al
    0x278739b: mov    BYTE PTR [rsp],cl
    0x278739e: mov    eax,r12d
    0x27873a1: and    eax,ebp
    0x27873a3: cmp    eax,0xffffffff
    0x27873a6: sete   al
    0x27873a9: cmp    ebp,0x1
    0x27873ac: sete   cl
    0x27873af: or     cl,al
    0x27873b1: mov    BYTE PTR [rsp+0x4],cl
    0x27873b5: cmp    r12d,0x1
    0x27873b9: sete   cl
    0x27873bc: or     cl,al
    0x27873be: mov    BYTE PTR [rsp+0x3],cl
    0x27873c2: mov    eax,ebx
    0x27873c4: and    eax,r14d
    0x27873c7: cmp    eax,0xffffffff
    0x27873ca: sete   al
    0x27873cd: cmp    r14d,0x1
    0x27873d1: sete   cl
    0x27873d4: or     cl,al
    0x27873d6: mov    BYTE PTR [rsp+0x2],cl
    0x27873da: cmp    ebx,0x1
    0x27873dd: sete   cl
    0x27873e0: or     cl,al
    0x27873e2: mov    BYTE PTR [rsp+0x1],cl
    0x27873e6: jmp    2787403
    0x27873e8: mov    BYTE PTR [rsp+0x1],0x1
    0x27873ed: mov    BYTE PTR [rsp+0x2],0x1
    0x27873f2: mov    BYTE PTR [rsp+0x3],0x1
    0x27873f7: mov    BYTE PTR [rsp+0x4],0x1
    0x27873fc: mov    BYTE PTR [rsp],0x1
    0x2787400: mov    r15b,0x1
    0x2787403: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787408: lea    rsi,[rip+0x769ef1]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x278740f: mov    rdi,r13
    0x2787412: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2787417: mov    rdi,r13
    0x278741a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278741f: mov    DWORD PTR [rsp+0xc],eax
    0x2787423: xor    esi,esi
    0x2787425: xor    edx,edx
    0x2787427: mov    rdi,r13
    0x278742a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278742f: mov    QWORD PTR [rsp+0x10],r13
    0x2787434: mov    rdi,r13
    0x2787437: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278743c: mov    DWORD PTR [rsp+0x8],eax
    0x2787440: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x2787445: mov    rdi,rax
    0x2787448: call   1ed4180 <GameCore::Cache::Player::Manager::GetWasEverAlive() const@plt>
    0x278744d: mov    rbx,rax
    0x2787450: mov    rdi,rbx
    0x2787453: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2787458: mov    rbp,rax
    0x278745b: mov    rdi,rbx
    0x278745e: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2787463: mov    r12,rax
    0x2787466: cmp    rbp,r12
    0x2787469: mov    bl,BYTE PTR [rsp]
    0x278746c: je     278751d
    0x2787472: mov    r13d,0x1
    0x2787478: nop    DWORD PTR [rax+rax*1+0x0]
    0x2787480: mov    r14,QWORD PTR [rbp+0x0]
    0x2787484: mov    rdi,r14
    0x2787487: call   1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    0x278748c: mov    ecx,r15d
    0x278748f: test   al,al
    0x2787491: jne    2787495
    0x2787493: mov    ecx,ebx
    0x2787495: cmp    cl,0x1
    0x2787498: jne    2787510
    0x278749a: mov    rdi,r14
    0x278749d: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x27874a2: movzx  ecx,BYTE PTR [rsp+0x4]
    0x27874a7: test   al,al
    0x27874a9: jne    27874b0
    0x27874ab: movzx  ecx,BYTE PTR [rsp+0x3]
    0x27874b0: cmp    cl,0x1
    0x27874b3: jne    2787510
    0x27874b5: mov    rdi,r14
    0x27874b8: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x27874bd: movzx  ecx,BYTE PTR [rsp+0x2]
    0x27874c2: test   al,al
    0x27874c4: jne    27874cb
    0x27874c6: movzx  ecx,BYTE PTR [rsp+0x1]
    0x27874cb: cmp    cl,0x1
    0x27874ce: jne    2787510
    0x27874d0: mov    rdi,r14
    0x27874d3: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27874d8: mov    rbx,QWORD PTR [rsp+0x10]
    0x27874dd: mov    rdi,rbx
    0x27874e0: mov    esi,DWORD PTR [rsp+0xc]
    0x27874e4: mov    edx,eax
    0x27874e6: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x27874eb: mov    rdi,rbx
    0x27874ee: movzx  ebx,BYTE PTR [rsp]
    0x27874f2: mov    esi,DWORD PTR [rsp+0x8]
    0x27874f6: mov    edx,r13d
    0x27874f9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27874fe: add    r13d,0x1
    0x2787502: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2787510: add    rbp,0x8
    0x2787514: cmp    r12,rbp
    0x2787517: jne    2787480
    0x278751d: mov    eax,0x1
    0x2787522: add    rsp,0x18
    0x2787526: pop    rbx
    0x2787527: pop    r12
    0x2787529: pop    r13
    0x278752b: pop    r14
    0x278752d: pop    r15
    0x278752f: pop    rbp
    0x2787530: ret
    */
    throw "TODO: reconstruct 0x27871f0";
}
// XP2 pending 0x2787540
int32 GameCore::Cache::Lua::IGame::lGetUnits(lua_State * L) {
    /* XP2 assembly
    0x2787540: push   rbp
    0x2787541: push   r15
    0x2787543: push   r14
    0x2787545: push   r13
    0x2787547: push   r12
    0x2787549: push   rbx
    0x278754a: sub    rsp,0x68
    0x278754e: mov    rbx,rdi
    0x2787551: mov    esi,0x1
    0x2787556: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x278755b: mov    r14b,0x1
    0x278755e: test   eax,eax
    0x2787560: je     278759b
    0x2787562: lea    rdx,[rip+0x785ca4]        # 2f0d20d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3bd>
    0x2787569: mov    esi,0x1
    0x278756e: mov    rdi,rbx
    0x2787571: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2787576: mov    esi,0xffffffff
    0x278757b: mov    rdi,rbx
    0x278757e: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2787583: test   eax,eax
    0x2787585: je     278759b
    0x2787587: mov    esi,0xffffffff
    0x278758c: mov    rdi,rbx
    0x278758f: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2787594: mov    r14d,eax
    0x2787597: xor    r14b,0x1
    0x278759b: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x27875a0: mov    rdi,rax
    0x27875a3: call   1e58ad0 <GameCore::Cache::Game::Instance::GetMap() const@plt>
    0x27875a8: mov    rbp,rax
    0x27875ab: mov    rdi,rbp
    0x27875ae: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x27875b3: mov    DWORD PTR [rsp+0x20],eax
    0x27875b7: mov    rdi,rbp
    0x27875ba: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x27875bf: mov    DWORD PTR [rsp+0x1c],eax
    0x27875c3: mov    rdi,rbp
    0x27875c6: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x27875cb: mov    BYTE PTR [rsp+0xa],al
    0x27875cf: mov    rdi,rbp
    0x27875d2: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27875d7: mov    BYTE PTR [rsp+0x9],al
    0x27875db: xor    esi,esi
    0x27875dd: xor    edx,edx
    0x27875df: mov    rdi,rbx
    0x27875e2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27875e7: mov    rdi,rbx
    0x27875ea: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27875ef: mov    r15d,eax
    0x27875f2: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27875f7: mov    rdi,rax
    0x27875fa: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27875ff: mov    rbp,rax
    0x2787602: mov    rdi,rbp
    0x2787605: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x278760a: mov    r12,rax
    0x278760d: mov    rdi,rbp
    0x2787610: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2787615: mov    QWORD PTR [rsp+0x38],rax
    0x278761a: cmp    r12,rax
    0x278761d: je     2787854
    0x2787623: mov    eax,r14d
    0x2787626: or     al,r14b
    0x2787629: mov    BYTE PTR [rsp+0xb],al
    0x278762d: mov    DWORD PTR [rsp+0xc],0x1
    0x2787635: mov    BYTE PTR [rsp+0x8],r14b
    0x278763a: mov    QWORD PTR [rsp+0x48],rbx
    0x278763f: mov    DWORD PTR [rsp+0x18],r15d
    0x2787644: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2787650: mov    QWORD PTR [rsp+0x40],r12
    0x2787655: mov    rdi,QWORD PTR [r12]
    0x2787659: mov    QWORD PTR [rsp+0x58],rdi
    0x278765e: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2787663: mov    rbp,rax
    0x2787666: mov    rdi,rbp
    0x2787669: call   1e00710 <GameCore::Cache::Player::Units::begin() const@plt>
    0x278766e: mov    QWORD PTR [rsp+0x10],rax
    0x2787673: mov    rdi,rbp
    0x2787676: lea    rbp,[rsp+0x10]
    0x278767b: call   1e4a0b0 <GameCore::Cache::Player::Units::end() const@plt>
    0x2787680: mov    QWORD PTR [rsp+0x30],rax
    0x2787685: jmp    2787698
    0x2787687: nop    WORD PTR [rax+rax*1+0x0]
    0x2787690: mov    rdi,rbp
    0x2787693: call   1f77590 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2787698: mov    rdi,rbp
    0x278769b: lea    rsi,[rsp+0x30]
    0x27876a0: call   1e65140 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator!=(ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27876a5: test   al,al
    0x27876a7: je     2787840
    0x27876ad: mov    rdi,rbp
    0x27876b0: call   1ed6ef0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::const_iterator::operator*()@plt>
    0x27876b5: mov    r12,rax
    0x27876b8: cmp    BYTE PTR [rsp+0xb],0x0
    0x27876bd: jne    27877b0
    0x27876c3: lea    r13,[rsp+0x60]
    0x27876c8: mov    rdi,r13
    0x27876cb: mov    rsi,r12
    0x27876ce: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27876d3: mov    rdi,r13
    0x27876d6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27876db: test   al,al
    0x27876dd: je     27877b0
    0x27876e3: mov    rdi,r13
    0x27876e6: mov    rsi,r12
    0x27876e9: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27876ee: mov    rdi,r13
    0x27876f1: call   1e4adb0 <GameCore::Cache::Lua::IGame::GetCityCenterAtPlot(GameCore::PlotCoord const&)@plt>
    0x27876f6: mov    QWORD PTR [rsp+0x50],rax
    0x27876fb: lea    rbp,[rsp+0x28]
    0x2787700: mov    rdi,rbp
    0x2787703: mov    rsi,r12
    0x2787706: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x278770b: movzx  r15d,BYTE PTR [rsp+0x9]
    0x2787711: mov    DWORD PTR [rsp],r15d
    0x2787715: movzx  r9d,BYTE PTR [rsp+0xa]
    0x278771b: mov    DWORD PTR [rsp+0x24],r9d
    0x2787720: mov    edx,0x1
    0x2787725: mov    rdi,r13
    0x2787728: mov    rsi,rbp
    0x278772b: mov    ebx,DWORD PTR [rsp+0x20]
    0x278772f: mov    ecx,ebx
    0x2787731: mov    ebp,DWORD PTR [rsp+0x1c]
    0x2787735: mov    r8d,ebp
    0x2787738: call   1e77e00 <GameCore::Cache::Map::GetAdjacentPlotCoord(GameCore::PlotCoord const&, GameCore::DirectionTypes, int, int, bool, bool)@plt>
    0x278773d: mov    rdi,r13
    0x2787740: call   1e4adb0 <GameCore::Cache::Lua::IGame::GetCityCenterAtPlot(GameCore::PlotCoord const&)@plt>
    0x2787745: mov    r14,rax
    0x2787748: lea    rdi,[rsp+0x28]
    0x278774d: mov    rsi,r12
    0x2787750: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x2787755: mov    DWORD PTR [rsp],r15d
    0x2787759: mov    r15d,DWORD PTR [rsp+0x18]
    0x278775e: mov    edx,0x4
    0x2787763: mov    rdi,r13
    0x2787766: lea    rsi,[rsp+0x28]
    0x278776b: mov    ecx,ebx
    0x278776d: mov    rbx,QWORD PTR [rsp+0x48]
    0x2787772: mov    r8d,ebp
    0x2787775: lea    rbp,[rsp+0x10]
    0x278777a: mov    r9d,DWORD PTR [rsp+0x24]
    0x278777f: call   1e77e00 <GameCore::Cache::Map::GetAdjacentPlotCoord(GameCore::PlotCoord const&, GameCore::DirectionTypes, int, int, bool, bool)@plt>
    0x2787784: mov    rdi,r13
    0x2787787: call   1e4adb0 <GameCore::Cache::Lua::IGame::GetCityCenterAtPlot(GameCore::PlotCoord const&)@plt>
    0x278778c: or     r14,QWORD PTR [rsp+0x50]
    0x2787791: or     r14,rax
    0x2787794: movzx  r14d,BYTE PTR [rsp+0x8]
    0x278779a: setne  al
    0x278779d: or     al,r14b
    0x27877a0: je     2787690
    0x27877a6: jmp    27877b9
    0x27877a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x27877b0: test   r14b,r14b
    0x27877b3: je     2787690
    0x27877b9: mov    esi,0x2
    0x27877be: xor    edx,edx
    0x27877c0: mov    rdi,rbx
    0x27877c3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27877c8: mov    rdi,rbx
    0x27877cb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27877d0: mov    ebp,eax
    0x27877d2: mov    rdi,QWORD PTR [rsp+0x58]
    0x27877d7: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27877dc: mov    rdi,rbx
    0x27877df: mov    esi,eax
    0x27877e1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27877e6: mov    edx,0x1
    0x27877eb: mov    rdi,rbx
    0x27877ee: mov    esi,ebp
    0x27877f0: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27877f5: mov    rdi,r12
    0x27877f8: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x27877fd: mov    rdi,rbx
    0x2787800: mov    esi,eax
    0x2787802: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787807: mov    edx,0x2
    0x278780c: mov    rdi,rbx
    0x278780f: mov    esi,ebp
    0x2787811: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2787816: mov    rdi,rbx
    0x2787819: mov    esi,r15d
    0x278781c: mov    ebp,DWORD PTR [rsp+0xc]
    0x2787820: mov    edx,ebp
    0x2787822: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2787827: add    ebp,0x1
    0x278782a: mov    DWORD PTR [rsp+0xc],ebp
    0x278782e: lea    rbp,[rsp+0x10]
    0x2787833: jmp    2787690
    0x2787838: nop    DWORD PTR [rax+rax*1+0x0]
    0x2787840: mov    r12,QWORD PTR [rsp+0x40]
    0x2787845: add    r12,0x8
    0x2787849: cmp    r12,QWORD PTR [rsp+0x38]
    0x278784e: jne    2787650
    0x2787854: mov    eax,0x1
    0x2787859: add    rsp,0x68
    0x278785d: pop    rbx
    0x278785e: pop    r12
    0x2787860: pop    r13
    0x2787862: pop    r14
    0x2787864: pop    r15
    0x2787866: pop    rbp
    0x2787867: ret
    */
    throw "TODO: reconstruct 0x2787540";
}
// XP2 pending 0x2787870
int32 GameCore::Cache::Lua::IGame::lGetActivePlayerCount(lua_State * L) {
    /* XP2 assembly
    0x2787870: push   rbx
    0x2787871: mov    rbx,rdi
    0x2787874: call   1f54b80 <GameCore::Player::Processor::GetActivePlayerCount()@plt>
    0x2787879: mov    rdi,rbx
    0x278787c: mov    esi,eax
    0x278787e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787883: mov    eax,0x1
    0x2787888: pop    rbx
    0x2787889: ret
    */
    throw "TODO: reconstruct 0x2787870";
}
// XP2 pending 0x2787890
int32 GameCore::Cache::Lua::IGame::lGetGreatWorkType(lua_State * L) {
    /* XP2 assembly
    0x2787890: push   rbp
    0x2787891: push   r15
    0x2787893: push   r14
    0x2787895: push   rbx
    0x2787896: push   rax
    0x2787897: mov    r14,rdi
    0x278789a: mov    esi,0x1
    0x278789f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27878a4: mov    ebp,eax
    0x27878a6: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27878ab: mov    r15,rax
    0x27878ae: mov    ebx,0xffffffff
    0x27878b3: test   ebp,ebp
    0x27878b5: js     27878df
    0x27878b7: mov    rdi,r15
    0x27878ba: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x27878bf: mov    rdi,rax
    0x27878c2: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x27878c7: cmp    ebp,eax
    0x27878c9: jge    27878df
    0x27878cb: mov    rdi,r15
    0x27878ce: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x27878d3: mov    rdi,rax
    0x27878d6: mov    esi,ebp
    0x27878d8: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x27878dd: mov    ebx,DWORD PTR [rax]
    0x27878df: mov    rdi,r14
    0x27878e2: mov    esi,ebx
    0x27878e4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27878e9: mov    eax,0x1
    0x27878ee: add    rsp,0x8
    0x27878f2: pop    rbx
    0x27878f3: pop    r14
    0x27878f5: pop    r15
    0x27878f7: pop    rbp
    0x27878f8: ret
    */
    throw "TODO: reconstruct 0x2787890";
}
// XP2 pending 0x2787900
int32 GameCore::Cache::Lua::IGame::lGetGreatWorkPlayer(lua_State * L) {
    /* XP2 assembly
    0x2787900: push   rbp
    0x2787901: push   r15
    0x2787903: push   r14
    0x2787905: push   rbx
    0x2787906: push   rax
    0x2787907: mov    r14,rdi
    0x278790a: mov    esi,0x1
    0x278790f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787914: mov    ebp,eax
    0x2787916: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x278791b: mov    r15,rax
    0x278791e: mov    ebx,0xffffffff
    0x2787923: test   ebp,ebp
    0x2787925: js     2787950
    0x2787927: mov    rdi,r15
    0x278792a: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x278792f: mov    rdi,rax
    0x2787932: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x2787937: cmp    ebp,eax
    0x2787939: jge    2787950
    0x278793b: mov    rdi,r15
    0x278793e: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2787943: mov    rdi,rax
    0x2787946: mov    esi,ebp
    0x2787948: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x278794d: mov    ebx,DWORD PTR [rax+0x4]
    0x2787950: mov    rdi,r14
    0x2787953: mov    esi,ebx
    0x2787955: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278795a: mov    eax,0x1
    0x278795f: add    rsp,0x8
    0x2787963: pop    rbx
    0x2787964: pop    r14
    0x2787966: pop    r15
    0x2787968: pop    rbp
    0x2787969: ret
    */
    throw "TODO: reconstruct 0x2787900";
}
// XP2 pending 0x2787970
int32 GameCore::Cache::Lua::IGame::lGetArtifactAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2787970: push   rbp
    0x2787971: push   rbx
    0x2787972: push   rax
    0x2787973: mov    rbx,rdi
    0x2787976: mov    esi,0x1
    0x278797b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787980: mov    ebp,eax
    0x2787982: call   1f66f30 <GameCore::Game::Archaeology::Get()@plt>
    0x2787987: mov    rdi,rax
    0x278798a: mov    esi,ebp
    0x278798c: call   1e44950 <GameCore::Game::Archaeology::GetObjectAtPlot(int) const@plt>
    0x2787991: mov    rdi,rbx
    0x2787994: mov    esi,eax
    0x2787996: add    rsp,0x8
    0x278799a: pop    rbx
    0x278799b: pop    rbp
    0x278799c: jmp    27885e0 <GameCore::Cache::Lua::PushArifactAtIndex(lua_State*, int)>
    */
    throw "TODO: reconstruct 0x2787970";
}
// XP2 pending 0x27879b0
int32 GameCore::Cache::Lua::IGame::lGetArtifactByIndex(lua_State * L) {
    /* XP2 assembly
    0x27879b0: push   rbx
    0x27879b1: mov    rbx,rdi
    0x27879b4: mov    esi,0x1
    0x27879b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27879be: mov    rdi,rbx
    0x27879c1: mov    esi,eax
    0x27879c3: pop    rbx
    0x27879c4: jmp    27885e0 <GameCore::Cache::Lua::PushArifactAtIndex(lua_State*, int)>
    */
    throw "TODO: reconstruct 0x27879b0";
}
// XP2 pending 0x27879d0
int32 GameCore::Cache::Lua::IGame::lIsVictoryEnabled(lua_State * L) {
    /* XP2 assembly
    0x27879d0: push   rbp
    0x27879d1: push   rbx
    0x27879d2: push   rax
    0x27879d3: mov    rbx,rdi
    0x27879d6: mov    esi,0x1
    0x27879db: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x27879e0: cmp    eax,0x4
    0x27879e3: je     27879fb
    0x27879e5: cmp    eax,0x3
    0x27879e8: jne    2787a14
    0x27879ea: mov    esi,0x1
    0x27879ef: mov    rdi,rbx
    0x27879f2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27879f7: mov    ebp,eax
    0x27879f9: jmp    2787a2a
    0x27879fb: mov    esi,0x1
    0x2787a00: mov    rdi,rbx
    0x2787a03: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2787a08: mov    rdi,rax
    0x2787a0b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2787a10: mov    ebp,eax
    0x2787a12: jmp    2787a2a
    0x2787a14: lea    rsi,[rip+0x7857fb]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2787a1b: xor    eax,eax
    0x2787a1d: mov    rdi,rbx
    0x2787a20: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2787a25: mov    ebp,0xffffffff
    0x2787a2a: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787a2f: mov    rdi,rax
    0x2787a32: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787a37: mov    rdi,rax
    0x2787a3a: mov    esi,ebp
    0x2787a3c: call   1e004d0 <GameCore::Cache::Game::VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes) const@plt>
    0x2787a41: movzx  esi,al
    0x2787a44: mov    rdi,rbx
    0x2787a47: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2787a4c: mov    eax,0x1
    0x2787a51: add    rsp,0x8
    0x2787a55: pop    rbx
    0x2787a56: pop    rbp
    0x2787a57: ret
    */
    throw "TODO: reconstruct 0x27879d0";
}
// XP2 pending 0x2787a60
int32 GameCore::Cache::Lua::IGame::lIsDefeatEnabled(lua_State * L) {
    /* XP2 assembly
    0x2787a60: push   rbp
    0x2787a61: push   rbx
    0x2787a62: push   rax
    0x2787a63: mov    rbx,rdi
    0x2787a66: mov    esi,0x1
    0x2787a6b: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2787a70: cmp    eax,0x4
    0x2787a73: je     2787a8b
    0x2787a75: cmp    eax,0x3
    0x2787a78: jne    2787aa4
    0x2787a7a: mov    esi,0x1
    0x2787a7f: mov    rdi,rbx
    0x2787a82: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787a87: mov    ebp,eax
    0x2787a89: jmp    2787aba
    0x2787a8b: mov    esi,0x1
    0x2787a90: mov    rdi,rbx
    0x2787a93: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2787a98: mov    rdi,rax
    0x2787a9b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2787aa0: mov    ebp,eax
    0x2787aa2: jmp    2787aba
    0x2787aa4: lea    rsi,[rip+0x78576b]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2787aab: xor    eax,eax
    0x2787aad: mov    rdi,rbx
    0x2787ab0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2787ab5: mov    ebp,0xffffffff
    0x2787aba: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787abf: mov    rdi,rax
    0x2787ac2: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787ac7: mov    rdi,rax
    0x2787aca: mov    esi,ebp
    0x2787acc: call   1e2fef0 <GameCore::Cache::Game::VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes) const@plt>
    0x2787ad1: movzx  esi,al
    0x2787ad4: mov    rdi,rbx
    0x2787ad7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2787adc: mov    eax,0x1
    0x2787ae1: add    rsp,0x8
    0x2787ae5: pop    rbx
    0x2787ae6: pop    rbp
    0x2787ae7: ret
    */
    throw "TODO: reconstruct 0x2787a60";
}
// XP2 pending 0x2787af0
int32 GameCore::Cache::Lua::IGame::lGetDefeatRequirements(lua_State * L) {
    /* XP2 assembly
    0x2787af0: push   rbp
    0x2787af1: push   r14
    0x2787af3: push   rbx
    0x2787af4: sub    rsp,0x10
    0x2787af8: mov    rbx,rdi
    0x2787afb: mov    esi,0x1
    0x2787b00: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2787b05: mov    r14d,eax
    0x2787b08: mov    esi,0x2
    0x2787b0d: mov    rdi,rbx
    0x2787b10: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2787b15: cmp    eax,0x4
    0x2787b18: je     2787b30
    0x2787b1a: cmp    eax,0x3
    0x2787b1d: jne    2787b49
    0x2787b1f: mov    esi,0x2
    0x2787b24: mov    rdi,rbx
    0x2787b27: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787b2c: mov    ebp,eax
    0x2787b2e: jmp    2787b5f
    0x2787b30: mov    esi,0x2
    0x2787b35: mov    rdi,rbx
    0x2787b38: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2787b3d: mov    rdi,rax
    0x2787b40: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2787b45: mov    ebp,eax
    0x2787b47: jmp    2787b5f
    0x2787b49: lea    rsi,[rip+0x7856c6]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2787b50: xor    eax,eax
    0x2787b52: mov    rdi,rbx
    0x2787b55: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2787b5a: mov    ebp,0xffffffff
    0x2787b5f: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787b64: mov    rdi,rax
    0x2787b67: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787b6c: mov    rdi,rsp
    0x2787b6f: mov    rsi,rax
    0x2787b72: mov    edx,ebp
    0x2787b74: mov    ecx,r14d
    0x2787b77: call   1eb7c60 <GameCore::Cache::Game::VictoryManager::GetDefeatRequirements(GameCore::DefeatTypes, GameCore::PlayerTypes) const@plt>
    0x2787b7c: mov    rdi,QWORD PTR [rsp]
    0x2787b80: test   rdi,rdi
    0x2787b83: je     2787b8f
    0x2787b85: mov    rax,QWORD PTR [rdi]
    0x2787b88: call   QWORD PTR [rax+0x28]
    0x2787b8b: mov    esi,eax
    0x2787b8d: jmp    2787b94
    0x2787b8f: mov    esi,0xffffffff
    0x2787b94: mov    rdi,rbx
    0x2787b97: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787b9c: mov    rdi,rsp
    0x2787b9f: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2787ba4: mov    eax,0x1
    0x2787ba9: add    rsp,0x10
    0x2787bad: pop    rbx
    0x2787bae: pop    r14
    0x2787bb0: pop    rbp
    0x2787bb1: ret
    0x2787bb2: mov    rbx,rax
    0x2787bb5: mov    rdi,rsp
    0x2787bb8: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2787bbd: mov    rdi,rbx
    0x2787bc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2787af0";
}
// XP2 pending 0x2787bd0
int32 GameCore::Cache::Lua::IGame::lGetVictoryRequirements(lua_State * L) {
    /* XP2 assembly
    0x2787bd0: push   rbp
    0x2787bd1: push   r14
    0x2787bd3: push   rbx
    0x2787bd4: sub    rsp,0x10
    0x2787bd8: mov    rbx,rdi
    0x2787bdb: mov    esi,0x1
    0x2787be0: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2787be5: mov    r14d,eax
    0x2787be8: mov    esi,0x2
    0x2787bed: mov    rdi,rbx
    0x2787bf0: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2787bf5: cmp    eax,0x4
    0x2787bf8: je     2787c10
    0x2787bfa: cmp    eax,0x3
    0x2787bfd: jne    2787c29
    0x2787bff: mov    esi,0x2
    0x2787c04: mov    rdi,rbx
    0x2787c07: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787c0c: mov    ebp,eax
    0x2787c0e: jmp    2787c3f
    0x2787c10: mov    esi,0x2
    0x2787c15: mov    rdi,rbx
    0x2787c18: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2787c1d: mov    rdi,rax
    0x2787c20: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2787c25: mov    ebp,eax
    0x2787c27: jmp    2787c3f
    0x2787c29: lea    rsi,[rip+0x7855e6]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2787c30: xor    eax,eax
    0x2787c32: mov    rdi,rbx
    0x2787c35: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2787c3a: mov    ebp,0xffffffff
    0x2787c3f: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787c44: mov    rdi,rax
    0x2787c47: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787c4c: mov    rdi,rsp
    0x2787c4f: mov    rsi,rax
    0x2787c52: mov    edx,ebp
    0x2787c54: mov    ecx,r14d
    0x2787c57: call   1f84820 <GameCore::Cache::Game::VictoryManager::GetVictoryRequirements(GameCore::VictoryTypes, GameCore::TeamTypes) const@plt>
    0x2787c5c: mov    rdi,QWORD PTR [rsp]
    0x2787c60: test   rdi,rdi
    0x2787c63: je     2787c6f
    0x2787c65: mov    rax,QWORD PTR [rdi]
    0x2787c68: call   QWORD PTR [rax+0x28]
    0x2787c6b: mov    esi,eax
    0x2787c6d: jmp    2787c74
    0x2787c6f: mov    esi,0xffffffff
    0x2787c74: mov    rdi,rbx
    0x2787c77: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787c7c: mov    rdi,rsp
    0x2787c7f: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2787c84: mov    eax,0x1
    0x2787c89: add    rsp,0x10
    0x2787c8d: pop    rbx
    0x2787c8e: pop    r14
    0x2787c90: pop    rbp
    0x2787c91: ret
    0x2787c92: mov    rbx,rax
    0x2787c95: mov    rdi,rsp
    0x2787c98: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2787c9d: mov    rdi,rbx
    0x2787ca0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2787bd0";
}
// XP2 pending 0x2787cb0
int32 GameCore::Cache::Lua::IGame::lGetVictoryProgressForTeam(lua_State * L) {
    /* XP2 assembly
    0x2787cb0: push   rbp
    0x2787cb1: push   r14
    0x2787cb3: push   rbx
    0x2787cb4: sub    rsp,0x10
    0x2787cb8: mov    rbx,rdi
    0x2787cbb: mov    esi,0x1
    0x2787cc0: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2787cc5: mov    esi,0x1
    0x2787cca: mov    rdi,rbx
    0x2787ccd: test   eax,eax
    0x2787ccf: je     2787cdb
    0x2787cd1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787cd6: mov    r14d,eax
    0x2787cd9: jmp    2787d15
    0x2787cdb: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2787ce0: test   eax,eax
    0x2787ce2: je     2787cfe
    0x2787ce4: mov    esi,0x1
    0x2787ce9: mov    rdi,rbx
    0x2787cec: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2787cf1: mov    rdi,rax
    0x2787cf4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2787cf9: mov    r14d,eax
    0x2787cfc: jmp    2787d15
    0x2787cfe: lea    rsi,[rip+0x785511]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2787d05: xor    eax,eax
    0x2787d07: mov    rdi,rbx
    0x2787d0a: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2787d0f: mov    r14d,0xffffffff
    0x2787d15: mov    esi,0x2
    0x2787d1a: mov    rdi,rbx
    0x2787d1d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2787d22: mov    ebp,eax
    0x2787d24: mov    DWORD PTR [rsp+0xc],0x0
    0x2787d2c: mov    DWORD PTR [rsp+0x8],0x0
    0x2787d34: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787d39: mov    rdi,rax
    0x2787d3c: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787d41: lea    rcx,[rsp+0xc]
    0x2787d46: lea    r8,[rsp+0x8]
    0x2787d4b: mov    rdi,rax
    0x2787d4e: mov    esi,ebp
    0x2787d50: mov    edx,r14d
    0x2787d53: call   1f0f8e0 <GameCore::Cache::Game::VictoryManager::GetVictoryProgress(GameCore::TeamTypes, GameCore::VictoryTypes, int&, int&) const@plt>
    0x2787d58: mov    ecx,eax
    0x2787d5a: xor    eax,eax
    0x2787d5c: test   cl,cl
    0x2787d5e: je     2787d8c
    0x2787d60: mov    eax,DWORD PTR [rsp+0x8]
    0x2787d64: test   eax,eax
    0x2787d66: je     2787d7c
    0x2787d68: cvtsi2ss xmm0,DWORD PTR [rsp+0xc]
    0x2787d6e: cvtsi2ss xmm1,eax
    0x2787d72: divss  xmm0,xmm1
    0x2787d76: cvtss2sd xmm0,xmm0
    0x2787d7a: jmp    2787d7f
    0x2787d7c: xorps  xmm0,xmm0
    0x2787d7f: mov    rdi,rbx
    0x2787d82: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2787d87: mov    eax,0x1
    0x2787d8c: add    rsp,0x10
    0x2787d90: pop    rbx
    0x2787d91: pop    r14
    0x2787d93: pop    rbp
    0x2787d94: ret
    */
    throw "TODO: reconstruct 0x2787cb0";
}
// XP2 pending 0x2787da0
int32 GameCore::Cache::Lua::IGame::lGetWinningTeam(lua_State * L) {
    /* XP2 assembly
    0x2787da0: push   rbp
    0x2787da1: push   r14
    0x2787da3: push   rbx
    0x2787da4: mov    rbx,rdi
    0x2787da7: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787dac: mov    rdi,rax
    0x2787daf: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787db4: mov    rdi,rax
    0x2787db7: call   1f8f7c0 <GameCore::Cache::Game::VictoryManager::GetWinningTeam() const@plt>
    0x2787dbc: mov    ebp,eax
    0x2787dbe: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2787dc3: mov    rdi,rax
    0x2787dc6: call   1e4edb0 <GameCore::Cache::Game::Instance::GetVictoryManager() const@plt>
    0x2787dcb: mov    rdi,rax
    0x2787dce: call   1f08b00 <GameCore::Cache::Game::VictoryManager::GetWinningVictoryType() const@plt>
    0x2787dd3: mov    r14d,eax
    0x2787dd6: cmp    ebp,0xffffffff
    0x2787dd9: je     2787e16
    0x2787ddb: mov    rax,QWORD PTR [rbx+0x48]
    0x2787ddf: add    rax,0x20
    0x2787de3: cmp    rax,QWORD PTR [rbx+0x58]
    0x2787de7: jbe    2787dfa
    0x2787de9: lea    rdi,[rbx+0x18]
    0x2787ded: mov    edx,0x2
    0x2787df2: mov    rsi,rbx
    0x2787df5: call   1f90610 <hks::CallStack::growApiStack(lua_State*, int)@plt>
    0x2787dfa: mov    rdi,rbx
    0x2787dfd: mov    esi,ebp
    0x2787dff: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787e04: mov    rdi,rbx
    0x2787e07: mov    esi,r14d
    0x2787e0a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787e0f: mov    eax,0x2
    0x2787e14: jmp    2787e18
    0x2787e16: xor    eax,eax
    0x2787e18: pop    rbx
    0x2787e19: pop    r14
    0x2787e1b: pop    rbp
    0x2787e1c: ret
    */
    throw "TODO: reconstruct 0x2787da0";
}
// XP2 pending 0x2788820
int32 GameCore::Cache::Lua::IGame::lGetGreatWorkTypeFromIndex(lua_State * L) {
    /* XP2 assembly
    0x2788820: mov    rsi,QWORD PTR [rip+0x137e9f9]        # 3b07220 <GameCore::Cache::Game::Instance::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex) const+0x13a3960>
    0x2788827: xor    edx,edx
    0x2788829: jmp    1e0ccd0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkTypes (GameCore::Cache::Game::Instance::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    throw "TODO: reconstruct 0x2788820";
}
// XP2 pending 0x2787e20
int32 GameCore::Cache::Lua::IGame::lGetGreatWorkDataFromIndex(lua_State * L) {
    /* XP2 assembly
    0x2787e20: push   rbp
    0x2787e21: push   r15
    0x2787e23: push   r14
    0x2787e25: push   r12
    0x2787e27: push   rbx
    0x2787e28: sub    rsp,0x90
    0x2787e2f: mov    r14,rdi
    0x2787e32: mov    esi,0x1
    0x2787e37: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2787e3c: mov    ebx,eax
    0x2787e3e: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2787e43: mov    rdi,rax
    0x2787e46: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2787e4b: mov    rdi,rax
    0x2787e4e: mov    esi,ebx
    0x2787e50: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2787e55: mov    rbx,rax
    0x2787e58: xor    esi,esi
    0x2787e5a: mov    edx,0x3
    0x2787e5f: mov    rdi,r14
    0x2787e62: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2787e67: mov    esi,DWORD PTR [rbx+0x8]
    0x2787e6a: mov    rdi,r14
    0x2787e6d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787e72: lea    rdx,[rip+0x7853d0]        # 2f0d249 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3f9>
    0x2787e79: mov    esi,0xfffffffe
    0x2787e7e: mov    rdi,r14
    0x2787e81: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2787e86: mov    esi,DWORD PTR [rbx]
    0x2787e88: mov    rdi,r14
    0x2787e8b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2787e90: lea    rdx,[rip+0x785229]        # 2f0d0c0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x270>
    0x2787e97: mov    esi,0xfffffffe
    0x2787e9c: mov    rdi,r14
    0x2787e9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2787ea4: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2787ea9: mov    esi,DWORD PTR [rbx]
    0x2787eab: mov    rdi,rax
    0x2787eae: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2787eb3: mov    rdi,rax
    0x2787eb6: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2787ebb: mov    rdi,rax
    0x2787ebe: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x2787ec3: mov    rcx,QWORD PTR [rip+0x13881e6]        # 3b100b0 <GameCore::GREATWORKOBJECT_ARTIFACT-0xf5430>
    0x2787eca: cmp    eax,DWORD PTR [rcx]
    0x2787ecc: je     2787ff5
    0x2787ed2: mov    rcx,QWORD PTR [rip+0x137e2b7]        # 3b06190 <GameCore::GREATWORKOBJECT_HERO-0xff360>
    0x2787ed9: cmp    eax,DWORD PTR [rcx]
    0x2787edb: je     2787ff5
    0x2787ee1: mov    rcx,QWORD PTR [rip+0x1384498]        # 3b0c380 <GameCore::GREATWORKOBJECT_PRODUCT-0xf9174>
    0x2787ee8: cmp    eax,DWORD PTR [rcx]
    0x2787eea: jne    2788007
    0x2787ef0: mov    ebp,DWORD PTR [rbx]
    0x2787ef2: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2787ef7: mov    rdi,rax
    0x2787efa: mov    esi,ebp
    0x2787efc: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2787f01: mov    r15,rax
    0x2787f04: test   r15,r15
    0x2787f07: je     278801e
    0x2787f0d: call   1e954d0 <GameCore::Definitions::GetGreatWork_ImprovementTypeDefinitions()@plt>
    0x2787f12: mov    rbp,rax
    0x2787f15: mov    rdi,r15
    0x2787f18: call   1e7ebe0 <GameCore::Definition::GreatWork::GetTypeHash() const@plt>
    0x2787f1d: mov    rdi,rbp
    0x2787f20: mov    esi,eax
    0x2787f22: call   1ef0170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork_ImprovementType>::Find(unsigned int) const@plt>
    0x2787f27: mov    r15,rax
    0x2787f2a: test   r15,r15
    0x2787f2d: je     278801e
    0x2787f33: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2787f38: mov    rbp,rax
    0x2787f3b: mov    rdi,r15
    0x2787f3e: call   1e71ea0 <GameCore::Definition::GreatWork_ImprovementType::GetResourceTypeHash() const@plt>
    0x2787f43: mov    rdi,rbp
    0x2787f46: mov    esi,eax
    0x2787f48: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2787f4d: mov    r15,rax
    0x2787f50: test   r15,r15
    0x2787f53: je     278801e
    0x2787f59: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x2787f5e: mov    rbp,rax
    0x2787f61: mov    ebx,DWORD PTR [rbx+0x4]
    0x2787f64: mov    rdi,r15
    0x2787f67: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x2787f6c: lea    r12,[rsp+0x8]
    0x2787f71: mov    rdi,r12
    0x2787f74: mov    rsi,rbp
    0x2787f77: mov    edx,ebx
    0x2787f79: mov    ecx,eax
    0x2787f7b: call   1e8b880 <GameCore::Game::Economic::Manager::GetCorporationName(GameCore::PlayerTypes, GameCore::ResourceTypes) const@plt>
    0x2787f80: mov    rdi,r12
    0x2787f83: call   1f04d00 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::GetLength() const@plt>
    0x2787f88: test   rax,rax
    0x2787f8b: jne    2787fd4
    0x2787f8d: lea    rsi,[rip+0x7852c1]        # 2f0d255 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x405>
    0x2787f94: lea    rdi,[rsp+0x10]
    0x2787f99: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2787f9e: mov    rdi,r15
    0x2787fa1: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2787fa6: lea    rdi,[rsp+0x10]
    0x2787fab: mov    rsi,rax
    0x2787fae: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2787fb3: lea    rdi,[rsp+0x10]
    0x2787fb8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2787fbd: lea    rdi,[rsp+0x8]
    0x2787fc2: mov    rsi,rax
    0x2787fc5: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x2787fca: lea    rdi,[rsp+0x10]
    0x2787fcf: call   1e2f960 <Localization::String::~String()@plt>
    0x2787fd4: lea    rdi,[rsp+0x8]
    0x2787fd9: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2787fde: mov    rdi,r14
    0x2787fe1: mov    rsi,rax
    0x2787fe4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2787fe9: lea    rdi,[rsp+0x8]
    0x2787fee: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2787ff3: jmp    278801e
    0x2787ff5: mov    edi,DWORD PTR [rbx+0x4]
    0x2787ff8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2787ffd: mov    rdi,rax
    0x2788000: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x2788005: jmp    2788013
    0x2788007: add    rbx,0x10
    0x278800b: mov    rdi,rbx
    0x278800e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2788013: mov    rdi,r14
    0x2788016: mov    rsi,rax
    0x2788019: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278801e: lea    rdx,[rip+0x785256]        # 2f0d27b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x42b>
    0x2788025: mov    esi,0xfffffffe
    0x278802a: mov    rdi,r14
    0x278802d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2788032: mov    eax,0x1
    0x2788037: add    rsp,0x90
    0x278803e: pop    rbx
    0x278803f: pop    r12
    0x2788041: pop    r14
    0x2788043: pop    r15
    0x2788045: pop    rbp
    0x2788046: ret
    0x2788047: jmp    2788058
    0x2788049: mov    rbx,rax
    0x278804c: lea    rdi,[rsp+0x10]
    0x2788051: call   1e2f960 <Localization::String::~String()@plt>
    0x2788056: jmp    278805b
    0x2788058: mov    rbx,rax
    0x278805b: lea    rdi,[rsp+0x8]
    0x2788060: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2788065: mov    rdi,rbx
    0x2788068: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2787e20";
}
// XP2 pending 0x2788070
int32 GameCore::Cache::Lua::IGame::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2788070: push   rbp
    0x2788071: push   r15
    0x2788073: push   r14
    0x2788075: push   rbx
    0x2788076: push   rax
    0x2788077: mov    rbx,rdi
    0x278807a: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278807f: mov    rdi,rax
    0x2788082: call   1ea2b40 <GameCore::Cache::Game::Instance::GetProperties() const@plt>
    0x2788087: mov    r15,rax
    0x278808a: mov    rdi,rbx
    0x278808d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2788092: xor    r14d,r14d
    0x2788095: test   eax,eax
    0x2788097: jle    27880f0
    0x2788099: xor    ecx,ecx
    0x278809b: cmp    eax,0x1
    0x278809e: sete   cl
    0x27880a1: mov    ebp,0x2
    0x27880a6: sub    ebp,ecx
    0x27880a8: mov    rdi,rbx
    0x27880ab: mov    esi,ebp
    0x27880ad: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27880b2: mov    rdi,rbx
    0x27880b5: test   eax,eax
    0x27880b7: je     27880fe
    0x27880b9: mov    esi,ebp
    0x27880bb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27880c0: mov    esi,eax
    0x27880c2: mov    rax,QWORD PTR [r15]
    0x27880c5: mov    rdi,r15
    0x27880c8: call   QWORD PTR [rax+0x60]
    0x27880cb: mov    rbp,rax
    0x27880ce: test   rbp,rbp
    0x27880d1: je     27880f0
    0x27880d3: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27880d8: mov    rcx,QWORD PTR [rax]
    0x27880db: mov    rdi,rax
    0x27880de: mov    rsi,rbx
    0x27880e1: mov    rdx,rbp
    0x27880e4: call   QWORD PTR [rcx+0xa0]
    0x27880ea: mov    r14d,0x1
    0x27880f0: mov    eax,r14d
    0x27880f3: add    rsp,0x8
    0x27880f7: pop    rbx
    0x27880f8: pop    r14
    0x27880fa: pop    r15
    0x27880fc: pop    rbp
    0x27880fd: ret
    0x27880fe: mov    esi,ebp
    0x2788100: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2788105: test   eax,eax
    0x2788107: je     2788133
    0x2788109: mov    rdi,rbx
    0x278810c: mov    esi,ebp
    0x278810e: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2788113: mov    rbp,rax
    0x2788116: cmp    BYTE PTR [rbp+0x0],0x0
    0x278811a: je     2788137
    0x278811c: mov    rax,QWORD PTR [r15]
    0x278811f: mov    rdi,r15
    0x2788122: call   QWORD PTR [rax+0x28]
    0x2788125: mov    rcx,QWORD PTR [rax]
    0x2788128: mov    rdi,rax
    0x278812b: mov    rsi,rbp
    0x278812e: call   QWORD PTR [rcx+0x10]
    0x2788131: jmp    27880c0
    0x2788133: xor    esi,esi
    0x2788135: jmp    27880c2
    0x2788137: xor    r14d,r14d
    0x278813a: jmp    27880f0
    */
    throw "TODO: reconstruct 0x2788070";
}
// XP2 pending 0x2788140
int32 GameCore::Cache::Lua::IGame::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x2788140: push   r15
    0x2788142: push   r14
    0x2788144: push   rbx
    0x2788145: mov    r14,rdi
    0x2788148: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x278814d: mov    rdi,rax
    0x2788150: call   1ea2b40 <GameCore::Cache::Game::Instance::GetProperties() const@plt>
    0x2788155: mov    r15,rax
    0x2788158: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x278815d: mov    rbx,QWORD PTR [rax]
    0x2788160: mov    ecx,0x1
    0x2788165: mov    rdi,rax
    0x2788168: mov    rsi,r14
    0x278816b: mov    rdx,r15
    0x278816e: call   QWORD PTR [rbx+0xa8]
    0x2788174: mov    eax,0x1
    0x2788179: pop    rbx
    0x278817a: pop    r14
    0x278817c: pop    r15
    0x278817e: ret
    */
    throw "TODO: reconstruct 0x2788140";
}
// XP2 pending 0x2788180
int32 GameCore::Cache::Lua::IGame::lGetUnitNamePrefix(lua_State * L) {
    /* XP2 assembly
    0x2788180: push   rbp
    0x2788181: push   r15
    0x2788183: push   r14
    0x2788185: push   r12
    0x2788187: push   rbx
    0x2788188: mov    r15,rdi
    0x278818b: mov    esi,0x1
    0x2788190: mov    edx,0x1
    0x2788195: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278819a: mov    rbx,rax
    0x278819d: xor    ebp,ebp
    0x278819f: test   rbx,rbx
    0x27881a2: je     2788215
    0x27881a4: mov    rdi,rbx
    0x27881a7: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27881ac: mov    r12d,eax
    0x27881af: mov    rdi,rbx
    0x27881b2: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x27881b7: mov    r14d,eax
    0x27881ba: cmp    r12d,0xffffffff
    0x27881be: je     2788215
    0x27881c0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27881c5: mov    rcx,QWORD PTR [rax]
    0x27881c8: mov    rdi,rax
    0x27881cb: call   QWORD PTR [rcx+0x40]
    0x27881ce: mov    edi,r12d
    0x27881d1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27881d6: mov    rdi,rax
    0x27881d9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27881de: mov    rdi,rax
    0x27881e1: mov    esi,r14d
    0x27881e4: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x27881e9: mov    rbx,rax
    0x27881ec: test   rbx,rbx
    0x27881ef: je     2788205
    0x27881f1: call   1e922f0 <GameCore::Game::NameManager::Edit()@plt>
    0x27881f6: mov    rdi,rax
    0x27881f9: mov    rsi,rbx
    0x27881fc: call   1e288b0 <GameCore::Game::NameManager::GetUnitNamePrefix(GameCore::Unit::Instance const&)@plt>
    0x2788201: mov    ebp,eax
    0x2788203: jmp    2788207
    0x2788205: xor    ebp,ebp
    0x2788207: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x278820c: mov    rcx,QWORD PTR [rax]
    0x278820f: mov    rdi,rax
    0x2788212: call   QWORD PTR [rcx+0x38]
    0x2788215: mov    rdi,r15
    0x2788218: mov    esi,ebp
    0x278821a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278821f: mov    eax,0x1
    0x2788224: pop    rbx
    0x2788225: pop    r12
    0x2788227: pop    r14
    0x2788229: pop    r15
    0x278822b: pop    rbp
    0x278822c: ret
    */
    throw "TODO: reconstruct 0x2788180";
}
// XP2 pending 0x2788230
int32 GameCore::Cache::Lua::IGame::lGetUnitNameSuffix(lua_State * L) {
    /* XP2 assembly
    0x2788230: push   rbp
    0x2788231: push   r15
    0x2788233: push   r14
    0x2788235: push   r12
    0x2788237: push   rbx
    0x2788238: mov    r15,rdi
    0x278823b: mov    esi,0x1
    0x2788240: mov    edx,0x1
    0x2788245: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x278824a: mov    rbx,rax
    0x278824d: xor    ebp,ebp
    0x278824f: test   rbx,rbx
    0x2788252: je     27882c5
    0x2788254: mov    rdi,rbx
    0x2788257: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x278825c: mov    r12d,eax
    0x278825f: mov    rdi,rbx
    0x2788262: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x2788267: mov    r14d,eax
    0x278826a: cmp    r12d,0xffffffff
    0x278826e: je     27882c5
    0x2788270: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2788275: mov    rcx,QWORD PTR [rax]
    0x2788278: mov    rdi,rax
    0x278827b: call   QWORD PTR [rcx+0x40]
    0x278827e: mov    edi,r12d
    0x2788281: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2788286: mov    rdi,rax
    0x2788289: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x278828e: mov    rdi,rax
    0x2788291: mov    esi,r14d
    0x2788294: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2788299: mov    rbx,rax
    0x278829c: test   rbx,rbx
    0x278829f: je     27882b5
    0x27882a1: call   1e922f0 <GameCore::Game::NameManager::Edit()@plt>
    0x27882a6: mov    rdi,rax
    0x27882a9: mov    rsi,rbx
    0x27882ac: call   1e0e8e0 <GameCore::Game::NameManager::GetUnitNameSuffix(GameCore::Unit::Instance const&)@plt>
    0x27882b1: mov    ebp,eax
    0x27882b3: jmp    27882b7
    0x27882b5: xor    ebp,ebp
    0x27882b7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27882bc: mov    rcx,QWORD PTR [rax]
    0x27882bf: mov    rdi,rax
    0x27882c2: call   QWORD PTR [rcx+0x38]
    0x27882c5: mov    rdi,r15
    0x27882c8: mov    esi,ebp
    0x27882ca: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27882cf: mov    eax,0x1
    0x27882d4: pop    rbx
    0x27882d5: pop    r12
    0x27882d7: pop    r14
    0x27882d9: pop    r15
    0x27882db: pop    rbp
    0x27882dc: ret
    */
    throw "TODO: reconstruct 0x2788230";
}
// XP2 pending 0x27882e0
int32 GameCore::Cache::Lua::IGame::lGenerateUnitName(lua_State * L) {
    /* XP2 assembly
    0x27882e0: push   rbp
    0x27882e1: push   r15
    0x27882e3: push   r14
    0x27882e5: push   r12
    0x27882e7: push   rbx
    0x27882e8: sub    rsp,0x40
    0x27882ec: mov    r12,rdi
    0x27882ef: mov    esi,0x1
    0x27882f4: mov    edx,0x1
    0x27882f9: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27882fe: mov    rbp,rax
    0x2788301: mov    esi,0x2
    0x2788306: mov    rdi,r12
    0x2788309: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x278830e: mov    r14d,eax
    0x2788311: mov    esi,0x3
    0x2788316: mov    rdi,r12
    0x2788319: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x278831e: mov    r15d,eax
    0x2788321: xorps  xmm0,xmm0
    0x2788324: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2788329: mov    QWORD PTR [rsp+0x20],0x0
    0x2788332: test   rbp,rbp
    0x2788335: je     27883f8
    0x278833b: mov    rdi,rbp
    0x278833e: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2788343: mov    ebx,eax
    0x2788345: mov    rdi,rbp
    0x2788348: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x278834d: mov    ebp,eax
    0x278834f: cmp    ebx,0xffffffff
    0x2788352: je     27883f8
    0x2788358: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x278835d: mov    rcx,QWORD PTR [rax]
    0x2788360: mov    rdi,rax
    0x2788363: call   QWORD PTR [rcx+0x40]
    0x2788366: mov    edi,ebx
    0x2788368: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x278836d: mov    rdi,rax
    0x2788370: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2788375: mov    rdi,rax
    0x2788378: mov    esi,ebp
    0x278837a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x278837f: mov    rbp,rax
    0x2788382: test   rbp,rbp
    0x2788385: je     27883ea
    0x2788387: lea    rdi,[rsp+0x8]
    0x278838c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2788391: call   1e922f0 <GameCore::Game::NameManager::Edit()@plt>
    0x2788396: mov    rbx,rax
    0x2788399: mov    rsi,QWORD PTR [rip+0x137ff58]        # 3b082f8 <GameCore::Cache::Lua::IGame::GetRandNum(unsigned short, char const*)+0x1381828>
    0x27883a0: lea    rdi,[rsp+0x28]
    0x27883a5: call   1e056d0 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>::FastDelegate2(unsigned short (*)(unsigned short, char const*))@plt>
    0x27883aa: lea    r8,[rsp+0x8]
    0x27883af: lea    r9,[rsp+0x28]
    0x27883b4: mov    rdi,rbx
    0x27883b7: mov    rsi,rbp
    0x27883ba: mov    edx,r14d
    0x27883bd: mov    ecx,r15d
    0x27883c0: call   1e34090 <GameCore::Game::NameManager::GenerateUnitName(GameCore::Unit::Instance const&, unsigned int, unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&, fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>)@plt>
    0x27883c5: test   al,al
    0x27883c7: je     27883e0
    0x27883c9: lea    rdi,[rsp+0x8]
    0x27883ce: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27883d3: lea    rdi,[rsp+0x10]
    0x27883d8: mov    rsi,rax
    0x27883db: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x27883e0: lea    rdi,[rsp+0x8]
    0x27883e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27883ea: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27883ef: mov    rcx,QWORD PTR [rax]
    0x27883f2: mov    rdi,rax
    0x27883f5: call   QWORD PTR [rcx+0x38]
    0x27883f8: test   BYTE PTR [rsp+0x10],0x1
    0x27883fd: je     2788406
    0x27883ff: mov    rsi,QWORD PTR [rsp+0x20]
    0x2788404: jmp    278840b
    0x2788406: lea    rsi,[rsp+0x11]
    0x278840b: mov    rdi,r12
    0x278840e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2788413: lea    rdi,[rsp+0x10]
    0x2788418: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x278841d: mov    eax,0x1
    0x2788422: add    rsp,0x40
    0x2788426: pop    rbx
    0x2788427: pop    r12
    0x2788429: pop    r14
    0x278842b: pop    r15
    0x278842d: pop    rbp
    0x278842e: ret
    0x278842f: jmp    2788446
    0x2788431: jmp    2788446
    0x2788433: jmp    2788446
    0x2788435: jmp    2788446
    0x2788437: mov    rbx,rax
    0x278843a: lea    rdi,[rsp+0x8]
    0x278843f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2788444: jmp    2788449
    0x2788446: mov    rbx,rax
    0x2788449: lea    rdi,[rsp+0x10]
    0x278844e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2788453: mov    rdi,rbx
    0x2788456: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27882e0";
}
// XP2 pending 0x2788460
int32 GameCore::Cache::Lua::IGame::lGetTechs(lua_State * L) {
    /* XP2 assembly
    0x2788460: push   rbx
    0x2788461: mov    rbx,rdi
    0x2788464: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2788469: mov    rdi,rax
    0x278846c: call   1fb1d50 <GameCore::Cache::Game::Instance::GetTechs() const@plt>
    0x2788471: mov    rdi,rbx
    0x2788474: mov    rsi,rax
    0x2788477: call   1f58fa0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>::Push(lua_State*, GameCore::Cache::Game::Techs*)@plt>
    0x278847c: mov    eax,0x1
    0x2788481: pop    rbx
    0x2788482: ret
    */
    throw "TODO: reconstruct 0x2788460";
}
// XP2 pending 0x2788490
int32 GameCore::Cache::Lua::IGame::lGetCulture(lua_State * L) {
    /* XP2 assembly
    0x2788490: push   rbx
    0x2788491: mov    rbx,rdi
    0x2788494: call   1f2a9d0 <GameCore::Cache::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2788499: mov    rdi,rax
    0x278849c: call   1f781c0 <GameCore::Cache::Game::Instance::GetCulture() const@plt>
    0x27884a1: mov    rdi,rbx
    0x27884a4: mov    rsi,rax
    0x27884a7: call   1f163d0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>::Push(lua_State*, GameCore::Cache::Game::Culture*)@plt>
    0x27884ac: mov    eax,0x1
    0x27884b1: pop    rbx
    0x27884b2: ret
    */
    throw "TODO: reconstruct 0x2788490";
}
// XP2 pending 0x2788550
const GameCore::Cache::City::Instance * GameCore::Cache::Lua::IGame::GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2788550: push   r14
    0x2788552: push   rbx
    0x2788553: sub    rsp,0x18
    0x2788557: mov    rbx,rdi
    0x278855a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x278855f: test   al,al
    0x2788561: je     27885cb
    0x2788563: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2788568: mov    rcx,QWORD PTR [rax]
    0x278856b: mov    rdi,rax
    0x278856e: call   QWORD PTR [rcx+0xd0]
    0x2788574: lea    r14,[rsp+0x8]
    0x2788579: mov    rdi,r14
    0x278857c: mov    rsi,rax
    0x278857f: mov    rdx,rbx
    0x2788582: call   1e53cf0 <GameCore::Map::CityContainer::GetDistrict(GameCore::PlotCoord const&) const@plt>
    0x2788587: mov    rdi,r14
    0x278858a: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x278858f: test   al,al
    0x2788591: je     27885cb
    0x2788593: lea    rdi,[rsp+0x8]
    0x2788598: call   1f3d960 <GameCore::Cache::City::Manager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x278859d: mov    rbx,rax
    0x27885a0: test   rbx,rbx
    0x27885a3: je     27885cb
    0x27885a5: mov    rdi,rbx
    0x27885a8: call   1f411a0 <GameCore::Cache::District::Instance::IsCityCenter() const@plt>
    0x27885ad: test   al,al
    0x27885af: je     27885cb
    0x27885b1: lea    r14,[rsp+0x10]
    0x27885b6: mov    rdi,r14
    0x27885b9: mov    rsi,rbx
    0x27885bc: call   1e789a0 <GameCore::Cache::District::Instance::GetCityID() const@plt>
    0x27885c1: mov    rdi,r14
    0x27885c4: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27885c9: jmp    27885cd
    0x27885cb: xor    eax,eax
    0x27885cd: add    rsp,0x18
    0x27885d1: pop    rbx
    0x27885d2: pop    r14
    0x27885d4: ret
    */
    throw "TODO: reconstruct 0x2788550";
}
#endif // XP2 scaffold
