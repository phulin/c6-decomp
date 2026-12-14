
#if 0 // XP2 scaffold
// GameCore::Lua::IGame
// XP2 pending 0x2cb3c60
GameCore::Lua::IGame::IGame() {
    /* XP2 assembly
    0x2cb3c60: mov    rax,QWORD PTR [rip+0xe6a7a9]        # 3b1e410 <vtable for GameCore::Lua::IGame+0x2b4f0>
    0x2cb3c67: add    rax,0x10
    0x2cb3c6b: mov    QWORD PTR [rdi],rax
    0x2cb3c6e: ret
    */
    throw "TODO: reconstruct 0x2cb3c60";
}
// XP2 pending 0x2cb2720
void GameCore::Lua::IGame::Register(lua_State * L) {
    /* XP2 assembly
    0x2cb2720: push   r15
    0x2cb2722: push   r14
    0x2cb2724: push   rbx
    0x2cb2725: mov    r14,rdi
    0x2cb2728: mov    r15,QWORD PTR [rip+0xe62529]        # 3b14c58 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::ms_pkInitializer-0xf24b0>
    0x2cb272f: cmp    QWORD PTR [r15],0x0
    0x2cb2733: jne    2cb277d
    0x2cb2735: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cb273a: lea    rdx,[rip+0x2cc704]        # 2f7ee45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x125>
    0x2cb2741: mov    edi,0x8
    0x2cb2746: mov    ecx,0x39
    0x2cb274b: mov    r8d,0x33
    0x2cb2751: xor    r9d,r9d
    0x2cb2754: mov    esi,eax
    0x2cb2756: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cb275b: mov    rbx,rax
    0x2cb275e: mov    QWORD PTR [rbx],0x0
    0x2cb2765: mov    rdi,rbx
    0x2cb2768: call   1f7f280 <GameCore::Lua::IGame::IGame()@plt>
    0x2cb276d: mov    rdi,QWORD PTR [r15]
    0x2cb2770: mov    QWORD PTR [r15],rbx
    0x2cb2773: test   rdi,rdi
    0x2cb2776: je     2cb277d
    0x2cb2778: call   1e79f60 <operator delete(void*)@plt>
    0x2cb277d: mov    rdi,r14
    0x2cb2780: pop    rbx
    0x2cb2781: pop    r14
    0x2cb2783: pop    r15
    0x2cb2785: jmp    1f15660 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb2720";
}
// XP2 pending 0x2cb5590
const char * GameCore::Lua::IGame::GetInstanceName() {
    /* XP2 assembly
    0x2cb5590: lea    rax,[rip+0x2b49e9]        # 2f69f80 <RecycledIDContainerVersion_Current+0x36c>
    0x2cb5597: ret
    */
    throw "TODO: reconstruct 0x2cb5590";
}
// XP2 pending 0x2cb2790
GameCore::Game::Instance * GameCore::Lua::IGame::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cb2790: jmp    1f78450 <GameCore::Context::Globals::GetGame()@plt>
    */
    throw "TODO: reconstruct 0x2cb2790";
}
// XP2 pending 0x2cb27a0
void GameCore::Lua::IGame::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cb27a0: push   rbx
    0x2cb27a1: mov    rbx,rsi
    0x2cb27a4: mov    rsi,QWORD PTR [rip+0xe5db05]        # 3b102b0 <GameCore::Lua::IGame::lGetComponentID(lua_State*)+0xe5d790>
    0x2cb27ab: lea    rdx,[rip+0x2577dd]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2cb27b2: mov    rdi,rbx
    0x2cb27b5: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb27ba: mov    rsi,QWORD PTR [rip+0xe66ff7]        # 3b197b8 <GameCore::Lua::IGame::lGetCurrentGameTurn(lua_State*)+0xe65af8>
    0x2cb27c1: lea    rdx,[rip+0x25a738]        # 2f0cf00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xb0>
    0x2cb27c8: mov    rdi,rbx
    0x2cb27cb: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb27d0: mov    rsi,QWORD PTR [rip+0xe60ce1]        # 3b134b8 <GameCore::Lua::IGame::lSetCurrentGameTurn(lua_State*)+0xe5f7e8>
    0x2cb27d7: lea    rdx,[rip+0x2cc6b1]        # 2f7ee8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x16f>
    0x2cb27de: mov    rdi,rbx
    0x2cb27e1: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb27e6: mov    rsi,QWORD PTR [rip+0xe5843b]        # 3b0ac28 <GameCore::Lua::IGame::lGetLocalPlayer(lua_State*)+0xe56f48>
    0x2cb27ed: lea    rdx,[rip+0x25a73e]        # 2f0cf32 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xe2>
    0x2cb27f4: mov    rdi,rbx
    0x2cb27f7: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb27fc: mov    rsi,QWORD PTR [rip+0xe545c5]        # 3b06dc8 <GameCore::Lua::IGame::lGetLocalObserver(lua_State*)+0xe530d8>
    0x2cb2803: lea    rdx,[rip+0x25a737]        # 2f0cf41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0xf1>
    0x2cb280a: mov    rdi,rbx
    0x2cb280d: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2812: mov    rsi,QWORD PTR [rip+0xe594e7]        # 3b0bd00 <GameCore::Lua::IGame::lObserverCanSeePlayer(lua_State*)+0xe58000>
    0x2cb2819: lea    rdx,[rip+0x25a732]        # 2f0cf52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x102>
    0x2cb2820: mov    rdi,rbx
    0x2cb2823: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2828: mov    rsi,QWORD PTR [rip+0xe5b7d1]        # 3b0e000 <GameCore::Lua::IGame::lGetTradeManager(lua_State*)+0xe5b4a0>
    0x2cb282f: lea    rdx,[rip+0x25a731]        # 2f0cf67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x117>
    0x2cb2836: mov    rdi,rbx
    0x2cb2839: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb283e: mov    rsi,QWORD PTR [rip+0xe5a673]        # 3b0ceb8 <GameCore::Lua::IGame::lGetGreatPeople(lua_State*)+0xe5a328>
    0x2cb2845: lea    rdx,[rip+0x25a72b]        # 2f0cf77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x127>
    0x2cb284c: mov    rdi,rbx
    0x2cb284f: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2854: mov    rsi,QWORD PTR [rip+0xe561d5]        # 3b08a30 <GameCore::Lua::IGame::lGetQuestsManager(lua_State*)+0xe55e70>
    0x2cb285b: lea    rdx,[rip+0x25a724]        # 2f0cf86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x136>
    0x2cb2862: mov    rdi,rbx
    0x2cb2865: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb286a: mov    rsi,QWORD PTR [rip+0xe63317]        # 3b15b88 <GameCore::Lua::IGame::lGetBarbarianManager(lua_State*)+0xe62f98>
    0x2cb2871: lea    rdx,[rip+0x25a978]        # 2f0d1f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3a0>
    0x2cb2878: mov    rdi,rbx
    0x2cb287b: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2880: mov    rsi,QWORD PTR [rip+0xe6c6c9]        # 3b1ef50 <GameCore::Lua::IGame::lGetFalloutManager(lua_State*)+0xe6c330>
    0x2cb2887: lea    rdx,[rip+0x25a72b]        # 2f0cfb9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x169>
    0x2cb288e: mov    rdi,rbx
    0x2cb2891: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2896: mov    rsi,QWORD PTR [rip+0xe53c83]        # 3b06520 <GameCore::Lua::IGame::lGetHeroesManager(lua_State*)+0xe538d0>
    0x2cb289d: lea    rdx,[rip+0x25a928]        # 2f0d1cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x37c>
    0x2cb28a4: mov    rdi,rbx
    0x2cb28a7: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb28ac: mov    rsi,QWORD PTR [rip+0xe6d735]        # 3b1ffe8 <GameCore::Lua::IGame::lGetRandomSeed(lua_State*)+0xe6c2d8>
    0x2cb28b3: lea    rdx,[rip+0x2cc5e8]        # 2f7eea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x182>
    0x2cb28ba: mov    rdi,rbx
    0x2cb28bd: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb28c2: mov    rsi,QWORD PTR [rip+0xe59f27]        # 3b0c7f0 <GameCore::Lua::IGame::lSetRandomSeed(lua_State*)+0xe58ad0>
    0x2cb28c9: lea    rdx,[rip+0x2cc5e0]        # 2f7eeb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x190>
    0x2cb28d0: mov    rdi,rbx
    0x2cb28d3: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb28d8: mov    rsi,QWORD PTR [rip+0xe59b81]        # 3b0c460 <GameCore::Lua::IGame::lGetRandNum(lua_State*)+0xe597e0>
    0x2cb28df: lea    rdx,[rip+0x2cc5d8]        # 2f7eebe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x19e>
    0x2cb28e6: mov    rdi,rbx
    0x2cb28e9: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb28ee: mov    rsi,QWORD PTR [rip+0xe6a333]        # 3b1cc28 <GameCore::Lua::IGame::lIsAllowStrategicCommands(lua_State*)+0xe68ef8>
    0x2cb28f5: lea    rdx,[rip+0x25a6e0]        # 2f0cfdc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x18c>
    0x2cb28fc: mov    rdi,rbx
    0x2cb28ff: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2904: mov    rsi,QWORD PTR [rip+0xe6e4b5]        # 3b20dc0 <GameCore::Lua::IGame::lIsAllowTacticalCommands(lua_State*)+0xe6d080>
    0x2cb290b: lea    rdx,[rip+0x25a6e3]        # 2f0cff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1a5>
    0x2cb2912: mov    rdi,rbx
    0x2cb2915: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb291a: mov    rsi,QWORD PTR [rip+0xe540f7]        # 3b06a18 <GameCore::Lua::IGame::lGetPhaseName(lua_State*)+0xe53d38>
    0x2cb2921: lea    rdx,[rip+0x25a6e5]        # 2f0d00d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1bd>
    0x2cb2928: mov    rdi,rbx
    0x2cb292b: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2930: mov    rsi,QWORD PTR [rip+0xe5e099]        # 3b109d0 <GameCore::Lua::IGame::lGetCurrentTurnPhase(lua_State*)+0xe5cc80>
    0x2cb2937: lea    rdx,[rip+0x25a6ea]        # 2f0d028 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1d8>
    0x2cb293e: mov    rdi,rbx
    0x2cb2941: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2946: mov    rsi,QWORD PTR [rip+0xe6262b]        # 3b14f78 <GameCore::Lua::IGame::lGetCurrentTurnPhaseName(lua_State*)+0xe61218>
    0x2cb294d: lea    rdx,[rip+0x25a6e8]        # 2f0d03c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x1ec>
    0x2cb2954: mov    rdi,rbx
    0x2cb2957: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb295c: mov    rsi,QWORD PTR [rip+0xe56dad]        # 3b09710 <GameCore::Lua::IGame::lGetCurrentTurnSegment(lua_State*)+0xe559a0>
    0x2cb2963: lea    rdx,[rip+0x25a703]        # 2f0d06d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x21d>
    0x2cb296a: mov    rdi,rbx
    0x2cb296d: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2972: mov    rsi,QWORD PTR [rip+0xe63277]        # 3b15bf0 <GameCore::Lua::IGame::lGetCurrentTurnSegmentName(lua_State*)+0xe61e70>
    0x2cb2979: lea    rdx,[rip+0x25a703]        # 2f0d083 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x233>
    0x2cb2980: mov    rdi,rbx
    0x2cb2983: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2988: mov    rsi,QWORD PTR [rip+0xe5f521]        # 3b11eb0 <GameCore::Lua::IGame::lGetReligion(lua_State*)+0xe5f1a0>
    0x2cb298f: lea    rdx,[rip+0x25750d]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x2cb2996: mov    rdi,rbx
    0x2cb2999: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb299e: mov    rsi,QWORD PTR [rip+0xe6366b]        # 3b16010 <GameCore::Lua::IGame::lGetGameDiplomacy(lua_State*)+0xe632d0>
    0x2cb29a5: lea    rdx,[rip+0x25a5fc]        # 2f0cfa8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x158>
    0x2cb29ac: mov    rdi,rbx
    0x2cb29af: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb29b4: mov    rsi,QWORD PTR [rip+0xe53be5]        # 3b065a0 <GameCore::Lua::IGame::lRetirePlayer(lua_State*)+0xe53830>
    0x2cb29bb: lea    rdx,[rip+0x2cc507]        # 2f7eec9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x1a9>
    0x2cb29c2: mov    rdi,rbx
    0x2cb29c5: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb29ca: mov    rsi,QWORD PTR [rip+0xe5eef7]        # 3b118c8 <GameCore::Lua::IGame::lIsVictoryEnabled(lua_State*)+0xe5eb08>
    0x2cb29d1: lea    rdx,[rip+0x25a72e]        # 2f0d106 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2b6>
    0x2cb29d8: mov    rdi,rbx
    0x2cb29db: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb29e0: mov    rsi,QWORD PTR [rip+0xe688e9]        # 3b1b2d0 <GameCore::Lua::IGame::lIsDefeatEnabled(lua_State*)+0xe68480>
    0x2cb29e7: lea    rdx,[rip+0x25a729]        # 2f0d117 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2c7>
    0x2cb29ee: mov    rdi,rbx
    0x2cb29f1: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb29f6: mov    rsi,QWORD PTR [rip+0xe632eb]        # 3b15ce8 <GameCore::Lua::IGame::lGetDefeatRequirements(lua_State*)+0xe62e08>
    0x2cb29fd: lea    rdx,[rip+0x25a723]        # 2f0d127 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2d7>
    0x2cb2a04: mov    rdi,rbx
    0x2cb2a07: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a0c: mov    rsi,QWORD PTR [rip+0xe576a5]        # 3b0a0b8 <GameCore::Lua::IGame::lGetVictoryRequirements(lua_State*)+0xe570f8>
    0x2cb2a13: lea    rdx,[rip+0x25a723]        # 2f0d13d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x2ed>
    0x2cb2a1a: mov    rdi,rbx
    0x2cb2a1d: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a22: mov    rsi,QWORD PTR [rip+0xe55997]        # 3b083c0 <GameCore::Lua::IGame::lGetWinningTeam(lua_State*)+0xe55320>
    0x2cb2a29: lea    rdx,[rip+0x25a73e]        # 2f0d16e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x31e>
    0x2cb2a30: mov    rdi,rbx
    0x2cb2a33: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a38: mov    rsi,QWORD PTR [rip+0xe5fc29]        # 3b12668 <GameCore::Lua::IGame::lGetVictoryProgressForTeam(lua_State*)+0xe5f548>
    0x2cb2a3f: lea    rdx,[rip+0x25a70e]        # 2f0d154 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x304>
    0x2cb2a46: mov    rdi,rbx
    0x2cb2a49: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a4e: mov    rsi,QWORD PTR [rip+0xe6ee33]        # 3b21888 <GameCore::Lua::IGame::lSetWinningTeam(lua_State*)+0xe6e678>
    0x2cb2a55: lea    rdx,[rip+0x2cc47a]        # 2f7eed6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x1b6>
    0x2cb2a5c: mov    rdi,rbx
    0x2cb2a5f: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a64: mov    rsi,QWORD PTR [rip+0xe547e5]        # 3b07250 <GameCore::Lua::IGame::lGetPlayers(lua_State*)+0xe53fe0>
    0x2cb2a6b: lea    rdx,[rip+0x25a62b]        # 2f0d09d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x24d>
    0x2cb2a72: mov    rdi,rbx
    0x2cb2a75: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a7a: mov    rsi,QWORD PTR [rip+0xe5371f]        # 3b061a0 <GameCore::Lua::IGame::lWriteHistoryLog(lua_State*)+0xe52be0>
    0x2cb2a81: lea    rdx,[rip+0x2cc45d]        # 2f7eee5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x1c5>
    0x2cb2a88: mov    rdi,rbx
    0x2cb2a8b: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2a90: mov    rsi,QWORD PTR [rip+0xe54c51]        # 3b076e8 <GameCore::Lua::IGame::lAddWorldViewText(lua_State*)+0xe54118>
    0x2cb2a97: lea    rdx,[rip+0x2cc457]        # 2f7eef5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x1d5>
    0x2cb2a9e: mov    rdi,rbx
    0x2cb2aa1: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2aa6: mov    rsi,QWORD PTR [rip+0xe5fcdb]        # 3b12788 <GameCore::Lua::IGame::lGetProperty(lua_State*)+0xe5ecf8>
    0x2cb2aad: lea    rdx,[rip+0x25737b]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2cb2ab4: mov    rdi,rbx
    0x2cb2ab7: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2abc: mov    rsi,QWORD PTR [rip+0xe56185]        # 3b08c48 <GameCore::Lua::IGame::lSetProperty(lua_State*)+0xe55168>
    0x2cb2ac3: lea    rdx,[rip+0x2c86fd]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2cb2aca: mov    rdi,rbx
    0x2cb2acd: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2ad2: mov    rsi,QWORD PTR [rip+0xe615ef]        # 3b140c8 <GameCore::Lua::IGame::lGetProperties(lua_State*)+0xe60568>
    0x2cb2ad9: lea    rdx,[rip+0x25735c]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x2cb2ae0: mov    rdi,rbx
    0x2cb2ae3: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2ae8: mov    rsi,QWORD PTR [rip+0xe534f9]        # 3b05fe8 <GameCore::Lua::IGame::lGetObjectFromComponentID(lua_State*)+0xe52448>
    0x2cb2aef: lea    rdx,[rip+0x2cc410]        # 2f7ef06 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x1e6>
    0x2cb2af6: mov    rdi,rbx
    0x2cb2af9: call   1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb2afe: mov    rsi,QWORD PTR [rip+0xe55ab3]        # 3b085b8 <GameCore::Lua::IGame::lUnlockAchievement(lua_State*)+0xe549c8>
    0x2cb2b05: lea    rdx,[rip+0x2cc413]        # 2f7ef1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x1ff>
    0x2cb2b0c: mov    rdi,rbx
    0x2cb2b0f: pop    rbx
    0x2cb2b10: jmp    1f05110 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb27a0";
}
// XP2 pending 0x2cb3cc0
int32 GameCore::Lua::IGame::lGetCurrentGameTurn(lua_State * L) {
    /* XP2 assembly
    0x2cb3cc0: mov    rsi,QWORD PTR [rip+0xe633a1]        # 3b17068 <GameCore::Game::Instance::GetCurrentGameTurn() const+0x1b32858>
    0x2cb3cc7: xor    edx,edx
    0x2cb3cc9: jmp    1f8e880 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3cc0";
}
// XP2 pending 0x2cb3cd0
int32 GameCore::Lua::IGame::lSetCurrentGameTurn(lua_State * L) {
    /* XP2 assembly
    0x2cb3cd0: mov    rsi,QWORD PTR [rip+0xe561d1]        # 3b09ea8 <GameCore::Game::Instance::SetCurrentGameTurn(int)+0x110e778>
    0x2cb3cd7: xor    edx,edx
    0x2cb3cd9: jmp    1eb9cd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::Game::Instance::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cb3cd0";
}
// XP2 pending 0x2cb3ce0
int32 GameCore::Lua::IGame::lGetLocalPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cb3ce0: mov    rsi,QWORD PTR [rip+0xe667d1]        # 3b1a4b8 <GameCore::Game::Instance::GetLocalPlayer() const+0x14b89c8>
    0x2cb3ce7: xor    edx,edx
    0x2cb3ce9: jmp    1f48d40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3ce0";
}
// XP2 pending 0x2cb3cf0
int32 GameCore::Lua::IGame::lGetLocalObserver(lua_State * L) {
    /* XP2 assembly
    0x2cb3cf0: mov    rsi,QWORD PTR [rip+0xe5c341]        # 3b10038 <GameCore::Game::Instance::GetLocalObserver() const+0x14ae538>
    0x2cb3cf7: xor    edx,edx
    0x2cb3cf9: jmp    1f48d40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3cf0";
}
// XP2 pending 0x2cb3d00
int32 GameCore::Lua::IGame::lObserverCanSeePlayer(lua_State * L) {
    /* XP2 assembly
    0x2cb3d00: mov    rsi,QWORD PTR [rip+0xe6ac81]        # 3b1e988 <GameCore::Game::Instance::ObserverCanSeePlayer(GameCore::PlayerTypes) const+0x14bce78>
    0x2cb3d07: xor    edx,edx
    0x2cb3d09: jmp    1f61260 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3d00";
}
// XP2 pending 0x2cb2b20
int32 GameCore::Lua::IGame::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2cb2b20: push   r14
    0x2cb2b22: push   rbx
    0x2cb2b23: push   rax
    0x2cb2b24: mov    rbx,rdi
    0x2cb2b27: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2b2c: mov    r14,rsp
    0x2cb2b2f: mov    rdi,r14
    0x2cb2b32: mov    rsi,rax
    0x2cb2b35: call   1e5d8e0 <GameCore::Game::Instance::GetComponentID() const@plt>
    0x2cb2b3a: mov    rdi,rbx
    0x2cb2b3d: mov    rsi,r14
    0x2cb2b40: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2cb2b45: mov    eax,0x1
    0x2cb2b4a: add    rsp,0x8
    0x2cb2b4e: pop    rbx
    0x2cb2b4f: pop    r14
    0x2cb2b51: ret
    */
    throw "TODO: reconstruct 0x2cb2b20";
}
// XP2 pending 0x2cb2b60
int32 GameCore::Lua::IGame::lGetTradeManager(lua_State * L) {
    /* XP2 assembly
    0x2cb2b60: push   rbx
    0x2cb2b61: mov    rbx,rdi
    0x2cb2b64: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2b69: test   rax,rax
    0x2cb2b6c: je     2cb2b85
    0x2cb2b6e: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x2cb2b73: mov    rdi,rbx
    0x2cb2b76: mov    rsi,rax
    0x2cb2b79: call   1eff680 <GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>::Push(lua_State*, GameCore::Trade::Manager*)@plt>
    0x2cb2b7e: mov    eax,0x1
    0x2cb2b83: pop    rbx
    0x2cb2b84: ret
    0x2cb2b85: xor    eax,eax
    0x2cb2b87: pop    rbx
    0x2cb2b88: ret
    */
    throw "TODO: reconstruct 0x2cb2b60";
}
// XP2 pending 0x2cb2b90
int32 GameCore::Lua::IGame::lGetGreatPeople(lua_State * L) {
    /* XP2 assembly
    0x2cb2b90: push   rbx
    0x2cb2b91: mov    rbx,rdi
    0x2cb2b94: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2b99: test   rax,rax
    0x2cb2b9c: je     2cb2bb5
    0x2cb2b9e: call   1fb77b0 <GameCore::Game::GreatPeople::Edit()@plt>
    0x2cb2ba3: mov    rdi,rbx
    0x2cb2ba6: mov    rsi,rax
    0x2cb2ba9: call   1e55200 <GameCore::Lua::ScopedInstance<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>::Push(lua_State*, GameCore::Game::GreatPeople*)@plt>
    0x2cb2bae: mov    eax,0x1
    0x2cb2bb3: pop    rbx
    0x2cb2bb4: ret
    0x2cb2bb5: xor    eax,eax
    0x2cb2bb7: pop    rbx
    0x2cb2bb8: ret
    */
    throw "TODO: reconstruct 0x2cb2b90";
}
// XP2 pending 0x2cb2bc0
int32 GameCore::Lua::IGame::lGetQuestsManager(lua_State * L) {
    /* XP2 assembly
    0x2cb2bc0: push   rbx
    0x2cb2bc1: mov    rbx,rdi
    0x2cb2bc4: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2bc9: test   rax,rax
    0x2cb2bcc: je     2cb2be5
    0x2cb2bce: call   1edb1f0 <GameCore::Quests::Manager::Edit()@plt>
    0x2cb2bd3: mov    rdi,rbx
    0x2cb2bd6: mov    rsi,rax
    0x2cb2bd9: call   1e255b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>::Push(lua_State*, GameCore::Quests::Manager*)@plt>
    0x2cb2bde: mov    eax,0x1
    0x2cb2be3: pop    rbx
    0x2cb2be4: ret
    0x2cb2be5: xor    eax,eax
    0x2cb2be7: pop    rbx
    0x2cb2be8: ret
    */
    throw "TODO: reconstruct 0x2cb2bc0";
}
// XP2 pending 0x2cb2d10
int32 GameCore::Lua::IGame::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2cb2d10: push   rbx
    0x2cb2d11: mov    rbx,rdi
    0x2cb2d14: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2d19: test   rax,rax
    0x2cb2d1c: je     2cb2d35
    0x2cb2d1e: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x2cb2d23: mov    rdi,rbx
    0x2cb2d26: mov    rsi,rax
    0x2cb2d29: call   1f97db0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>::Push(lua_State*, GameCore::Game::Religion*)@plt>
    0x2cb2d2e: mov    eax,0x1
    0x2cb2d33: pop    rbx
    0x2cb2d34: ret
    0x2cb2d35: xor    eax,eax
    0x2cb2d37: pop    rbx
    0x2cb2d38: ret
    */
    throw "TODO: reconstruct 0x2cb2d10";
}
// XP2 pending 0x2cb2bf0
int32 GameCore::Lua::IGame::lGetBarbarianManager(lua_State * L) {
    /* XP2 assembly
    0x2cb2bf0: push   rbx
    0x2cb2bf1: mov    rbx,rdi
    0x2cb2bf4: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2bf9: test   rax,rax
    0x2cb2bfc: je     2cb2c15
    0x2cb2bfe: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2cb2c03: mov    rdi,rbx
    0x2cb2c06: mov    rsi,rax
    0x2cb2c09: call   1ed8cf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>::Push(lua_State*, GameCore::Barbarian::Manager*)@plt>
    0x2cb2c0e: mov    eax,0x1
    0x2cb2c13: pop    rbx
    0x2cb2c14: ret
    0x2cb2c15: xor    eax,eax
    0x2cb2c17: pop    rbx
    0x2cb2c18: ret
    */
    throw "TODO: reconstruct 0x2cb2bf0";
}
// XP2 pending 0x2cb2c20
int32 GameCore::Lua::IGame::lGetFalloutManager(lua_State * L) {
    /* XP2 assembly
    0x2cb2c20: push   rbx
    0x2cb2c21: mov    rbx,rdi
    0x2cb2c24: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2c29: test   rax,rax
    0x2cb2c2c: je     2cb2c45
    0x2cb2c2e: call   1e56960 <GameCore::Game::Fallout::Manager::Edit()@plt>
    0x2cb2c33: mov    rdi,rbx
    0x2cb2c36: mov    rsi,rax
    0x2cb2c39: call   1f91c40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::Push(lua_State*, GameCore::Game::Fallout::Manager*)@plt>
    0x2cb2c3e: mov    eax,0x1
    0x2cb2c43: pop    rbx
    0x2cb2c44: ret
    0x2cb2c45: xor    eax,eax
    0x2cb2c47: pop    rbx
    0x2cb2c48: ret
    */
    throw "TODO: reconstruct 0x2cb2c20";
}
// XP2 pending 0x2cb2c50
int32 GameCore::Lua::IGame::lGetHeroesManager(lua_State * L) {
    /* XP2 assembly
    0x2cb2c50: push   rbx
    0x2cb2c51: mov    rbx,rdi
    0x2cb2c54: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2c59: test   rax,rax
    0x2cb2c5c: je     2cb2c75
    0x2cb2c5e: call   1f297a0 <GameCore::Game::HeroesManager::Edit()@plt>
    0x2cb2c63: mov    rdi,rbx
    0x2cb2c66: mov    rsi,rax
    0x2cb2c69: call   1f4c1e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>::Push(lua_State*, GameCore::Game::HeroesManager*)@plt>
    0x2cb2c6e: mov    eax,0x1
    0x2cb2c73: pop    rbx
    0x2cb2c74: ret
    0x2cb2c75: xor    eax,eax
    0x2cb2c77: pop    rbx
    0x2cb2c78: ret
    */
    throw "TODO: reconstruct 0x2cb2c50";
}
// XP2 pending 0x2cb3d10
int32 GameCore::Lua::IGame::lGetRandomSeed(lua_State * L) {
    /* XP2 assembly
    0x2cb3d10: mov    rsi,QWORD PTR [rip+0xe6e079]        # 3b21d90 <GameCore::Game::Instance::GetRandomSeed() const+0xe6c9f0>
    0x2cb3d17: xor    edx,edx
    0x2cb3d19: jmp    1f2cfe0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3d10";
}
// XP2 pending 0x2cb3d20
int32 GameCore::Lua::IGame::lSetRandomSeed(lua_State * L) {
    /* XP2 assembly
    0x2cb3d20: mov    rsi,QWORD PTR [rip+0xe5e849]        # 3b12570 <GameCore::Game::Instance::SetRandomSeed(unsigned int)+0xe5d170>
    0x2cb3d27: xor    edx,edx
    0x2cb3d29: jmp    1e49150 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<unsigned int>(lua_State*, void (GameCore::Game::Instance::*)(unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2cb3d20";
}
// XP2 pending 0x2cb2c80
int32 GameCore::Lua::IGame::lGetRandNum(lua_State * L) {
    /* XP2 assembly
    0x2cb2c80: push   rbp
    0x2cb2c81: push   r14
    0x2cb2c83: push   rbx
    0x2cb2c84: mov    rbx,rdi
    0x2cb2c87: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2c8c: mov    r14,rax
    0x2cb2c8f: mov    esi,0x1
    0x2cb2c94: mov    rdi,rbx
    0x2cb2c97: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2c9c: mov    ebp,eax
    0x2cb2c9e: mov    esi,0x2
    0x2cb2ca3: mov    rdi,rbx
    0x2cb2ca6: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb2cab: xor    esi,esi
    0x2cb2cad: test   r14,r14
    0x2cb2cb0: je     2cb2cca
    0x2cb2cb2: movzx  ecx,bp
    0x2cb2cb5: test   ecx,ecx
    0x2cb2cb7: je     2cb2cca
    0x2cb2cb9: movzx  esi,bp
    0x2cb2cbc: mov    rdi,r14
    0x2cb2cbf: mov    rdx,rax
    0x2cb2cc2: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x2cb2cc7: movzx  esi,ax
    0x2cb2cca: mov    rdi,rbx
    0x2cb2ccd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb2cd2: mov    eax,0x1
    0x2cb2cd7: pop    rbx
    0x2cb2cd8: pop    r14
    0x2cb2cda: pop    rbp
    0x2cb2cdb: ret
    */
    throw "TODO: reconstruct 0x2cb2c80";
}
// XP2 pending 0x2cb3d30
int32 GameCore::Lua::IGame::lIsAllowStrategicCommands(lua_State * L) {
    /* XP2 assembly
    0x2cb3d30: mov    rsi,QWORD PTR [rip+0xe60fb1]        # 3b14ce8 <GameCore::Game::Instance::IsAllowStrategicCommands(GameCore::PlayerTypes)+0x14b3008>
    0x2cb3d37: xor    edx,edx
    0x2cb3d39: jmp    1f8dee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cb3d30";
}
// XP2 pending 0x2cb3d40
int32 GameCore::Lua::IGame::lIsAllowTacticalCommands(lua_State * L) {
    /* XP2 assembly
    0x2cb3d40: mov    rsi,QWORD PTR [rip+0xe69149]        # 3b1ce90 <GameCore::Game::Instance::IsAllowTacticalCommands(GameCore::PlayerTypes)+0x14bb1a0>
    0x2cb3d47: xor    edx,edx
    0x2cb3d49: jmp    1f8dee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cb3d40";
}
// XP2 pending 0x2cb2ce0
int32 GameCore::Lua::IGame::lGetPhaseName(lua_State * L) {
    /* XP2 assembly
    0x2cb2ce0: push   rbx
    0x2cb2ce1: mov    rbx,rdi
    0x2cb2ce4: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2ce9: mov    rdi,rax
    0x2cb2cec: call   1fb9370 <GameCore::Game::Instance::GetCurrentTurnPhaseName() const@plt>
    0x2cb2cf1: test   rax,rax
    0x2cb2cf4: je     2cb2d08
    0x2cb2cf6: mov    rdi,rbx
    0x2cb2cf9: mov    rsi,rax
    0x2cb2cfc: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb2d01: mov    eax,0x1
    0x2cb2d06: pop    rbx
    0x2cb2d07: ret
    0x2cb2d08: xor    eax,eax
    0x2cb2d0a: pop    rbx
    0x2cb2d0b: ret
    */
    throw "TODO: reconstruct 0x2cb2ce0";
}
// XP2 pending 0x2cb3d50
int32 GameCore::Lua::IGame::lGetCurrentTurnPhase(lua_State * L) {
    /* XP2 assembly
    0x2cb3d50: mov    rsi,QWORD PTR [rip+0xe61609]        # 3b15360 <GameCore::Game::Instance::GetCurrentTurnPhase() const+0x14b3690>
    0x2cb3d57: xor    edx,edx
    0x2cb3d59: jmp    1f8e880 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3d50";
}
// XP2 pending 0x2cb3d60
int32 GameCore::Lua::IGame::lGetCurrentTurnPhaseName(lua_State * L) {
    /* XP2 assembly
    0x2cb3d60: mov    rsi,QWORD PTR [rip+0xe66271]        # 3b19fd8 <GameCore::Game::Instance::GetCurrentTurnPhaseName() const+0x14b82d8>
    0x2cb3d67: xor    edx,edx
    0x2cb3d69: jmp    1fb0d00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3d60";
}
// XP2 pending 0x2cb3d70
int32 GameCore::Lua::IGame::lGetCurrentTurnSegment(lua_State * L) {
    /* XP2 assembly
    0x2cb3d70: mov    rsi,QWORD PTR [rip+0xe6b291]        # 3b1f008 <GameCore::Game::Instance::GetCurrentTurnSegment() const+0x14bd2f8>
    0x2cb3d77: xor    edx,edx
    0x2cb3d79: jmp    1ed6310 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<GameCore::TurnSegmentTypes>(lua_State*, GameCore::TurnSegmentTypes (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3d70";
}
// XP2 pending 0x2cb3d80
int32 GameCore::Lua::IGame::lGetCurrentTurnSegmentName(lua_State * L) {
    /* XP2 assembly
    0x2cb3d80: mov    rsi,QWORD PTR [rip+0xe6de61]        # 3b21be8 <GameCore::Game::Instance::GetCurrentTurnSegmentName() const+0x14bfec8>
    0x2cb3d87: xor    edx,edx
    0x2cb3d89: jmp    1fb0d00 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Game::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cb3d80";
}
// XP2 pending 0x2cb2d40
int32 GameCore::Lua::IGame::lGetGameDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x2cb2d40: push   rbx
    0x2cb2d41: mov    rbx,rdi
    0x2cb2d44: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2d49: test   rax,rax
    0x2cb2d4c: je     2cb2d65
    0x2cb2d4e: call   1ed7040 <GameCore::Game::DiplomaticRelations::Edit()@plt>
    0x2cb2d53: mov    rdi,rbx
    0x2cb2d56: mov    rsi,rax
    0x2cb2d59: call   1f8ad70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::Push(lua_State*, GameCore::Game::DiplomaticRelations*)@plt>
    0x2cb2d5e: mov    eax,0x1
    0x2cb2d63: pop    rbx
    0x2cb2d64: ret
    0x2cb2d65: xor    eax,eax
    0x2cb2d67: pop    rbx
    0x2cb2d68: ret
    */
    throw "TODO: reconstruct 0x2cb2d40";
}
// XP2 pending 0x2cb2d70
int32 GameCore::Lua::IGame::lRetirePlayer(lua_State * L) {
    /* XP2 assembly
    0x2cb2d70: push   rbp
    0x2cb2d71: push   rbx
    0x2cb2d72: push   rax
    0x2cb2d73: mov    rbp,rdi
    0x2cb2d76: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2d7b: mov    rbx,rax
    0x2cb2d7e: test   rbx,rbx
    0x2cb2d81: je     2cb2da9
    0x2cb2d83: mov    esi,0x1
    0x2cb2d88: mov    rdi,rbp
    0x2cb2d8b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2d90: mov    ebp,eax
    0x2cb2d92: cmp    ebp,0xffffffff
    0x2cb2d95: je     2cb2da9
    0x2cb2d97: mov    rdi,rbx
    0x2cb2d9a: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb2d9f: mov    rdi,rax
    0x2cb2da2: mov    esi,ebp
    0x2cb2da4: call   1f9f4b0 <GameCore::Game::VictoryManager::RetirePlayer(GameCore::PlayerTypes)@plt>
    0x2cb2da9: xor    eax,eax
    0x2cb2dab: add    rsp,0x8
    0x2cb2daf: pop    rbx
    0x2cb2db0: pop    rbp
    0x2cb2db1: ret
    */
    throw "TODO: reconstruct 0x2cb2d70";
}
// XP2 pending 0x2cb2dc0
int32 GameCore::Lua::IGame::lIsVictoryEnabled(lua_State * L) {
    /* XP2 assembly
    0x2cb2dc0: push   rbp
    0x2cb2dc1: push   rbx
    0x2cb2dc2: push   rax
    0x2cb2dc3: mov    rbx,rdi
    0x2cb2dc6: mov    esi,0x1
    0x2cb2dcb: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb2dd0: cmp    eax,0x4
    0x2cb2dd3: je     2cb2deb
    0x2cb2dd5: cmp    eax,0x3
    0x2cb2dd8: jne    2cb2e04
    0x2cb2dda: mov    esi,0x1
    0x2cb2ddf: mov    rdi,rbx
    0x2cb2de2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2de7: mov    ebp,eax
    0x2cb2de9: jmp    2cb2e1a
    0x2cb2deb: mov    esi,0x1
    0x2cb2df0: mov    rdi,rbx
    0x2cb2df3: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb2df8: mov    rdi,rax
    0x2cb2dfb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb2e00: mov    ebp,eax
    0x2cb2e02: jmp    2cb2e1a
    0x2cb2e04: lea    rsi,[rip+0x25a40b]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb2e0b: xor    eax,eax
    0x2cb2e0d: mov    rdi,rbx
    0x2cb2e10: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb2e15: mov    ebp,0xffffffff
    0x2cb2e1a: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2e1f: mov    rdi,rax
    0x2cb2e22: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb2e27: mov    rdi,rax
    0x2cb2e2a: mov    esi,ebp
    0x2cb2e2c: call   1ef1710 <GameCore::Game::VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes) const@plt>
    0x2cb2e31: movzx  esi,al
    0x2cb2e34: mov    rdi,rbx
    0x2cb2e37: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb2e3c: mov    eax,0x1
    0x2cb2e41: add    rsp,0x8
    0x2cb2e45: pop    rbx
    0x2cb2e46: pop    rbp
    0x2cb2e47: ret
    */
    throw "TODO: reconstruct 0x2cb2dc0";
}
// XP2 pending 0x2cb2e50
int32 GameCore::Lua::IGame::lIsDefeatEnabled(lua_State * L) {
    /* XP2 assembly
    0x2cb2e50: push   rbp
    0x2cb2e51: push   rbx
    0x2cb2e52: push   rax
    0x2cb2e53: mov    rbx,rdi
    0x2cb2e56: mov    esi,0x1
    0x2cb2e5b: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb2e60: cmp    eax,0x4
    0x2cb2e63: je     2cb2e7b
    0x2cb2e65: cmp    eax,0x3
    0x2cb2e68: jne    2cb2e94
    0x2cb2e6a: mov    esi,0x1
    0x2cb2e6f: mov    rdi,rbx
    0x2cb2e72: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2e77: mov    ebp,eax
    0x2cb2e79: jmp    2cb2eaa
    0x2cb2e7b: mov    esi,0x1
    0x2cb2e80: mov    rdi,rbx
    0x2cb2e83: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb2e88: mov    rdi,rax
    0x2cb2e8b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb2e90: mov    ebp,eax
    0x2cb2e92: jmp    2cb2eaa
    0x2cb2e94: lea    rsi,[rip+0x25a37b]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb2e9b: xor    eax,eax
    0x2cb2e9d: mov    rdi,rbx
    0x2cb2ea0: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb2ea5: mov    ebp,0xffffffff
    0x2cb2eaa: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2eaf: mov    rdi,rax
    0x2cb2eb2: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb2eb7: mov    rdi,rax
    0x2cb2eba: mov    esi,ebp
    0x2cb2ebc: call   1e59730 <GameCore::Game::VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes) const@plt>
    0x2cb2ec1: movzx  esi,al
    0x2cb2ec4: mov    rdi,rbx
    0x2cb2ec7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb2ecc: mov    eax,0x1
    0x2cb2ed1: add    rsp,0x8
    0x2cb2ed5: pop    rbx
    0x2cb2ed6: pop    rbp
    0x2cb2ed7: ret
    */
    throw "TODO: reconstruct 0x2cb2e50";
}
// XP2 pending 0x2cb2ee0
int32 GameCore::Lua::IGame::lGetDefeatRequirements(lua_State * L) {
    /* XP2 assembly
    0x2cb2ee0: push   rbp
    0x2cb2ee1: push   r14
    0x2cb2ee3: push   rbx
    0x2cb2ee4: sub    rsp,0x10
    0x2cb2ee8: mov    rbx,rdi
    0x2cb2eeb: mov    esi,0x1
    0x2cb2ef0: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb2ef5: mov    r14d,eax
    0x2cb2ef8: mov    esi,0x2
    0x2cb2efd: mov    rdi,rbx
    0x2cb2f00: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb2f05: cmp    eax,0x4
    0x2cb2f08: je     2cb2f20
    0x2cb2f0a: cmp    eax,0x3
    0x2cb2f0d: jne    2cb2f39
    0x2cb2f0f: mov    esi,0x2
    0x2cb2f14: mov    rdi,rbx
    0x2cb2f17: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2f1c: mov    ebp,eax
    0x2cb2f1e: jmp    2cb2f4f
    0x2cb2f20: mov    esi,0x2
    0x2cb2f25: mov    rdi,rbx
    0x2cb2f28: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb2f2d: mov    rdi,rax
    0x2cb2f30: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb2f35: mov    ebp,eax
    0x2cb2f37: jmp    2cb2f4f
    0x2cb2f39: lea    rsi,[rip+0x25a2d6]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb2f40: xor    eax,eax
    0x2cb2f42: mov    rdi,rbx
    0x2cb2f45: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb2f4a: mov    ebp,0xffffffff
    0x2cb2f4f: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb2f54: mov    rdi,rax
    0x2cb2f57: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb2f5c: mov    rdi,rsp
    0x2cb2f5f: mov    rsi,rax
    0x2cb2f62: mov    edx,ebp
    0x2cb2f64: mov    ecx,r14d
    0x2cb2f67: call   1e01d90 <GameCore::Game::VictoryManager::GetDefeatRequirements(GameCore::DefeatTypes, GameCore::PlayerTypes)@plt>
    0x2cb2f6c: mov    rdi,QWORD PTR [rsp]
    0x2cb2f70: test   rdi,rdi
    0x2cb2f73: je     2cb2f7f
    0x2cb2f75: mov    rax,QWORD PTR [rdi]
    0x2cb2f78: call   QWORD PTR [rax+0x28]
    0x2cb2f7b: mov    esi,eax
    0x2cb2f7d: jmp    2cb2f84
    0x2cb2f7f: mov    esi,0xffffffff
    0x2cb2f84: mov    rdi,rbx
    0x2cb2f87: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb2f8c: mov    rdi,rsp
    0x2cb2f8f: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2cb2f94: mov    eax,0x1
    0x2cb2f99: add    rsp,0x10
    0x2cb2f9d: pop    rbx
    0x2cb2f9e: pop    r14
    0x2cb2fa0: pop    rbp
    0x2cb2fa1: ret
    0x2cb2fa2: mov    rbx,rax
    0x2cb2fa5: mov    rdi,rsp
    0x2cb2fa8: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2cb2fad: mov    rdi,rbx
    0x2cb2fb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb2ee0";
}
// XP2 pending 0x2cb2fc0
int32 GameCore::Lua::IGame::lGetVictoryRequirements(lua_State * L) {
    /* XP2 assembly
    0x2cb2fc0: push   rbp
    0x2cb2fc1: push   r14
    0x2cb2fc3: push   rbx
    0x2cb2fc4: sub    rsp,0x10
    0x2cb2fc8: mov    rbx,rdi
    0x2cb2fcb: mov    esi,0x1
    0x2cb2fd0: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb2fd5: mov    r14d,eax
    0x2cb2fd8: mov    esi,0x2
    0x2cb2fdd: mov    rdi,rbx
    0x2cb2fe0: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb2fe5: cmp    eax,0x4
    0x2cb2fe8: je     2cb3000
    0x2cb2fea: cmp    eax,0x3
    0x2cb2fed: jne    2cb3019
    0x2cb2fef: mov    esi,0x2
    0x2cb2ff4: mov    rdi,rbx
    0x2cb2ff7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2ffc: mov    ebp,eax
    0x2cb2ffe: jmp    2cb302f
    0x2cb3000: mov    esi,0x2
    0x2cb3005: mov    rdi,rbx
    0x2cb3008: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb300d: mov    rdi,rax
    0x2cb3010: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb3015: mov    ebp,eax
    0x2cb3017: jmp    2cb302f
    0x2cb3019: lea    rsi,[rip+0x25a1f6]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb3020: xor    eax,eax
    0x2cb3022: mov    rdi,rbx
    0x2cb3025: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb302a: mov    ebp,0xffffffff
    0x2cb302f: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb3034: mov    rdi,rax
    0x2cb3037: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb303c: mov    rdi,rsp
    0x2cb303f: mov    rsi,rax
    0x2cb3042: mov    edx,ebp
    0x2cb3044: mov    ecx,r14d
    0x2cb3047: call   1ee1fa0 <GameCore::Game::VictoryManager::GetVictoryRequirements(GameCore::VictoryTypes, GameCore::TeamTypes)@plt>
    0x2cb304c: mov    rdi,QWORD PTR [rsp]
    0x2cb3050: test   rdi,rdi
    0x2cb3053: je     2cb305f
    0x2cb3055: mov    rax,QWORD PTR [rdi]
    0x2cb3058: call   QWORD PTR [rax+0x28]
    0x2cb305b: mov    esi,eax
    0x2cb305d: jmp    2cb3064
    0x2cb305f: mov    esi,0xffffffff
    0x2cb3064: mov    rdi,rbx
    0x2cb3067: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb306c: mov    rdi,rsp
    0x2cb306f: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2cb3074: mov    eax,0x1
    0x2cb3079: add    rsp,0x10
    0x2cb307d: pop    rbx
    0x2cb307e: pop    r14
    0x2cb3080: pop    rbp
    0x2cb3081: ret
    0x2cb3082: mov    rbx,rax
    0x2cb3085: mov    rdi,rsp
    0x2cb3088: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2cb308d: mov    rdi,rbx
    0x2cb3090: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb2fc0";
}
// XP2 pending 0x2cb30a0
int32 GameCore::Lua::IGame::lGetWinningTeam(lua_State * L) {
    /* XP2 assembly
    0x2cb30a0: push   rbp
    0x2cb30a1: push   r14
    0x2cb30a3: push   rbx
    0x2cb30a4: mov    rbx,rdi
    0x2cb30a7: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb30ac: mov    rdi,rax
    0x2cb30af: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb30b4: mov    rdi,rax
    0x2cb30b7: call   1f06c10 <GameCore::Game::VictoryManager::GetWinningTeam() const@plt>
    0x2cb30bc: mov    ebp,eax
    0x2cb30be: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb30c3: mov    rdi,rax
    0x2cb30c6: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb30cb: mov    rdi,rax
    0x2cb30ce: call   1eaf3c0 <GameCore::Game::VictoryManager::GetWinningVictoryType() const@plt>
    0x2cb30d3: mov    r14d,eax
    0x2cb30d6: cmp    ebp,0xffffffff
    0x2cb30d9: je     2cb3116
    0x2cb30db: mov    rax,QWORD PTR [rbx+0x48]
    0x2cb30df: add    rax,0x20
    0x2cb30e3: cmp    rax,QWORD PTR [rbx+0x58]
    0x2cb30e7: jbe    2cb30fa
    0x2cb30e9: lea    rdi,[rbx+0x18]
    0x2cb30ed: mov    edx,0x2
    0x2cb30f2: mov    rsi,rbx
    0x2cb30f5: call   1f90610 <hks::CallStack::growApiStack(lua_State*, int)@plt>
    0x2cb30fa: mov    rdi,rbx
    0x2cb30fd: mov    esi,ebp
    0x2cb30ff: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb3104: mov    rdi,rbx
    0x2cb3107: mov    esi,r14d
    0x2cb310a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb310f: mov    eax,0x2
    0x2cb3114: jmp    2cb3118
    0x2cb3116: xor    eax,eax
    0x2cb3118: pop    rbx
    0x2cb3119: pop    r14
    0x2cb311b: pop    rbp
    0x2cb311c: ret
    */
    throw "TODO: reconstruct 0x2cb30a0";
}
// XP2 pending 0x2cb3120
int32 GameCore::Lua::IGame::lGetVictoryProgressForTeam(lua_State * L) {
    /* XP2 assembly
    0x2cb3120: push   rbp
    0x2cb3121: push   r14
    0x2cb3123: push   rbx
    0x2cb3124: sub    rsp,0x10
    0x2cb3128: mov    rbx,rdi
    0x2cb312b: mov    esi,0x1
    0x2cb3130: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cb3135: mov    esi,0x1
    0x2cb313a: mov    rdi,rbx
    0x2cb313d: test   eax,eax
    0x2cb313f: je     2cb314b
    0x2cb3141: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb3146: mov    r14d,eax
    0x2cb3149: jmp    2cb3185
    0x2cb314b: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2cb3150: test   eax,eax
    0x2cb3152: je     2cb316e
    0x2cb3154: mov    esi,0x1
    0x2cb3159: mov    rdi,rbx
    0x2cb315c: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb3161: mov    rdi,rax
    0x2cb3164: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cb3169: mov    r14d,eax
    0x2cb316c: jmp    2cb3185
    0x2cb316e: lea    rsi,[rip+0x25a0a1]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb3175: xor    eax,eax
    0x2cb3177: mov    rdi,rbx
    0x2cb317a: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb317f: mov    r14d,0xffffffff
    0x2cb3185: mov    esi,0x2
    0x2cb318a: mov    rdi,rbx
    0x2cb318d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb3192: mov    ebp,eax
    0x2cb3194: mov    DWORD PTR [rsp+0xc],0x0
    0x2cb319c: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb31a4: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb31a9: mov    rdi,rax
    0x2cb31ac: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb31b1: lea    rcx,[rsp+0xc]
    0x2cb31b6: lea    r8,[rsp+0x8]
    0x2cb31bb: mov    rdi,rax
    0x2cb31be: mov    esi,ebp
    0x2cb31c0: mov    edx,r14d
    0x2cb31c3: call   1f96f60 <GameCore::Game::VictoryManager::GetVictoryProgress(GameCore::TeamTypes, GameCore::VictoryTypes, int&, int&) const@plt>
    0x2cb31c8: mov    ecx,eax
    0x2cb31ca: xor    eax,eax
    0x2cb31cc: test   cl,cl
    0x2cb31ce: je     2cb31fc
    0x2cb31d0: mov    eax,DWORD PTR [rsp+0x8]
    0x2cb31d4: test   eax,eax
    0x2cb31d6: je     2cb31ec
    0x2cb31d8: cvtsi2ss xmm0,DWORD PTR [rsp+0xc]
    0x2cb31de: cvtsi2ss xmm1,eax
    0x2cb31e2: divss  xmm0,xmm1
    0x2cb31e6: cvtss2sd xmm0,xmm0
    0x2cb31ea: jmp    2cb31ef
    0x2cb31ec: xorps  xmm0,xmm0
    0x2cb31ef: mov    rdi,rbx
    0x2cb31f2: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cb31f7: mov    eax,0x1
    0x2cb31fc: add    rsp,0x10
    0x2cb3200: pop    rbx
    0x2cb3201: pop    r14
    0x2cb3203: pop    rbp
    0x2cb3204: ret
    */
    throw "TODO: reconstruct 0x2cb3120";
}
// XP2 pending 0x2cb3210
int32 GameCore::Lua::IGame::lSetWinningTeam(lua_State * L) {
    /* XP2 assembly
    0x2cb3210: push   rbp
    0x2cb3211: push   r14
    0x2cb3213: push   rbx
    0x2cb3214: mov    rbp,rdi
    0x2cb3217: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb321c: mov    rbx,rax
    0x2cb321f: test   rbx,rbx
    0x2cb3222: je     2cb325e
    0x2cb3224: mov    esi,0x1
    0x2cb3229: mov    rdi,rbp
    0x2cb322c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb3231: mov    r14d,eax
    0x2cb3234: mov    esi,0x2
    0x2cb3239: mov    rdi,rbp
    0x2cb323c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb3241: mov    ebp,eax
    0x2cb3243: cmp    r14d,0xffffffff
    0x2cb3247: je     2cb325e
    0x2cb3249: mov    rdi,rbx
    0x2cb324c: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x2cb3251: mov    rdi,rax
    0x2cb3254: mov    esi,r14d
    0x2cb3257: mov    edx,ebp
    0x2cb3259: call   1f47730 <GameCore::Game::VictoryManager::SetWinningTeam(GameCore::TeamTypes, GameCore::VictoryTypes)@plt>
    0x2cb325e: xor    eax,eax
    0x2cb3260: pop    rbx
    0x2cb3261: pop    r14
    0x2cb3263: pop    rbp
    0x2cb3264: ret
    */
    throw "TODO: reconstruct 0x2cb3210";
}
// XP2 pending 0x2cb3270
int32 GameCore::Lua::IGame::lGetPlayers(lua_State * L) {
    /* XP2 assembly
    0x2cb3270: push   rbp
    0x2cb3271: push   r15
    0x2cb3273: push   r14
    0x2cb3275: push   r13
    0x2cb3277: push   r12
    0x2cb3279: push   rbx
    0x2cb327a: sub    rsp,0x18
    0x2cb327e: mov    r13,rdi
    0x2cb3281: mov    esi,0x1
    0x2cb3286: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cb328b: test   eax,eax
    0x2cb328d: je     2cb3468
    0x2cb3293: lea    rdx,[rip+0x180f47]        # 2e341e1 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x401>
    0x2cb329a: mov    esi,0x1
    0x2cb329f: mov    rdi,r13
    0x2cb32a2: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb32a7: mov    ebp,0xffffffff
    0x2cb32ac: mov    esi,0xffffffff
    0x2cb32b1: mov    rdi,r13
    0x2cb32b4: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cb32b9: mov    r15d,0xffffffff
    0x2cb32bf: test   eax,eax
    0x2cb32c1: je     2cb32d4
    0x2cb32c3: mov    esi,0xffffffff
    0x2cb32c8: mov    rdi,r13
    0x2cb32cb: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb32d0: movzx  r15d,al
    0x2cb32d4: lea    rdx,[rip+0x2d5a15]        # 2f88cf0 <GameSummaryRepository_CurrentVersion+0x1680>
    0x2cb32db: mov    esi,0x1
    0x2cb32e0: mov    rdi,r13
    0x2cb32e3: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb32e8: mov    esi,0xffffffff
    0x2cb32ed: mov    rdi,r13
    0x2cb32f0: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cb32f5: test   eax,eax
    0x2cb32f7: je     2cb3309
    0x2cb32f9: mov    esi,0xffffffff
    0x2cb32fe: mov    rdi,r13
    0x2cb3301: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb3306: movzx  ebp,al
    0x2cb3309: mov    DWORD PTR [rsp+0x4],ebp
    0x2cb330d: lea    rdx,[rip+0x27ca2f]        # 2f2fd43 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x423>
    0x2cb3314: mov    esi,0x1
    0x2cb3319: mov    rdi,r13
    0x2cb331c: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb3321: mov    r12d,0xffffffff
    0x2cb3327: mov    esi,0xffffffff
    0x2cb332c: mov    rdi,r13
    0x2cb332f: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cb3334: mov    ebp,0xffffffff
    0x2cb3339: test   eax,eax
    0x2cb333b: je     2cb334d
    0x2cb333d: mov    esi,0xffffffff
    0x2cb3342: mov    rdi,r13
    0x2cb3345: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb334a: movzx  ebp,al
    0x2cb334d: lea    rdx,[rip+0x259eb0]        # 2f0d204 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3b4>
    0x2cb3354: mov    esi,0x1
    0x2cb3359: mov    rdi,r13
    0x2cb335c: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb3361: mov    esi,0xffffffff
    0x2cb3366: mov    rdi,r13
    0x2cb3369: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cb336e: test   eax,eax
    0x2cb3370: je     2cb3383
    0x2cb3372: mov    esi,0xffffffff
    0x2cb3377: mov    rdi,r13
    0x2cb337a: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb337f: movzx  r12d,al
    0x2cb3383: lea    rdx,[rip+0x2af45d]        # 2f627e7 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x207>
    0x2cb338a: mov    esi,0x1
    0x2cb338f: mov    rdi,r13
    0x2cb3392: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb3397: mov    ebx,0xffffffff
    0x2cb339c: mov    esi,0xffffffff
    0x2cb33a1: mov    rdi,r13
    0x2cb33a4: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cb33a9: mov    r14d,0xffffffff
    0x2cb33af: test   eax,eax
    0x2cb33b1: je     2cb33c4
    0x2cb33b3: mov    esi,0xffffffff
    0x2cb33b8: mov    rdi,r13
    0x2cb33bb: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb33c0: movzx  r14d,al
    0x2cb33c4: lea    rdx,[rip+0x1e7493]        # 2e9a85e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x512e>
    0x2cb33cb: mov    esi,0x1
    0x2cb33d0: mov    rdi,r13
    0x2cb33d3: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cb33d8: mov    esi,0xffffffff
    0x2cb33dd: mov    rdi,r13
    0x2cb33e0: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x2cb33e5: test   eax,eax
    0x2cb33e7: je     2cb33f9
    0x2cb33e9: mov    esi,0xffffffff
    0x2cb33ee: mov    rdi,r13
    0x2cb33f1: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb33f6: movzx  ebx,al
    0x2cb33f9: mov    ecx,DWORD PTR [rsp+0x4]
    0x2cb33fd: mov    eax,ecx
    0x2cb33ff: and    eax,r15d
    0x2cb3402: cmp    eax,0xffffffff
    0x2cb3405: sete   al
    0x2cb3408: cmp    r15d,0x1
    0x2cb340c: sete   r15b
    0x2cb3410: or     r15b,al
    0x2cb3413: cmp    ecx,0x1
    0x2cb3416: sete   cl
    0x2cb3419: or     cl,al
    0x2cb341b: mov    BYTE PTR [rsp],cl
    0x2cb341e: mov    eax,r12d
    0x2cb3421: and    eax,ebp
    0x2cb3423: cmp    eax,0xffffffff
    0x2cb3426: sete   al
    0x2cb3429: cmp    ebp,0x1
    0x2cb342c: sete   cl
    0x2cb342f: or     cl,al
    0x2cb3431: mov    BYTE PTR [rsp+0x4],cl
    0x2cb3435: cmp    r12d,0x1
    0x2cb3439: sete   cl
    0x2cb343c: or     cl,al
    0x2cb343e: mov    BYTE PTR [rsp+0x3],cl
    0x2cb3442: mov    eax,ebx
    0x2cb3444: and    eax,r14d
    0x2cb3447: cmp    eax,0xffffffff
    0x2cb344a: sete   al
    0x2cb344d: cmp    r14d,0x1
    0x2cb3451: sete   cl
    0x2cb3454: or     cl,al
    0x2cb3456: mov    BYTE PTR [rsp+0x2],cl
    0x2cb345a: cmp    ebx,0x1
    0x2cb345d: sete   cl
    0x2cb3460: or     cl,al
    0x2cb3462: mov    BYTE PTR [rsp+0x1],cl
    0x2cb3466: jmp    2cb3483
    0x2cb3468: mov    BYTE PTR [rsp+0x1],0x1
    0x2cb346d: mov    BYTE PTR [rsp+0x2],0x1
    0x2cb3472: mov    BYTE PTR [rsp+0x3],0x1
    0x2cb3477: mov    BYTE PTR [rsp+0x4],0x1
    0x2cb347c: mov    BYTE PTR [rsp],0x1
    0x2cb3480: mov    r15b,0x1
    0x2cb3483: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb3488: lea    rsi,[rip+0x23de71]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x2cb348f: mov    rdi,r13
    0x2cb3492: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb3497: mov    rdi,r13
    0x2cb349a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb349f: mov    DWORD PTR [rsp+0xc],eax
    0x2cb34a3: xor    esi,esi
    0x2cb34a5: xor    edx,edx
    0x2cb34a7: mov    rdi,r13
    0x2cb34aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb34af: mov    QWORD PTR [rsp+0x10],r13
    0x2cb34b4: mov    rdi,r13
    0x2cb34b7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb34bc: mov    DWORD PTR [rsp+0x8],eax
    0x2cb34c0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cb34c5: mov    rdi,rax
    0x2cb34c8: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2cb34cd: mov    rbx,rax
    0x2cb34d0: mov    rdi,rbx
    0x2cb34d3: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cb34d8: mov    rbp,rax
    0x2cb34db: mov    rdi,rbx
    0x2cb34de: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cb34e3: mov    r12,rax
    0x2cb34e6: cmp    rbp,r12
    0x2cb34e9: mov    bl,BYTE PTR [rsp]
    0x2cb34ec: je     2cb359d
    0x2cb34f2: mov    r13d,0x1
    0x2cb34f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cb3500: mov    r14,QWORD PTR [rbp+0x0]
    0x2cb3504: mov    rdi,r14
    0x2cb3507: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2cb350c: mov    ecx,r15d
    0x2cb350f: test   al,al
    0x2cb3511: jne    2cb3515
    0x2cb3513: mov    ecx,ebx
    0x2cb3515: cmp    cl,0x1
    0x2cb3518: jne    2cb3590
    0x2cb351a: mov    rdi,r14
    0x2cb351d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2cb3522: movzx  ecx,BYTE PTR [rsp+0x4]
    0x2cb3527: test   al,al
    0x2cb3529: jne    2cb3530
    0x2cb352b: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2cb3530: cmp    cl,0x1
    0x2cb3533: jne    2cb3590
    0x2cb3535: mov    rdi,r14
    0x2cb3538: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2cb353d: movzx  ecx,BYTE PTR [rsp+0x2]
    0x2cb3542: test   al,al
    0x2cb3544: jne    2cb354b
    0x2cb3546: movzx  ecx,BYTE PTR [rsp+0x1]
    0x2cb354b: cmp    cl,0x1
    0x2cb354e: jne    2cb3590
    0x2cb3550: mov    rdi,r14
    0x2cb3553: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cb3558: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cb355d: mov    rdi,rbx
    0x2cb3560: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb3564: mov    edx,eax
    0x2cb3566: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cb356b: mov    rdi,rbx
    0x2cb356e: movzx  ebx,BYTE PTR [rsp]
    0x2cb3572: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb3576: mov    edx,r13d
    0x2cb3579: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb357e: add    r13d,0x1
    0x2cb3582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb3590: add    rbp,0x8
    0x2cb3594: cmp    r12,rbp
    0x2cb3597: jne    2cb3500
    0x2cb359d: mov    eax,0x1
    0x2cb35a2: add    rsp,0x18
    0x2cb35a6: pop    rbx
    0x2cb35a7: pop    r12
    0x2cb35a9: pop    r13
    0x2cb35ab: pop    r14
    0x2cb35ad: pop    r15
    0x2cb35af: pop    rbp
    0x2cb35b0: ret
    */
    throw "TODO: reconstruct 0x2cb3270";
}
// XP2 pending 0x2cb35c0
int32 GameCore::Lua::IGame::lWriteHistoryLog(lua_State * L) {
    /* XP2 assembly
    0x2cb35c0: xor    eax,eax
    0x2cb35c2: ret
    */
    throw "TODO: reconstruct 0x2cb35c0";
}
// XP2 pending 0x2cb35d0
int32 GameCore::Lua::IGame::lAddWorldViewText(lua_State * L) {
    /* XP2 assembly
    0x2cb35d0: push   rbp
    0x2cb35d1: push   r15
    0x2cb35d3: push   r14
    0x2cb35d5: push   rbx
    0x2cb35d6: sub    rsp,0x188
    0x2cb35dd: mov    rbx,rdi
    0x2cb35e0: mov    esi,0x1
    0x2cb35e5: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cb35ea: test   eax,eax
    0x2cb35ec: je     2cb386d
    0x2cb35f2: lea    rbp,[rsp+0x40]
    0x2cb35f7: mov    rdi,rbp
    0x2cb35fa: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2cb35ff: mov    esi,0x1
    0x2cb3604: mov    rdi,rbx
    0x2cb3607: mov    rdx,rbp
    0x2cb360a: call   1f40030 <Lua::Details::TableToTypedVariantMap(lua_State*, int, Data::TypedVariantVectorMap*)@plt>
    0x2cb360f: lea    rdi,[rsp+0x40]
    0x2cb3614: mov    esi,0x31d11b29
    0x2cb3619: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb361e: mov    rdi,rax
    0x2cb3621: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb3626: mov    r14d,eax
    0x2cb3629: lea    rdi,[rsp+0x40]
    0x2cb362e: mov    esi,0x8684ebc7
    0x2cb3633: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3638: mov    rdi,rax
    0x2cb363b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2cb3640: mov    r15,rax
    0x2cb3643: lea    rdi,[rsp+0x8]
    0x2cb3648: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cb364d: lea    rdi,[rsp+0x40]
    0x2cb3652: mov    esi,0x1d5666bb
    0x2cb3657: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb365c: mov    rdi,rax
    0x2cb365f: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb3664: mov    DWORD PTR [rsp+0x8],eax
    0x2cb3668: lea    rdi,[rsp+0x40]
    0x2cb366d: mov    esi,0x6a51562d
    0x2cb3672: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3677: mov    rdi,rax
    0x2cb367a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb367f: mov    DWORD PTR [rsp+0xc],eax
    0x2cb3683: lea    rdi,[rsp+0x40]
    0x2cb3688: mov    esi,0xe12cbf2f
    0x2cb368d: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3692: mov    rdi,rax
    0x2cb3695: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb369a: lea    rdi,[rsp+0x40]
    0x2cb369f: mov    esi,0xe12cbf2f
    0x2cb36a4: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb36a9: mov    rdi,rax
    0x2cb36ac: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb36b1: xor    ebp,ebp
    0x2cb36b3: cmp    eax,0x2
    0x2cb36b6: ja     2cb36d1
    0x2cb36b8: lea    rdi,[rsp+0x40]
    0x2cb36bd: mov    esi,0xe12cbf2f
    0x2cb36c2: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb36c7: mov    rdi,rax
    0x2cb36ca: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2cb36cf: mov    ebp,eax
    0x2cb36d1: lea    rdi,[rsp+0x40]
    0x2cb36d6: mov    esi,0x4822b14
    0x2cb36db: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb36e0: mov    rdi,rax
    0x2cb36e3: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb36e8: mov    ebx,0xffffffff
    0x2cb36ed: cmp    eax,0xffffffff
    0x2cb36f0: jl     2cb370b
    0x2cb36f2: lea    rdi,[rsp+0x40]
    0x2cb36f7: mov    esi,0x4822b14
    0x2cb36fc: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb3701: mov    rdi,rax
    0x2cb3704: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2cb3709: mov    ebx,eax
    0x2cb370b: lea    rdi,[rsp+0x40]
    0x2cb3710: mov    esi,0x8ca45060
    0x2cb3715: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb371a: mov    rdi,rax
    0x2cb371d: call   1e66160 <Data::TypedVariant::operator float() const@plt>
    0x2cb3722: xorps  xmm1,xmm1
    0x2cb3725: ucomiss xmm0,xmm1
    0x2cb3728: jne    2cb372c
    0x2cb372a: jnp    2cb3746
    0x2cb372c: lea    rdi,[rsp+0x40]
    0x2cb3731: mov    esi,0x8ca45060
    0x2cb3736: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2cb373b: mov    rdi,rax
    0x2cb373e: call   1e66160 <Data::TypedVariant::operator float() const@plt>
    0x2cb3743: movaps xmm1,xmm0
    0x2cb3746: movss  DWORD PTR [rsp+0x4],xmm1
    0x2cb374c: lea    rdi,[rsp+0x108]
    0x2cb3754: mov    rsi,r15
    0x2cb3757: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2cb375c: lea    rdi,[rsp+0x38]
    0x2cb3761: mov    esi,0x45b517d6
    0x2cb3766: mov    edx,r14d
    0x2cb3769: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2cb376e: lea    rdi,[rsp+0x10]
    0x2cb3773: lea    rdx,[rsp+0x8]
    0x2cb3778: mov    esi,0x8c468e3c
    0x2cb377d: call   1f4c9a0 <GameCore::Reporting::Value::Value(unsigned int, GameCore::PlotCoord const&)@plt>
    0x2cb3782: lea    rdi,[rsp+0x108]
    0x2cb378a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cb378f: lea    rdi,[rsp+0xe8]
    0x2cb3797: mov    esi,0xc4d568d1
    0x2cb379c: mov    rdx,rax
    0x2cb379f: call   1f1dd50 <GameCore::Reporting::Value::Value(unsigned int, char const*)@plt>
    0x2cb37a4: lea    rdi,[rsp+0xc8]
    0x2cb37ac: mov    esi,0xd6fcf3e4
    0x2cb37b1: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2cb37b7: call   1f457f0 <GameCore::Reporting::Value::Value(unsigned int, float)@plt>
    0x2cb37bc: lea    rdi,[rsp+0xa8]
    0x2cb37c4: mov    esi,0x26e75d17
    0x2cb37c9: mov    edx,ebx
    0x2cb37cb: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2cb37d0: lea    rdi,[rsp+0x88]
    0x2cb37d8: mov    esi,0xf36f4928
    0x2cb37dd: mov    edx,ebp
    0x2cb37df: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2cb37e4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2cb37e9: lea    rsi,[rsp+0x10]
    0x2cb37ee: lea    rdx,[rsp+0xe8]
    0x2cb37f6: lea    rcx,[rsp+0xc8]
    0x2cb37fe: lea    r8,[rsp+0xa8]
    0x2cb3806: lea    r9,[rsp+0x88]
    0x2cb380e: call   1ebc930 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2cb3813: lea    rdi,[rsp+0x88]
    0x2cb381b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3820: lea    rdi,[rsp+0xa8]
    0x2cb3828: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb382d: lea    rdi,[rsp+0xc8]
    0x2cb3835: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb383a: lea    rdi,[rsp+0xe8]
    0x2cb3842: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3847: lea    rdi,[rsp+0x10]
    0x2cb384c: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3851: lea    rdi,[rsp+0x108]
    0x2cb3859: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb385e: lea    rdi,[rsp+0x40]
    0x2cb3863: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2cb3868: jmp    2cb39d8
    0x2cb386d: mov    esi,0x1
    0x2cb3872: mov    rdi,rbx
    0x2cb3875: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb387a: mov    r14d,eax
    0x2cb387d: mov    esi,0x2
    0x2cb3882: mov    rdi,rbx
    0x2cb3885: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb388a: mov    rbp,rax
    0x2cb388d: test   rbp,rbp
    0x2cb3890: je     2cb39d8
    0x2cb3896: lea    rdi,[rsp+0x40]
    0x2cb389b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cb38a0: mov    esi,0x3
    0x2cb38a5: mov    rdi,rbx
    0x2cb38a8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb38ad: mov    DWORD PTR [rsp+0x40],eax
    0x2cb38b1: mov    esi,0x4
    0x2cb38b6: mov    rdi,rbx
    0x2cb38b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb38be: mov    DWORD PTR [rsp+0x44],eax
    0x2cb38c2: mov    esi,0x5
    0x2cb38c7: xorps  xmm0,xmm0
    0x2cb38ca: mov    rdi,rbx
    0x2cb38cd: call   1e15890 <luaL_optnumber(lua_State*, int, double)@plt>
    0x2cb38d2: cvtsd2ss xmm0,xmm0
    0x2cb38d6: movss  DWORD PTR [rsp+0x4],xmm0
    0x2cb38dc: lea    rdi,[rsp+0x10]
    0x2cb38e1: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cb38e6: mov    rdi,rbx
    0x2cb38e9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb38ee: cmp    eax,0x6
    0x2cb38f1: jl     2cb3986
    0x2cb38f7: mov    esi,0x6
    0x2cb38fc: mov    edx,0x1
    0x2cb3901: mov    rdi,rbx
    0x2cb3904: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb3909: test   rax,rax
    0x2cb390c: je     2cb3923
    0x2cb390e: lea    rbx,[rsp+0x108]
    0x2cb3916: mov    rdi,rbx
    0x2cb3919: mov    rsi,rax
    0x2cb391c: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2cb3921: jmp    2cb3979
    0x2cb3923: mov    esi,0x6
    0x2cb3928: mov    edx,0x1
    0x2cb392d: mov    rdi,rbx
    0x2cb3930: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb3935: test   rax,rax
    0x2cb3938: je     2cb394f
    0x2cb393a: lea    rbx,[rsp+0x108]
    0x2cb3942: mov    rdi,rbx
    0x2cb3945: mov    rsi,rax
    0x2cb3948: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2cb394d: jmp    2cb3979
    0x2cb394f: mov    esi,0x6
    0x2cb3954: mov    edx,0x1
    0x2cb3959: mov    rdi,rbx
    0x2cb395c: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb3961: test   rax,rax
    0x2cb3964: je     2cb3986
    0x2cb3966: lea    rbx,[rsp+0x108]
    0x2cb396e: mov    rdi,rbx
    0x2cb3971: mov    rsi,rax
    0x2cb3974: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2cb3979: lea    rdi,[rsp+0x10]
    0x2cb397e: mov    rsi,rbx
    0x2cb3981: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2cb3986: lea    rbx,[rsp+0x108]
    0x2cb398e: mov    rdi,rbx
    0x2cb3991: mov    rsi,rbp
    0x2cb3994: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2cb3999: lea    rdi,[rsp+0x30]
    0x2cb399e: mov    esi,0x45b517d6
    0x2cb39a3: mov    edx,r14d
    0x2cb39a6: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2cb39ab: mov    rdi,QWORD PTR [rsp+0x30]
    0x2cb39b0: lea    rsi,[rsp+0x10]
    0x2cb39b5: lea    rdx,[rsp+0x40]
    0x2cb39ba: xorps  xmm1,xmm1
    0x2cb39bd: mov    rcx,rbx
    0x2cb39c0: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2cb39c6: call   1e2a920 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&, float, float)@plt>
    0x2cb39cb: lea    rdi,[rsp+0x108]
    0x2cb39d3: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb39d8: xor    eax,eax
    0x2cb39da: add    rsp,0x188
    0x2cb39e1: pop    rbx
    0x2cb39e2: pop    r14
    0x2cb39e4: pop    r15
    0x2cb39e6: pop    rbp
    0x2cb39e7: ret
    0x2cb39e8: mov    rbx,rax
    0x2cb39eb: lea    rdi,[rsp+0x108]
    0x2cb39f3: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb39f8: mov    rdi,rbx
    0x2cb39fb: call   1f76d40 <_Unwind_Resume@plt>
    0x2cb3a00: mov    rbx,rax
    0x2cb3a03: lea    rdi,[rsp+0x88]
    0x2cb3a0b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a10: jmp    2cb3a15
    0x2cb3a12: mov    rbx,rax
    0x2cb3a15: lea    rdi,[rsp+0xa8]
    0x2cb3a1d: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a22: jmp    2cb3a27
    0x2cb3a24: mov    rbx,rax
    0x2cb3a27: lea    rdi,[rsp+0xc8]
    0x2cb3a2f: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a34: jmp    2cb3a39
    0x2cb3a36: mov    rbx,rax
    0x2cb3a39: lea    rdi,[rsp+0xe8]
    0x2cb3a41: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a46: jmp    2cb3a54
    0x2cb3a48: mov    rbx,rax
    0x2cb3a4b: jmp    2cb3a5e
    0x2cb3a4d: jmp    2cb3a77
    0x2cb3a4f: jmp    2cb3a77
    0x2cb3a51: mov    rbx,rax
    0x2cb3a54: lea    rdi,[rsp+0x10]
    0x2cb3a59: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cb3a5e: lea    rdi,[rsp+0x108]
    0x2cb3a66: call   1e2f960 <Localization::String::~String()@plt>
    0x2cb3a6b: jmp    2cb3a7a
    0x2cb3a6d: jmp    2cb3a77
    0x2cb3a6f: jmp    2cb3a77
    0x2cb3a71: jmp    2cb3a77
    0x2cb3a73: jmp    2cb3a77
    0x2cb3a75: jmp    2cb3a77
    0x2cb3a77: mov    rbx,rax
    0x2cb3a7a: lea    rdi,[rsp+0x40]
    0x2cb3a7f: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2cb3a84: mov    rdi,rbx
    0x2cb3a87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb35d0";
}
// XP2 pending 0x2cb3a90
int32 GameCore::Lua::IGame::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cb3a90: push   r14
    0x2cb3a92: push   rbx
    0x2cb3a93: push   rax
    0x2cb3a94: mov    rbx,rdi
    0x2cb3a97: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb3a9c: mov    rdi,rax
    0x2cb3a9f: call   1efa8c0 <GameCore::Game::Instance::GetDynamicProperties() const@plt>
    0x2cb3aa4: mov    r14,rax
    0x2cb3aa7: mov    rdi,rbx
    0x2cb3aaa: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb3aaf: test   eax,eax
    0x2cb3ab1: jle    2cb3ad4
    0x2cb3ab3: xor    ecx,ecx
    0x2cb3ab5: cmp    eax,0x1
    0x2cb3ab8: sete   cl
    0x2cb3abb: mov    esi,0x2
    0x2cb3ac0: sub    esi,ecx
    0x2cb3ac2: mov    rdi,rbx
    0x2cb3ac5: mov    rdx,r14
    0x2cb3ac8: add    rsp,0x8
    0x2cb3acc: pop    rbx
    0x2cb3acd: pop    r14
    0x2cb3acf: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    0x2cb3ad4: xor    eax,eax
    0x2cb3ad6: add    rsp,0x8
    0x2cb3ada: pop    rbx
    0x2cb3adb: pop    r14
    0x2cb3add: ret
    */
    throw "TODO: reconstruct 0x2cb3a90";
}
// XP2 pending 0x2cb3ae0
int32 GameCore::Lua::IGame::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cb3ae0: push   r14
    0x2cb3ae2: push   rbx
    0x2cb3ae3: sub    rsp,0x18
    0x2cb3ae7: mov    rbx,rdi
    0x2cb3aea: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb3aef: mov    rdi,rax
    0x2cb3af2: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x2cb3af7: mov    r14,rax
    0x2cb3afa: mov    rdi,rbx
    0x2cb3afd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb3b02: cmp    eax,0x2
    0x2cb3b05: jl     2cb3b49
    0x2cb3b07: sete   al
    0x2cb3b0a: movzx  eax,al
    0x2cb3b0d: mov    esi,0x2
    0x2cb3b12: sub    esi,eax
    0x2cb3b14: lea    rcx,[rsp+0xc]
    0x2cb3b19: mov    rdi,rbx
    0x2cb3b1c: mov    rdx,r14
    0x2cb3b1f: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cb3b24: add    eax,0xfffffffd
    0x2cb3b27: cmp    eax,0x1
    0x2cb3b2a: ja     2cb3b49
    0x2cb3b2c: lea    rdi,[rsp+0x10]
    0x2cb3b31: mov    esi,0x4082a91e
    0x2cb3b36: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2cb3b3b: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb3b3f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cb3b44: call   1ef4490 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int)@plt>
    0x2cb3b49: xor    eax,eax
    0x2cb3b4b: add    rsp,0x18
    0x2cb3b4f: pop    rbx
    0x2cb3b50: pop    r14
    0x2cb3b52: ret
    */
    throw "TODO: reconstruct 0x2cb3ae0";
}
// XP2 pending 0x2cb3b60
int32 GameCore::Lua::IGame::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x2cb3b60: push   r15
    0x2cb3b62: push   r14
    0x2cb3b64: push   rbx
    0x2cb3b65: mov    r14,rdi
    0x2cb3b68: call   1f19d60 <GameCore::Lua::IGame::GetInstance(lua_State*, int)@plt>
    0x2cb3b6d: mov    rdi,rax
    0x2cb3b70: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x2cb3b75: mov    r15,rax
    0x2cb3b78: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2cb3b7d: mov    rbx,QWORD PTR [rax]
    0x2cb3b80: mov    ecx,0x1
    0x2cb3b85: mov    rdi,rax
    0x2cb3b88: mov    rsi,r14
    0x2cb3b8b: mov    rdx,r15
    0x2cb3b8e: call   QWORD PTR [rbx+0xa8]
    0x2cb3b94: mov    eax,0x1
    0x2cb3b99: pop    rbx
    0x2cb3b9a: pop    r14
    0x2cb3b9c: pop    r15
    0x2cb3b9e: ret
    */
    throw "TODO: reconstruct 0x2cb3b60";
}
// XP2 pending 0x2cb3ba0
int32 GameCore::Lua::IGame::lGetObjectFromComponentID(lua_State * L) {
    /* XP2 assembly
    0x2cb3ba0: push   rbp
    0x2cb3ba1: push   r14
    0x2cb3ba3: push   rbx
    0x2cb3ba4: sub    rsp,0x10
    0x2cb3ba8: mov    rbx,rdi
    0x2cb3bab: lea    r14,[rsp+0x8]
    0x2cb3bb0: mov    rdi,r14
    0x2cb3bb3: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cb3bb8: mov    ebp,0x1
    0x2cb3bbd: mov    edx,0x1
    0x2cb3bc2: mov    rdi,rbx
    0x2cb3bc5: mov    rsi,r14
    0x2cb3bc8: call   1e137c0 <Lua::Details::Get(lua_State*, GameCore::Player::ComponentID*, int)@plt>
    0x2cb3bcd: test   al,al
    0x2cb3bcf: je     2cb3be2
    0x2cb3bd1: lea    rsi,[rsp+0x8]
    0x2cb3bd6: mov    rdi,rbx
    0x2cb3bd9: call   1e7a370 <GameCore::Lua::Utility::PushObject(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2cb3bde: test   al,al
    0x2cb3be0: jne    2cb3be4
    0x2cb3be2: xor    ebp,ebp
    0x2cb3be4: mov    eax,ebp
    0x2cb3be6: add    rsp,0x10
    0x2cb3bea: pop    rbx
    0x2cb3beb: pop    r14
    0x2cb3bed: pop    rbp
    0x2cb3bee: ret
    */
    throw "TODO: reconstruct 0x2cb3ba0";
}
// XP2 pending 0x2cb3bf0
int32 GameCore::Lua::IGame::lUnlockAchievement(lua_State * L) {
    /* XP2 assembly
    0x2cb3bf0: push   rbp
    0x2cb3bf1: push   rbx
    0x2cb3bf2: push   rax
    0x2cb3bf3: mov    rbx,rdi
    0x2cb3bf6: mov    esi,0x1
    0x2cb3bfb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb3c00: mov    ebp,eax
    0x2cb3c02: mov    esi,0x2
    0x2cb3c07: xor    edx,edx
    0x2cb3c09: mov    rdi,rbx
    0x2cb3c0c: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb3c11: mov    rbx,rax
    0x2cb3c14: lea    rsi,[rip+0x2cb316]        # 2f7ef31 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x211>
    0x2cb3c1b: mov    rdi,rbx
    0x2cb3c1e: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2cb3c23: test   eax,eax
    0x2cb3c25: jne    2cb3c4b
    0x2cb3c27: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2cb3c2c: test   rax,rax
    0x2cb3c2f: je     2cb3c4b
    0x2cb3c31: mov    rdi,rax
    0x2cb3c34: call   1e16710 <GameCore::Context::Instance::EditAchievements()@plt>
    0x2cb3c39: test   rax,rax
    0x2cb3c3c: je     2cb3c4b
    0x2cb3c3e: mov    rdi,rax
    0x2cb3c41: mov    esi,ebp
    0x2cb3c43: mov    rdx,rbx
    0x2cb3c46: call   1ec7030 <GameCore::Context::Achievements::UnlockAchievement(GameCore::PlayerTypes, char const*)@plt>
    0x2cb3c4b: xor    eax,eax
    0x2cb3c4d: add    rsp,0x8
    0x2cb3c51: pop    rbx
    0x2cb3c52: pop    rbp
    0x2cb3c53: ret
    */
    throw "TODO: reconstruct 0x2cb3bf0";
}
#endif // XP2 scaffold
