
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameEras
// XP2 pending 0x278c580
void GameCore::Cache::Lua::IGameEras::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x278c580: push   rbp
    0x278c581: push   rbx
    0x278c582: push   rax
    0x278c583: mov    ebp,esi
    0x278c585: mov    rbx,rdi
    0x278c588: mov    rsi,QWORD PTR [rip+0x1389339]        # 3b158c8 <GameCore::Cache::Lua::IGameEras::lGetCurrentEra(lua_State*)+0x1387158>
    0x278c58f: lea    rcx,[rip+0x78136e]        # 2f0d904 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xe4>
    0x278c596: xor    edx,edx
    0x278c598: xor    r8d,r8d
    0x278c59b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c5a0: lea    rdx,[rip+0x78135e]        # 2f0d905 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xe5>
    0x278c5a7: mov    rdi,rbx
    0x278c5aa: mov    esi,ebp
    0x278c5ac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c5b1: mov    rsi,QWORD PTR [rip+0x137c9a8]        # 3b08f60 <GameCore::Cache::Lua::IGameEras::lGetCurrentEraStartTurn(lua_State*)+0x137a7e0>
    0x278c5b8: lea    rcx,[rip+0x781354]        # 2f0d913 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xf3>
    0x278c5bf: xor    edx,edx
    0x278c5c1: xor    r8d,r8d
    0x278c5c4: mov    rdi,rbx
    0x278c5c7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c5cc: lea    rdx,[rip+0x781341]        # 2f0d914 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xf4>
    0x278c5d3: mov    rdi,rbx
    0x278c5d6: mov    esi,ebp
    0x278c5d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c5dd: mov    rsi,QWORD PTR [rip+0x138a1fc]        # 3b167e0 <GameCore::Cache::Lua::IGameEras::lGetCurrentEraMinimumEndTurn(lua_State*)+0x1388050>
    0x278c5e4: lea    rcx,[rip+0x781340]        # 2f0d92b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x10b>
    0x278c5eb: xor    edx,edx
    0x278c5ed: xor    r8d,r8d
    0x278c5f0: mov    rdi,rbx
    0x278c5f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c5f8: lea    rdx,[rip+0x78132d]        # 2f0d92c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x10c>
    0x278c5ff: mov    rdi,rbx
    0x278c602: mov    esi,ebp
    0x278c604: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c609: mov    rsi,QWORD PTR [rip+0x138a440]        # 3b16a50 <GameCore::Cache::Lua::IGameEras::lGetCurrentEraMaximumEndTurn(lua_State*)+0x13882b0>
    0x278c610: lea    rcx,[rip+0x781331]        # 2f0d948 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x128>
    0x278c617: xor    edx,edx
    0x278c619: xor    r8d,r8d
    0x278c61c: mov    rdi,rbx
    0x278c61f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c624: lea    rdx,[rip+0x78131e]        # 2f0d949 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x129>
    0x278c62b: mov    rdi,rbx
    0x278c62e: mov    esi,ebp
    0x278c630: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c635: mov    rsi,QWORD PTR [rip+0x138a69c]        # 3b16cd8 <GameCore::Cache::Lua::IGameEras::lGetCurrentEraNumPlayersMoreAdvanced(lua_State*)+0x1388528>
    0x278c63c: lea    rcx,[rip+0x781322]        # 2f0d965 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x145>
    0x278c643: xor    edx,edx
    0x278c645: xor    r8d,r8d
    0x278c648: mov    rdi,rbx
    0x278c64b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c650: lea    rdx,[rip+0x78130f]        # 2f0d966 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x146>
    0x278c657: mov    rdi,rbx
    0x278c65a: mov    esi,ebp
    0x278c65c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c661: mov    rsi,QWORD PTR [rip+0x1379c30]        # 3b06298 <GameCore::Cache::Lua::IGameEras::lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State*)+0x1377ad8>
    0x278c668: lea    rcx,[rip+0x78131b]        # 2f0d98a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x16a>
    0x278c66f: xor    edx,edx
    0x278c671: xor    r8d,r8d
    0x278c674: mov    rdi,rbx
    0x278c677: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c67c: lea    rdx,[rip+0x781308]        # 2f0d98b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x16b>
    0x278c683: mov    rdi,rbx
    0x278c686: mov    esi,ebp
    0x278c688: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c68d: mov    rsi,QWORD PTR [rip+0x138a204]        # 3b16898 <GameCore::Cache::Lua::IGameEras::lGetNextEraCountdown(lua_State*)+0x13880c8>
    0x278c694: lea    rcx,[rip+0x781318]        # 2f0d9b3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x193>
    0x278c69b: xor    edx,edx
    0x278c69d: xor    r8d,r8d
    0x278c6a0: mov    rdi,rbx
    0x278c6a3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c6a8: lea    rdx,[rip+0x781305]        # 2f0d9b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x194>
    0x278c6af: mov    rdi,rbx
    0x278c6b2: mov    esi,ebp
    0x278c6b4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c6b9: mov    rsi,QWORD PTR [rip+0x1394018]        # 3b206d8 <GameCore::Cache::Lua::IGameEras::lHasGoldenAge(lua_State*)+0x1391ef8>
    0x278c6c0: lea    rcx,[rip+0x781301]        # 2f0d9c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1a8>
    0x278c6c7: xor    edx,edx
    0x278c6c9: xor    r8d,r8d
    0x278c6cc: mov    rdi,rbx
    0x278c6cf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c6d4: lea    rdx,[rip+0x7812ee]        # 2f0d9c9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1a9>
    0x278c6db: mov    rdi,rbx
    0x278c6de: mov    esi,ebp
    0x278c6e0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c6e5: mov    rsi,QWORD PTR [rip+0x13801dc]        # 3b0c8c8 <GameCore::Cache::Lua::IGameEras::lHasHeroicGoldenAge(lua_State*)+0x137e0d8>
    0x278c6ec: lea    rcx,[rip+0x7812e3]        # 2f0d9d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1b6>
    0x278c6f3: xor    edx,edx
    0x278c6f5: xor    r8d,r8d
    0x278c6f8: mov    rdi,rbx
    0x278c6fb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c700: lea    rdx,[rip+0x7812d0]        # 2f0d9d7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1b7>
    0x278c707: mov    rdi,rbx
    0x278c70a: mov    esi,ebp
    0x278c70c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c711: mov    rsi,QWORD PTR [rip+0x1379510]        # 3b05c28 <GameCore::Cache::Lua::IGameEras::lHasDarkAge(lua_State*)+0x1377428>
    0x278c718: lea    rcx,[rip+0x7812cb]        # 2f0d9ea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1ca>
    0x278c71f: xor    edx,edx
    0x278c721: xor    r8d,r8d
    0x278c724: mov    rdi,rbx
    0x278c727: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c72c: lea    rdx,[rip+0x7812b8]        # 2f0d9eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1cb>
    0x278c733: mov    rdi,rbx
    0x278c736: mov    esi,ebp
    0x278c738: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c73d: mov    rsi,QWORD PTR [rip+0x1388e04]        # 3b15548 <GameCore::Cache::Lua::IGameEras::lGetPlayerCurrentScore(lua_State*)+0x1386d38>
    0x278c744: lea    rcx,[rip+0x7812ab]        # 2f0d9f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1d6>
    0x278c74b: xor    edx,edx
    0x278c74d: xor    r8d,r8d
    0x278c750: mov    rdi,rbx
    0x278c753: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c758: lea    rdx,[rip+0x781298]        # 2f0d9f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1d7>
    0x278c75f: mov    rdi,rbx
    0x278c762: mov    esi,ebp
    0x278c764: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c769: mov    rsi,QWORD PTR [rip+0x137bb20]        # 3b08290 <GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousScore(lua_State*)+0x1379a70>
    0x278c770: lea    rcx,[rip+0x781296]        # 2f0da0d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1ed>
    0x278c777: xor    edx,edx
    0x278c779: xor    r8d,r8d
    0x278c77c: mov    rdi,rbx
    0x278c77f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c784: lea    rdx,[rip+0x781283]        # 2f0da0e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x1ee>
    0x278c78b: mov    rdi,rbx
    0x278c78e: mov    esi,ebp
    0x278c790: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c795: mov    rsi,QWORD PTR [rip+0x1383dfc]        # 3b10598 <GameCore::Cache::Lua::IGameEras::lGetPlayerCurrentEraScoreBreakdown(lua_State*)+0x1383b68>
    0x278c79c: lea    rcx,[rip+0x781282]        # 2f0da25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x205>
    0x278c7a3: xor    edx,edx
    0x278c7a5: xor    r8d,r8d
    0x278c7a8: mov    rdi,rbx
    0x278c7ab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c7b0: lea    rdx,[rip+0x78126f]        # 2f0da26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x206>
    0x278c7b7: mov    rdi,rbx
    0x278c7ba: mov    esi,ebp
    0x278c7bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c7c1: mov    rsi,QWORD PTR [rip+0x138a028]        # 3b167f0 <GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousEraScoreBreakdown(lua_State*)+0x1389ab0>
    0x278c7c8: lea    rcx,[rip+0x781279]        # 2f0da48 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x228>
    0x278c7cf: xor    edx,edx
    0x278c7d1: xor    r8d,r8d
    0x278c7d4: mov    rdi,rbx
    0x278c7d7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c7dc: lea    rdx,[rip+0x781266]        # 2f0da49 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x229>
    0x278c7e3: mov    rdi,rbx
    0x278c7e6: mov    esi,ebp
    0x278c7e8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c7ed: mov    rsi,QWORD PTR [rip+0x1379b7c]        # 3b06370 <GameCore::Cache::Lua::IGameEras::lGetPlayerCommemorateChoices(lua_State*)+0x1379320>
    0x278c7f4: lea    rcx,[rip+0x781271]        # 2f0da6c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x24c>
    0x278c7fb: xor    edx,edx
    0x278c7fd: xor    r8d,r8d
    0x278c800: mov    rdi,rbx
    0x278c803: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c808: lea    rdx,[rip+0x78125e]        # 2f0da6d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x24d>
    0x278c80f: mov    rdi,rbx
    0x278c812: mov    esi,ebp
    0x278c814: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c819: mov    rsi,QWORD PTR [rip+0x1387b90]        # 3b143b0 <GameCore::Cache::Lua::IGameEras::lGetPlayerComplimentChoices(lua_State*)+0x1387270>
    0x278c820: lea    rcx,[rip+0x781262]        # 2f0da89 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x269>
    0x278c827: xor    edx,edx
    0x278c829: xor    r8d,r8d
    0x278c82c: mov    rdi,rbx
    0x278c82f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c834: lea    rdx,[rip+0x78124f]        # 2f0da8a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x26a>
    0x278c83b: mov    rdi,rbx
    0x278c83e: mov    esi,ebp
    0x278c840: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c845: mov    rsi,QWORD PTR [rip+0x137ffd4]        # 3b0c820 <GameCore::Cache::Lua::IGameEras::lGetPlayerActiveCommemorations(lua_State*)+0x137f5f0>
    0x278c84c: lea    rcx,[rip+0x781252]        # 2f0daa5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x285>
    0x278c853: xor    edx,edx
    0x278c855: xor    r8d,r8d
    0x278c858: mov    rdi,rbx
    0x278c85b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c860: lea    rdx,[rip+0x78123f]        # 2f0daa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x286>
    0x278c867: mov    rdi,rbx
    0x278c86a: mov    esi,ebp
    0x278c86c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c871: mov    rsi,QWORD PTR [rip+0x138ac48]        # 3b174c0 <GameCore::Cache::Lua::IGameEras::lGetPlayerNumAllowedCommemorations(lua_State*)+0x1388c90>
    0x278c878: lea    rcx,[rip+0x781245]        # 2f0dac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2a4>
    0x278c87f: xor    edx,edx
    0x278c881: xor    r8d,r8d
    0x278c884: mov    rdi,rbx
    0x278c887: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c88c: lea    rdx,[rip+0x781232]        # 2f0dac5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2a5>
    0x278c893: mov    rdi,rbx
    0x278c896: mov    esi,ebp
    0x278c898: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c89d: mov    rsi,QWORD PTR [rip+0x1392bdc]        # 3b1f480 <GameCore::Cache::Lua::IGameEras::lGetPlayerGoldenAgeThreshold(lua_State*)+0x1390c40>
    0x278c8a4: lea    rcx,[rip+0x78123c]        # 2f0dae7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2c7>
    0x278c8ab: xor    edx,edx
    0x278c8ad: xor    r8d,r8d
    0x278c8b0: mov    rdi,rbx
    0x278c8b3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c8b8: lea    rdx,[rip+0x781229]        # 2f0dae8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2c8>
    0x278c8bf: mov    rdi,rbx
    0x278c8c2: mov    esi,ebp
    0x278c8c4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c8c9: mov    rsi,QWORD PTR [rip+0x1383bc8]        # 3b10498 <GameCore::Cache::Lua::IGameEras::lGetPlayerDarkAgeThreshold(lua_State*)+0x1381c48>
    0x278c8d0: lea    rcx,[rip+0x78122d]        # 2f0db04 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2e4>
    0x278c8d7: xor    edx,edx
    0x278c8d9: xor    r8d,r8d
    0x278c8dc: mov    rdi,rbx
    0x278c8df: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c8e4: lea    rdx,[rip+0x78121a]        # 2f0db05 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2e5>
    0x278c8eb: mov    rdi,rbx
    0x278c8ee: mov    esi,ebp
    0x278c8f0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c8f5: mov    rsi,QWORD PTR [rip+0x139213c]        # 3b1ea38 <GameCore::Cache::Lua::IGameEras::lGetPlayerThresholdBaseline(lua_State*)+0x13901d8>
    0x278c8fc: lea    rcx,[rip+0x78121c]        # 2f0db1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x2ff>
    0x278c903: xor    edx,edx
    0x278c905: xor    r8d,r8d
    0x278c908: mov    rdi,rbx
    0x278c90b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c910: lea    rdx,[rip+0x781209]        # 2f0db20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x300>
    0x278c917: mov    rdi,rbx
    0x278c91a: mov    esi,ebp
    0x278c91c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c921: mov    rsi,QWORD PTR [rip+0x137dfe8]        # 3b0a910 <GameCore::Cache::Lua::IGameEras::lGetPlayerGoldenAgeThresholdBreakdown(lua_State*)+0x137d5f0>
    0x278c928: lea    rcx,[rip+0x78120c]        # 2f0db3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x31b>
    0x278c92f: xor    edx,edx
    0x278c931: xor    r8d,r8d
    0x278c934: mov    rdi,rbx
    0x278c937: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c93c: lea    rdx,[rip+0x7811f9]        # 2f0db3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x31c>
    0x278c943: mov    rdi,rbx
    0x278c946: mov    esi,ebp
    0x278c948: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c94d: mov    rsi,QWORD PTR [rip+0x138e074]        # 3b1a9c8 <GameCore::Cache::Lua::IGameEras::lGetPlayerDarkAgeThresholdBreakdown(lua_State*)+0x138d2c8>
    0x278c954: lea    rcx,[rip+0x781206]        # 2f0db61 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x341>
    0x278c95b: xor    edx,edx
    0x278c95d: xor    r8d,r8d
    0x278c960: mov    rdi,rbx
    0x278c963: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c968: lea    rdx,[rip+0x7811f3]        # 2f0db62 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x342>
    0x278c96f: mov    rdi,rbx
    0x278c972: mov    esi,ebp
    0x278c974: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c979: mov    rsi,QWORD PTR [rip+0x1389c78]        # 3b165f8 <GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousGoldenAgeThreshold(lua_State*)+0x1387d88>
    0x278c980: lea    rcx,[rip+0x7811fe]        # 2f0db85 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x365>
    0x278c987: xor    edx,edx
    0x278c989: xor    r8d,r8d
    0x278c98c: mov    rdi,rbx
    0x278c98f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c994: lea    rdx,[rip+0x7811eb]        # 2f0db86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x366>
    0x278c99b: mov    rdi,rbx
    0x278c99e: mov    esi,ebp
    0x278c9a0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c9a5: mov    rsi,QWORD PTR [rip+0x137f094]        # 3b0ba40 <GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousDarkAgeThreshold(lua_State*)+0x137d1c0>
    0x278c9ac: lea    rcx,[rip+0x7811f7]        # 2f0dbaa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x38a>
    0x278c9b3: xor    edx,edx
    0x278c9b5: xor    r8d,r8d
    0x278c9b8: mov    rdi,rbx
    0x278c9bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c9c0: lea    rdx,[rip+0x7811e4]        # 2f0dbab <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x38b>
    0x278c9c7: mov    rdi,rbx
    0x278c9ca: mov    esi,ebp
    0x278c9cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c9d1: mov    rsi,QWORD PTR [rip+0x137c470]        # 3b08e48 <GameCore::Cache::Lua::IGameEras::lIsPlayerAlwaysAllowedCommemorationQuest(lua_State*)+0x137a5b8>
    0x278c9d8: lea    rcx,[rip+0x7811ee]        # 2f0dbcd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x3ad>
    0x278c9df: xor    edx,edx
    0x278c9e1: xor    r8d,r8d
    0x278c9e4: mov    rdi,rbx
    0x278c9e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278c9ec: lea    rdx,[rip+0x7811db]        # 2f0dbce <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x3ae>
    0x278c9f3: mov    rdi,rbx
    0x278c9f6: mov    esi,ebp
    0x278c9f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278c9fd: mov    rsi,QWORD PTR [rip+0x1388ff4]        # 3b159f8 <GameCore::Cache::Lua::IGameEras::lGetFinalEra(lua_State*)+0x1387158>
    0x278ca04: lea    rcx,[rip+0x7811eb]        # 2f0dbf6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x3d6>
    0x278ca0b: xor    edx,edx
    0x278ca0d: xor    r8d,r8d
    0x278ca10: mov    rdi,rbx
    0x278ca13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278ca18: lea    rdx,[rip+0x7811d8]        # 2f0dbf7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x3d7>
    0x278ca1f: mov    rdi,rbx
    0x278ca22: mov    esi,ebp
    0x278ca24: add    rsp,0x8
    0x278ca28: pop    rbx
    0x278ca29: pop    rbp
    0x278ca2a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x278c580";
}
// XP2 pending 0x278dae0
void GameCore::Cache::Lua::IGameEras::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278dae0: jmp    1e82f30 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278dae0";
}
// XP2 pending 0x278eb80
const char * GameCore::Cache::Lua::IGameEras::GetTypeName() {
    /* XP2 assembly
    0x278eb80: lea    rax,[rip+0x77f7ff]        # 2f0e386 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xb66>
    0x278eb87: ret
    */
    throw "TODO: reconstruct 0x278eb80";
}
// XP2 pending 0x278e770
int32 GameCore::Cache::Lua::IGameEras::lGetCurrentEra(lua_State * L) {
    /* XP2 assembly
    0x278e770: mov    rsi,QWORD PTR [rip+0x137ef99]        # 3b0d710 <GameCore::Cache::Game::Eras::GetCurrentEra() const+0x13c2b90>
    0x278e777: xor    edx,edx
    0x278e779: jmp    1f85280 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<GameCore::EraTypes>(lua_State*, GameCore::EraTypes (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e770";
}
// XP2 pending 0x278e780
int32 GameCore::Cache::Lua::IGameEras::lGetCurrentEraStartTurn(lua_State * L) {
    /* XP2 assembly
    0x278e780: mov    rsi,QWORD PTR [rip+0x138b631]        # 3b19db8 <GameCore::Cache::Game::Eras::GetCurrentEraStartTurn() const+0x13cf228>
    0x278e787: xor    edx,edx
    0x278e789: jmp    1f85e30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e780";
}
// XP2 pending 0x278e790
int32 GameCore::Cache::Lua::IGameEras::lGetCurrentEraMinimumEndTurn(lua_State * L) {
    /* XP2 assembly
    0x278e790: mov    rsi,QWORD PTR [rip+0x138a9c9]        # 3b19160 <GameCore::Cache::Game::Eras::GetCurrentEraMinimumEndTurn() const+0x13ce5c0>
    0x278e797: xor    edx,edx
    0x278e799: jmp    1f85e30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e790";
}
// XP2 pending 0x278e7a0
int32 GameCore::Cache::Lua::IGameEras::lGetCurrentEraMaximumEndTurn(lua_State * L) {
    /* XP2 assembly
    0x278e7a0: mov    rsi,QWORD PTR [rip+0x13921e1]        # 3b20988 <GameCore::Cache::Game::Eras::GetCurrentEraMaximumEndTurn() const+0x13d5dd8>
    0x278e7a7: xor    edx,edx
    0x278e7a9: jmp    1f85e30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e7a0";
}
// XP2 pending 0x278e7b0
int32 GameCore::Cache::Lua::IGameEras::lGetCurrentEraNumPlayersMoreAdvanced(lua_State * L) {
    /* XP2 assembly
    0x278e7b0: mov    rsi,QWORD PTR [rip+0x1380cd1]        # 3b0f488 <GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersMoreAdvanced() const+0x13c48c8>
    0x278e7b7: xor    edx,edx
    0x278e7b9: jmp    1f85e30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e7b0";
}
// XP2 pending 0x278e7c0
int32 GameCore::Cache::Lua::IGameEras::lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State * L) {
    /* XP2 assembly
    0x278e7c0: mov    rsi,QWORD PTR [rip+0x1387a81]        # 3b16248 <GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const+0x13cb678>
    0x278e7c7: xor    edx,edx
    0x278e7c9: jmp    1f85e30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e7c0";
}
// XP2 pending 0x278e7d0
int32 GameCore::Cache::Lua::IGameEras::lGetNextEraCountdown(lua_State * L) {
    /* XP2 assembly
    0x278e7d0: mov    rsi,QWORD PTR [rip+0x1393781]        # 3b21f58 <GameCore::Cache::Game::Eras::GetNextEraCountdown() const+0x13d7378>
    0x278e7d7: xor    edx,edx
    0x278e7d9: jmp    1f85e30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e7d0";
}
// XP2 pending 0x278e7e0
int32 GameCore::Cache::Lua::IGameEras::lHasGoldenAge(lua_State * L) {
    /* XP2 assembly
    0x278e7e0: mov    rsi,QWORD PTR [rip+0x1377ca9]        # 3b06490 <GameCore::Cache::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const+0x13bb8a0>
    0x278e7e7: xor    edx,edx
    0x278e7e9: jmp    1e3f6f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e7e0";
}
// XP2 pending 0x278e7f0
int32 GameCore::Cache::Lua::IGameEras::lHasHeroicGoldenAge(lua_State * L) {
    /* XP2 assembly
    0x278e7f0: mov    rsi,QWORD PTR [rip+0x13880e9]        # 3b168e0 <GameCore::Cache::Game::Eras::HasHeroicGoldenAge(GameCore::PlayerTypes) const+0x13cbcb0>
    0x278e7f7: xor    edx,edx
    0x278e7f9: jmp    1e3f6f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e7f0";
}
// XP2 pending 0x278e800
int32 GameCore::Cache::Lua::IGameEras::lHasDarkAge(lua_State * L) {
    /* XP2 assembly
    0x278e800: mov    rsi,QWORD PTR [rip+0x1388ed1]        # 3b176d8 <GameCore::Cache::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const+0x13cca68>
    0x278e807: xor    edx,edx
    0x278e809: jmp    1e3f6f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e800";
}
// XP2 pending 0x278e810
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerCurrentScore(lua_State * L) {
    /* XP2 assembly
    0x278e810: mov    rsi,QWORD PTR [rip+0x138c111]        # 3b1a928 <GameCore::Cache::Game::Eras::GetPlayerCurrentScore(GameCore::PlayerTypes) const+0x13cfbd8>
    0x278e817: xor    edx,edx
    0x278e819: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e810";
}
// XP2 pending 0x278e820
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousScore(lua_State * L) {
    /* XP2 assembly
    0x278e820: mov    rsi,QWORD PTR [rip+0x137c041]        # 3b0a868 <GameCore::Cache::Game::Eras::GetPlayerPreviousScore(GameCore::PlayerTypes) const+0x13bfaa8>
    0x278e827: xor    edx,edx
    0x278e829: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e820";
}
// XP2 pending 0x278ca30
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerCurrentEraScoreBreakdown(lua_State * L) {
    /* XP2 assembly
    0x278ca30: push   rbp
    0x278ca31: push   r15
    0x278ca33: push   r14
    0x278ca35: push   r13
    0x278ca37: push   r12
    0x278ca39: push   rbx
    0x278ca3a: sub    rsp,0xa8
    0x278ca41: mov    r15,rdi
    0x278ca44: mov    esi,0x1
    0x278ca49: mov    edx,0x1
    0x278ca4e: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278ca53: mov    rbp,rax
    0x278ca56: mov    esi,0x2
    0x278ca5b: mov    rdi,r15
    0x278ca5e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278ca63: mov    ebx,eax
    0x278ca65: lea    r14,[rsp+0x40]
    0x278ca6a: mov    rdi,r14
    0x278ca6d: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278ca72: mov    QWORD PTR [rsp+0x10],rbp
    0x278ca77: mov    rdi,rbp
    0x278ca7a: mov    DWORD PTR [rsp+0x4],ebx
    0x278ca7e: mov    esi,ebx
    0x278ca80: mov    rdx,r14
    0x278ca83: call   1f156a0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScores(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278ca88: lea    rdi,[rsp+0x60]
    0x278ca8d: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278ca92: lea    rdx,[rsp+0x60]
    0x278ca97: mov    rdi,QWORD PTR [rsp+0x10]
    0x278ca9c: mov    esi,DWORD PTR [rsp+0x4]
    0x278caa0: call   1e406f0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScores(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278caa5: lea    rdi,[rsp+0x40]
    0x278caaa: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278caaf: test   eax,eax
    0x278cab1: je     278cb22
    0x278cab3: xor    ebx,ebx
    0x278cab5: lea    r14,[rsp+0x60]
    0x278caba: lea    r13,[rsp+0x40]
    0x278cabf: xor    r12d,r12d
    0x278cac2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x278cad0: mov    rdi,r14
    0x278cad3: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cad8: cmp    ebx,eax
    0x278cada: jae    278cb11
    0x278cadc: mov    rdi,r13
    0x278cadf: mov    esi,ebx
    0x278cae1: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cae6: mov    ebp,DWORD PTR [rax]
    0x278cae8: mov    rdi,r14
    0x278caeb: mov    esi,ebx
    0x278caed: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278caf2: sub    ebp,DWORD PTR [rax]
    0x278caf4: mov    rdi,r13
    0x278caf7: mov    esi,ebx
    0x278caf9: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cafe: mov    DWORD PTR [rax],ebp
    0x278cb00: mov    rdi,r13
    0x278cb03: mov    esi,ebx
    0x278cb05: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cb0a: cmp    DWORD PTR [rax],0x1
    0x278cb0d: sbb    r12d,0xffffffff
    0x278cb11: add    ebx,0x1
    0x278cb14: mov    rdi,r13
    0x278cb17: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cb1c: cmp    ebx,eax
    0x278cb1e: jb     278cad0
    0x278cb20: jmp    278cb25
    0x278cb22: xor    r12d,r12d
    0x278cb25: xor    edx,edx
    0x278cb27: mov    rdi,r15
    0x278cb2a: mov    esi,r12d
    0x278cb2d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278cb32: test   r12d,r12d
    0x278cb35: jle    278cc88
    0x278cb3b: lea    rdi,[rsp+0x30]
    0x278cb40: mov    edx,0xffffffff
    0x278cb45: mov    QWORD PTR [rsp+0x8],r15
    0x278cb4a: mov    rsi,r15
    0x278cb4d: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278cb52: lea    rdi,[rsp+0x40]
    0x278cb57: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cb5c: test   eax,eax
    0x278cb5e: je     278cc7e
    0x278cb64: mov    DWORD PTR [rsp],0x1
    0x278cb6b: xor    r12d,r12d
    0x278cb6e: lea    rbx,[rsp+0x40]
    0x278cb73: lea    r14,[rsp+0x28]
    0x278cb78: lea    r13,[rsp+0x90]
    0x278cb80: lea    r15,[rsp+0x80]
    0x278cb88: mov    rbp,QWORD PTR [rsp+0x8]
    0x278cb8d: nop    DWORD PTR [rax]
    0x278cb90: mov    rdi,rbx
    0x278cb93: mov    esi,r12d
    0x278cb96: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cb9b: cmp    DWORD PTR [rax],0x0
    0x278cb9e: je     278cc69
    0x278cba4: xor    esi,esi
    0x278cba6: mov    edx,0x1
    0x278cbab: mov    rdi,rbp
    0x278cbae: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278cbb3: mov    edx,0xffffffff
    0x278cbb8: lea    rdi,[rsp+0x18]
    0x278cbbd: mov    rsi,rbp
    0x278cbc0: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278cbc5: xor    r8d,r8d
    0x278cbc8: mov    rdi,r14
    0x278cbcb: mov    rsi,QWORD PTR [rsp+0x10]
    0x278cbd0: mov    edx,r12d
    0x278cbd3: mov    ecx,DWORD PTR [rsp+0x4]
    0x278cbd7: call   1e75ba0 <GameCore::Cache::Lua::IGameEras::GetTextForEraScoreType(GameCore::Cache::Game::Eras*, GameCore::Game::Eras::EraScoreTypes, GameCore::PlayerTypes, bool)@plt>
    0x278cbdc: mov    rdi,rbx
    0x278cbdf: mov    esi,r12d
    0x278cbe2: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cbe7: mov    rdi,r14
    0x278cbea: mov    ebx,DWORD PTR [rax]
    0x278cbec: mov    r14,rdi
    0x278cbef: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278cbf4: mov    rdi,r13
    0x278cbf7: lea    rsi,[rsp+0x18]
    0x278cbfc: mov    rdx,rax
    0x278cbff: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278cc04: mov    rdi,r13
    0x278cc07: mov    esi,ebx
    0x278cc09: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278cc0e: mov    rdi,r13
    0x278cc11: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278cc16: mov    rdi,r15
    0x278cc19: lea    rsi,[rsp+0x18]
    0x278cc1e: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278cc23: lea    rdi,[rsp+0x30]
    0x278cc28: mov    ebx,DWORD PTR [rsp]
    0x278cc2b: mov    esi,ebx
    0x278cc2d: mov    rdx,r15
    0x278cc30: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x278cc35: add    ebx,0x1
    0x278cc38: mov    DWORD PTR [rsp],ebx
    0x278cc3b: mov    rdi,r15
    0x278cc3e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cc43: mov    esi,0x1
    0x278cc48: mov    rdi,QWORD PTR [rsp+0x8]
    0x278cc4d: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278cc52: mov    rdi,r14
    0x278cc55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278cc5a: lea    rdi,[rsp+0x18]
    0x278cc5f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cc64: lea    rbx,[rsp+0x40]
    0x278cc69: add    r12d,0x1
    0x278cc6d: mov    rdi,rbx
    0x278cc70: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cc75: cmp    r12d,eax
    0x278cc78: jb     278cb90
    0x278cc7e: lea    rdi,[rsp+0x30]
    0x278cc83: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cc88: lea    rdi,[rsp+0x60]
    0x278cc8d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278cc92: lea    rdi,[rsp+0x40]
    0x278cc97: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278cc9c: mov    eax,0x1
    0x278cca1: add    rsp,0xa8
    0x278cca8: pop    rbx
    0x278cca9: pop    r12
    0x278ccab: pop    r13
    0x278ccad: pop    r14
    0x278ccaf: pop    r15
    0x278ccb1: pop    rbp
    0x278ccb2: ret
    0x278ccb3: jmp    278ccb7
    0x278ccb5: jmp    278ccb7
    0x278ccb7: mov    rbx,rax
    0x278ccba: jmp    278cd17
    0x278ccbc: mov    rbx,rax
    0x278ccbf: jmp    278cd21
    0x278ccc1: mov    rbx,rax
    0x278ccc4: jmp    278cd21
    0x278ccc6: mov    rbx,rax
    0x278ccc9: lea    rdi,[rsp+0x80]
    0x278ccd1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278ccd6: jmp    278ccf9
    0x278ccd8: mov    rbx,rax
    0x278ccdb: lea    rdi,[rsp+0x90]
    0x278cce3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278cce8: jmp    278ccf9
    0x278ccea: mov    rbx,rax
    0x278cced: jmp    278cd03
    0x278ccef: jmp    278ccf1
    0x278ccf1: mov    rbx,rax
    0x278ccf4: jmp    278cd0d
    0x278ccf6: mov    rbx,rax
    0x278ccf9: lea    rdi,[rsp+0x28]
    0x278ccfe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278cd03: lea    rdi,[rsp+0x18]
    0x278cd08: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cd0d: lea    rdi,[rsp+0x30]
    0x278cd12: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cd17: lea    rdi,[rsp+0x60]
    0x278cd1c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278cd21: lea    rdi,[rsp+0x40]
    0x278cd26: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278cd2b: mov    rdi,rbx
    0x278cd2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278ca30";
}
// XP2 pending 0x278cd40
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousEraScoreBreakdown(lua_State * L) {
    /* XP2 assembly
    0x278cd40: push   rbp
    0x278cd41: push   r15
    0x278cd43: push   r14
    0x278cd45: push   r13
    0x278cd47: push   r12
    0x278cd49: push   rbx
    0x278cd4a: sub    rsp,0xa8
    0x278cd51: mov    r15,rdi
    0x278cd54: mov    esi,0x1
    0x278cd59: mov    edx,0x1
    0x278cd5e: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278cd63: mov    rbp,rax
    0x278cd66: mov    esi,0x2
    0x278cd6b: mov    rdi,r15
    0x278cd6e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278cd73: mov    ebx,eax
    0x278cd75: lea    r14,[rsp+0x40]
    0x278cd7a: mov    rdi,r14
    0x278cd7d: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278cd82: mov    QWORD PTR [rsp+0x10],rbp
    0x278cd87: mov    rdi,rbp
    0x278cd8a: mov    DWORD PTR [rsp+0x4],ebx
    0x278cd8e: mov    esi,ebx
    0x278cd90: mov    rdx,r14
    0x278cd93: call   1e406f0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScores(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278cd98: lea    rdi,[rsp+0x60]
    0x278cd9d: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278cda2: lea    rdx,[rsp+0x60]
    0x278cda7: mov    rdi,QWORD PTR [rsp+0x10]
    0x278cdac: mov    esi,DWORD PTR [rsp+0x4]
    0x278cdb0: call   1f6a1c0 <GameCore::Cache::Game::Eras::GetPlayerPreviousPreviousEraScores(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278cdb5: lea    rdi,[rsp+0x40]
    0x278cdba: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cdbf: test   eax,eax
    0x278cdc1: je     278ce32
    0x278cdc3: xor    ebx,ebx
    0x278cdc5: lea    r14,[rsp+0x60]
    0x278cdca: lea    r13,[rsp+0x40]
    0x278cdcf: xor    r12d,r12d
    0x278cdd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x278cde0: mov    rdi,r14
    0x278cde3: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cde8: cmp    ebx,eax
    0x278cdea: jae    278ce21
    0x278cdec: mov    rdi,r13
    0x278cdef: mov    esi,ebx
    0x278cdf1: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cdf6: mov    ebp,DWORD PTR [rax]
    0x278cdf8: mov    rdi,r14
    0x278cdfb: mov    esi,ebx
    0x278cdfd: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278ce02: sub    ebp,DWORD PTR [rax]
    0x278ce04: mov    rdi,r13
    0x278ce07: mov    esi,ebx
    0x278ce09: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278ce0e: mov    DWORD PTR [rax],ebp
    0x278ce10: mov    rdi,r13
    0x278ce13: mov    esi,ebx
    0x278ce15: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278ce1a: cmp    DWORD PTR [rax],0x1
    0x278ce1d: sbb    r12d,0xffffffff
    0x278ce21: add    ebx,0x1
    0x278ce24: mov    rdi,r13
    0x278ce27: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278ce2c: cmp    ebx,eax
    0x278ce2e: jb     278cde0
    0x278ce30: jmp    278ce35
    0x278ce32: xor    r12d,r12d
    0x278ce35: xor    edx,edx
    0x278ce37: mov    rdi,r15
    0x278ce3a: mov    esi,r12d
    0x278ce3d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278ce42: test   r12d,r12d
    0x278ce45: jle    278cf9b
    0x278ce4b: lea    rdi,[rsp+0x30]
    0x278ce50: mov    edx,0xffffffff
    0x278ce55: mov    QWORD PTR [rsp+0x8],r15
    0x278ce5a: mov    rsi,r15
    0x278ce5d: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278ce62: lea    rdi,[rsp+0x40]
    0x278ce67: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278ce6c: test   eax,eax
    0x278ce6e: je     278cf91
    0x278ce74: mov    DWORD PTR [rsp],0x1
    0x278ce7b: xor    r12d,r12d
    0x278ce7e: lea    rbx,[rsp+0x40]
    0x278ce83: lea    r14,[rsp+0x28]
    0x278ce88: lea    r13,[rsp+0x90]
    0x278ce90: lea    r15,[rsp+0x80]
    0x278ce98: mov    rbp,QWORD PTR [rsp+0x8]
    0x278ce9d: nop    DWORD PTR [rax]
    0x278cea0: mov    rdi,rbx
    0x278cea3: mov    esi,r12d
    0x278cea6: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278ceab: cmp    DWORD PTR [rax],0x0
    0x278ceae: je     278cf7c
    0x278ceb4: xor    esi,esi
    0x278ceb6: mov    edx,0x1
    0x278cebb: mov    rdi,rbp
    0x278cebe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278cec3: mov    edx,0xffffffff
    0x278cec8: lea    rdi,[rsp+0x18]
    0x278cecd: mov    rsi,rbp
    0x278ced0: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278ced5: mov    r8d,0x1
    0x278cedb: mov    rdi,r14
    0x278cede: mov    rsi,QWORD PTR [rsp+0x10]
    0x278cee3: mov    edx,r12d
    0x278cee6: mov    ecx,DWORD PTR [rsp+0x4]
    0x278ceea: call   1e75ba0 <GameCore::Cache::Lua::IGameEras::GetTextForEraScoreType(GameCore::Cache::Game::Eras*, GameCore::Game::Eras::EraScoreTypes, GameCore::PlayerTypes, bool)@plt>
    0x278ceef: mov    rdi,rbx
    0x278cef2: mov    esi,r12d
    0x278cef5: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278cefa: mov    rdi,r14
    0x278cefd: mov    ebx,DWORD PTR [rax]
    0x278ceff: mov    r14,rdi
    0x278cf02: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278cf07: mov    rdi,r13
    0x278cf0a: lea    rsi,[rsp+0x18]
    0x278cf0f: mov    rdx,rax
    0x278cf12: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278cf17: mov    rdi,r13
    0x278cf1a: mov    esi,ebx
    0x278cf1c: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278cf21: mov    rdi,r13
    0x278cf24: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278cf29: mov    rdi,r15
    0x278cf2c: lea    rsi,[rsp+0x18]
    0x278cf31: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278cf36: lea    rdi,[rsp+0x30]
    0x278cf3b: mov    ebx,DWORD PTR [rsp]
    0x278cf3e: mov    esi,ebx
    0x278cf40: mov    rdx,r15
    0x278cf43: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x278cf48: add    ebx,0x1
    0x278cf4b: mov    DWORD PTR [rsp],ebx
    0x278cf4e: mov    rdi,r15
    0x278cf51: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cf56: mov    esi,0x1
    0x278cf5b: mov    rdi,QWORD PTR [rsp+0x8]
    0x278cf60: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278cf65: mov    rdi,r14
    0x278cf68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278cf6d: lea    rdi,[rsp+0x18]
    0x278cf72: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cf77: lea    rbx,[rsp+0x40]
    0x278cf7c: add    r12d,0x1
    0x278cf80: mov    rdi,rbx
    0x278cf83: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278cf88: cmp    r12d,eax
    0x278cf8b: jb     278cea0
    0x278cf91: lea    rdi,[rsp+0x30]
    0x278cf96: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cf9b: lea    rdi,[rsp+0x60]
    0x278cfa0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278cfa5: lea    rdi,[rsp+0x40]
    0x278cfaa: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278cfaf: mov    eax,0x1
    0x278cfb4: add    rsp,0xa8
    0x278cfbb: pop    rbx
    0x278cfbc: pop    r12
    0x278cfbe: pop    r13
    0x278cfc0: pop    r14
    0x278cfc2: pop    r15
    0x278cfc4: pop    rbp
    0x278cfc5: ret
    0x278cfc6: jmp    278cfca
    0x278cfc8: jmp    278cfca
    0x278cfca: mov    rbx,rax
    0x278cfcd: jmp    278d02a
    0x278cfcf: mov    rbx,rax
    0x278cfd2: jmp    278d034
    0x278cfd4: mov    rbx,rax
    0x278cfd7: jmp    278d034
    0x278cfd9: mov    rbx,rax
    0x278cfdc: lea    rdi,[rsp+0x80]
    0x278cfe4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278cfe9: jmp    278d00c
    0x278cfeb: mov    rbx,rax
    0x278cfee: lea    rdi,[rsp+0x90]
    0x278cff6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278cffb: jmp    278d00c
    0x278cffd: mov    rbx,rax
    0x278d000: jmp    278d016
    0x278d002: jmp    278d004
    0x278d004: mov    rbx,rax
    0x278d007: jmp    278d020
    0x278d009: mov    rbx,rax
    0x278d00c: lea    rdi,[rsp+0x28]
    0x278d011: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d016: lea    rdi,[rsp+0x18]
    0x278d01b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d020: lea    rdi,[rsp+0x30]
    0x278d025: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d02a: lea    rdi,[rsp+0x60]
    0x278d02f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d034: lea    rdi,[rsp+0x40]
    0x278d039: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d03e: mov    rdi,rbx
    0x278d041: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278cd40";
}
// XP2 pending 0x278d050
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerCommemorateChoices(lua_State * L) {
    /* XP2 assembly
    0x278d050: push   rbp
    0x278d051: push   r15
    0x278d053: push   r14
    0x278d055: push   rbx
    0x278d056: sub    rsp,0x28
    0x278d05a: mov    r14,rdi
    0x278d05d: mov    esi,0x1
    0x278d062: mov    edx,0x1
    0x278d067: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278d06c: mov    rbx,rax
    0x278d06f: mov    esi,0x2
    0x278d074: mov    rdi,r14
    0x278d077: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278d07c: mov    ebp,eax
    0x278d07e: lea    r15,[rsp+0x8]
    0x278d083: mov    rdi,r15
    0x278d086: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x278d08b: mov    rdi,rbx
    0x278d08e: mov    esi,ebp
    0x278d090: mov    rdx,r15
    0x278d093: call   1f2d130 <GameCore::Cache::Game::Eras::GetPlayerCommemorateChoices(GameCore::PlayerTypes, eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&) const@plt>
    0x278d098: lea    rdi,[rsp+0x8]
    0x278d09d: call   1eefbc0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::size() const@plt>
    0x278d0a2: mov    ebx,eax
    0x278d0a4: xor    edx,edx
    0x278d0a6: mov    rdi,r14
    0x278d0a9: mov    esi,ebx
    0x278d0ab: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d0b0: test   ebx,ebx
    0x278d0b2: jle    278d105
    0x278d0b4: lea    rbp,[rsp+0x8]
    0x278d0b9: mov    rdi,rbp
    0x278d0bc: call   1e1bf20 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::begin()@plt>
    0x278d0c1: mov    rbx,rax
    0x278d0c4: mov    rdi,rbp
    0x278d0c7: call   1f35200 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::end()@plt>
    0x278d0cc: mov    r15,rax
    0x278d0cf: cmp    rbx,r15
    0x278d0d2: je     278d105
    0x278d0d4: mov    ebp,0x1
    0x278d0d9: nop    DWORD PTR [rax+0x0]
    0x278d0e0: mov    esi,DWORD PTR [rbx]
    0x278d0e2: mov    rdi,r14
    0x278d0e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278d0ea: mov    esi,0xfffffffe
    0x278d0ef: mov    rdi,r14
    0x278d0f2: mov    edx,ebp
    0x278d0f4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278d0f9: add    ebp,0x1
    0x278d0fc: add    rbx,0x4
    0x278d100: cmp    r15,rbx
    0x278d103: jne    278d0e0
    0x278d105: lea    rdi,[rsp+0x8]
    0x278d10a: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x278d10f: mov    eax,0x1
    0x278d114: add    rsp,0x28
    0x278d118: pop    rbx
    0x278d119: pop    r14
    0x278d11b: pop    r15
    0x278d11d: pop    rbp
    0x278d11e: ret
    0x278d11f: jmp    278d123
    0x278d121: jmp    278d123
    0x278d123: mov    rbx,rax
    0x278d126: lea    rdi,[rsp+0x8]
    0x278d12b: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x278d130: mov    rdi,rbx
    0x278d133: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278d050";
}
// XP2 pending 0x278d140
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerComplimentChoices(lua_State * L) {
    /* XP2 assembly
    0x278d140: push   rbp
    0x278d141: push   r15
    0x278d143: push   r14
    0x278d145: push   rbx
    0x278d146: sub    rsp,0x28
    0x278d14a: mov    r14,rdi
    0x278d14d: mov    esi,0x1
    0x278d152: mov    edx,0x1
    0x278d157: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278d15c: mov    rbx,rax
    0x278d15f: mov    esi,0x2
    0x278d164: mov    rdi,r14
    0x278d167: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278d16c: mov    ebp,eax
    0x278d16e: lea    r15,[rsp+0x8]
    0x278d173: mov    rdi,r15
    0x278d176: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278d17b: mov    rdi,rbx
    0x278d17e: mov    esi,ebp
    0x278d180: mov    rdx,r15
    0x278d183: call   1f651b0 <GameCore::Cache::Game::Eras::GetPlayerComplimentChoices(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278d188: lea    rdi,[rsp+0x8]
    0x278d18d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278d192: mov    ebx,eax
    0x278d194: xor    edx,edx
    0x278d196: mov    rdi,r14
    0x278d199: mov    esi,ebx
    0x278d19b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d1a0: test   ebx,ebx
    0x278d1a2: jle    278d1f5
    0x278d1a4: lea    rbp,[rsp+0x8]
    0x278d1a9: mov    rdi,rbp
    0x278d1ac: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x278d1b1: mov    rbx,rax
    0x278d1b4: mov    rdi,rbp
    0x278d1b7: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x278d1bc: mov    r15,rax
    0x278d1bf: cmp    rbx,r15
    0x278d1c2: je     278d1f5
    0x278d1c4: mov    ebp,0x1
    0x278d1c9: nop    DWORD PTR [rax+0x0]
    0x278d1d0: mov    esi,DWORD PTR [rbx]
    0x278d1d2: mov    rdi,r14
    0x278d1d5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278d1da: mov    esi,0xfffffffe
    0x278d1df: mov    rdi,r14
    0x278d1e2: mov    edx,ebp
    0x278d1e4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278d1e9: add    ebp,0x1
    0x278d1ec: add    rbx,0x4
    0x278d1f0: cmp    r15,rbx
    0x278d1f3: jne    278d1d0
    0x278d1f5: lea    rdi,[rsp+0x8]
    0x278d1fa: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d1ff: mov    eax,0x1
    0x278d204: add    rsp,0x28
    0x278d208: pop    rbx
    0x278d209: pop    r14
    0x278d20b: pop    r15
    0x278d20d: pop    rbp
    0x278d20e: ret
    0x278d20f: jmp    278d213
    0x278d211: jmp    278d213
    0x278d213: mov    rbx,rax
    0x278d216: lea    rdi,[rsp+0x8]
    0x278d21b: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d220: mov    rdi,rbx
    0x278d223: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278d140";
}
// XP2 pending 0x278d230
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerActiveCommemorations(lua_State * L) {
    /* XP2 assembly
    0x278d230: push   rbp
    0x278d231: push   r15
    0x278d233: push   r14
    0x278d235: push   rbx
    0x278d236: sub    rsp,0x28
    0x278d23a: mov    r14,rdi
    0x278d23d: mov    esi,0x1
    0x278d242: mov    edx,0x1
    0x278d247: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278d24c: mov    rbx,rax
    0x278d24f: mov    esi,0x2
    0x278d254: mov    rdi,r14
    0x278d257: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278d25c: mov    ebp,eax
    0x278d25e: lea    r15,[rsp+0x8]
    0x278d263: mov    rdi,r15
    0x278d266: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x278d26b: mov    rdi,rbx
    0x278d26e: mov    esi,ebp
    0x278d270: mov    rdx,r15
    0x278d273: call   1e72470 <GameCore::Cache::Game::Eras::GetPlayerActiveCommemorations(GameCore::PlayerTypes, eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&) const@plt>
    0x278d278: lea    rdi,[rsp+0x8]
    0x278d27d: call   1eefbc0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::size() const@plt>
    0x278d282: mov    ebx,eax
    0x278d284: xor    edx,edx
    0x278d286: mov    rdi,r14
    0x278d289: mov    esi,ebx
    0x278d28b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d290: test   ebx,ebx
    0x278d292: jle    278d2e5
    0x278d294: lea    rbp,[rsp+0x8]
    0x278d299: mov    rdi,rbp
    0x278d29c: call   1e1bf20 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::begin()@plt>
    0x278d2a1: mov    rbx,rax
    0x278d2a4: mov    rdi,rbp
    0x278d2a7: call   1f35200 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::end()@plt>
    0x278d2ac: mov    r15,rax
    0x278d2af: cmp    rbx,r15
    0x278d2b2: je     278d2e5
    0x278d2b4: mov    ebp,0x1
    0x278d2b9: nop    DWORD PTR [rax+0x0]
    0x278d2c0: mov    esi,DWORD PTR [rbx]
    0x278d2c2: mov    rdi,r14
    0x278d2c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278d2ca: mov    esi,0xfffffffe
    0x278d2cf: mov    rdi,r14
    0x278d2d2: mov    edx,ebp
    0x278d2d4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278d2d9: add    ebp,0x1
    0x278d2dc: add    rbx,0x4
    0x278d2e0: cmp    r15,rbx
    0x278d2e3: jne    278d2c0
    0x278d2e5: lea    rdi,[rsp+0x8]
    0x278d2ea: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x278d2ef: mov    eax,0x1
    0x278d2f4: add    rsp,0x28
    0x278d2f8: pop    rbx
    0x278d2f9: pop    r14
    0x278d2fb: pop    r15
    0x278d2fd: pop    rbp
    0x278d2fe: ret
    0x278d2ff: jmp    278d303
    0x278d301: jmp    278d303
    0x278d303: mov    rbx,rax
    0x278d306: lea    rdi,[rsp+0x8]
    0x278d30b: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x278d310: mov    rdi,rbx
    0x278d313: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278d230";
}
// XP2 pending 0x278e830
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerNumAllowedCommemorations(lua_State * L) {
    /* XP2 assembly
    0x278e830: mov    rsi,QWORD PTR [rip+0x1390d91]        # 3b1f5c8 <GameCore::Cache::Game::Eras::GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes) const+0x13d3bd8>
    0x278e837: xor    edx,edx
    0x278e839: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e830";
}
// XP2 pending 0x278e840
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerGoldenAgeThreshold(lua_State * L) {
    /* XP2 assembly
    0x278e840: mov    rsi,QWORD PTR [rip+0x1385cf1]        # 3b14538 <GameCore::Cache::Game::Eras::GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes) const+0x13c8b08>
    0x278e847: xor    edx,edx
    0x278e849: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e840";
}
// XP2 pending 0x278e850
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerDarkAgeThreshold(lua_State * L) {
    /* XP2 assembly
    0x278e850: mov    rsi,QWORD PTR [rip+0x1389091]        # 3b178e8 <GameCore::Cache::Game::Eras::GetPlayerDarkAgeThreshold(GameCore::PlayerTypes) const+0x13cbe38>
    0x278e857: xor    edx,edx
    0x278e859: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e850";
}
// XP2 pending 0x278e860
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerThresholdBaseline(lua_State * L) {
    /* XP2 assembly
    0x278e860: mov    rsi,QWORD PTR [rip+0x1393571]        # 3b21dd8 <GameCore::Cache::Game::Eras::GetPlayerThresholdBaseline(GameCore::PlayerTypes) const+0x13d62a8>
    0x278e867: xor    edx,edx
    0x278e869: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e860";
}
// XP2 pending 0x278d320
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerGoldenAgeThresholdBreakdown(lua_State * L) {
    /* XP2 assembly
    0x278d320: push   rbp
    0x278d321: push   r15
    0x278d323: push   r14
    0x278d325: push   r13
    0x278d327: push   r12
    0x278d329: push   rbx
    0x278d32a: sub    rsp,0x138
    0x278d331: mov    r13,rdi
    0x278d334: mov    ebx,0x1
    0x278d339: mov    esi,0x1
    0x278d33e: mov    edx,0x1
    0x278d343: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278d348: mov    rbp,rax
    0x278d34b: mov    esi,0x2
    0x278d350: mov    rdi,r13
    0x278d353: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278d358: mov    r14d,eax
    0x278d35b: lea    r12,[rsp+0x58]
    0x278d360: mov    rdi,r12
    0x278d363: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278d368: mov    QWORD PTR [rsp+0x10],rbp
    0x278d36d: mov    rdi,rbp
    0x278d370: mov    esi,r14d
    0x278d373: mov    rdx,r12
    0x278d376: call   1e5bf60 <GameCore::Cache::Game::Eras::GetPlayerThresholdShifts(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278d37b: lea    r12,[rsp+0x58]
    0x278d380: mov    rdi,r12
    0x278d383: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x278d388: mov    rbp,rax
    0x278d38b: mov    rdi,r12
    0x278d38e: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x278d393: cmp    rbp,rax
    0x278d396: je     278d3b0
    0x278d398: mov    ebx,0x1
    0x278d39d: nop    DWORD PTR [rax]
    0x278d3a0: cmp    DWORD PTR [rbp+0x0],0x1
    0x278d3a4: sbb    ebx,0xffffffff
    0x278d3a7: add    rbp,0x4
    0x278d3ab: cmp    rax,rbp
    0x278d3ae: jne    278d3a0
    0x278d3b0: xor    edx,edx
    0x278d3b2: mov    rdi,r13
    0x278d3b5: mov    esi,ebx
    0x278d3b7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d3bc: lea    rdi,[rsp+0x30]
    0x278d3c1: mov    edx,0xffffffff
    0x278d3c6: mov    rsi,r13
    0x278d3c9: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278d3ce: xor    esi,esi
    0x278d3d0: mov    edx,0x1
    0x278d3d5: mov    rdi,r13
    0x278d3d8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d3dd: lea    rdi,[rsp+0x20]
    0x278d3e2: mov    edx,0xffffffff
    0x278d3e7: mov    rsi,r13
    0x278d3ea: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278d3ef: lea    rsi,[rip+0x78080d]        # 2f0dc03 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x3e3>
    0x278d3f6: lea    rdi,[rsp+0xb8]
    0x278d3fe: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278d403: lea    rdi,[rsp+0xb8]
    0x278d40b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x278d410: lea    rdi,[rsp+0x18]
    0x278d415: mov    rsi,rax
    0x278d418: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x278d41d: lea    rdi,[rsp+0xb8]
    0x278d425: call   1e2f960 <Localization::String::~String()@plt>
    0x278d42a: mov    rdi,QWORD PTR [rsp+0x10]
    0x278d42f: mov    esi,r14d
    0x278d432: call   1f4da30 <GameCore::Cache::Game::Eras::GetPlayerGoldenAgeBaseThreshold(GameCore::PlayerTypes) const@plt>
    0x278d437: mov    ebx,eax
    0x278d439: mov    rdi,QWORD PTR [rsp+0x10]
    0x278d43e: mov    esi,r14d
    0x278d441: call   1fb97c0 <GameCore::Cache::Game::Eras::GetPlayerThresholdBaseline(GameCore::PlayerTypes) const@plt>
    0x278d446: mov    ebp,eax
    0x278d448: lea    rdi,[rsp+0x18]
    0x278d44d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278d452: lea    rdi,[rsp+0x88]
    0x278d45a: lea    rsi,[rsp+0x20]
    0x278d45f: mov    rdx,rax
    0x278d462: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278d467: sub    ebx,ebp
    0x278d469: lea    rdi,[rsp+0x88]
    0x278d471: mov    esi,ebx
    0x278d473: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278d478: lea    rdi,[rsp+0x88]
    0x278d480: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278d485: lea    rdi,[rsp+0x48]
    0x278d48a: lea    rsi,[rsp+0x20]
    0x278d48f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278d494: lea    rdi,[rsp+0x30]
    0x278d499: lea    rdx,[rsp+0x48]
    0x278d49e: mov    esi,0x1
    0x278d4a3: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x278d4a8: lea    rdi,[rsp+0x48]
    0x278d4ad: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d4b2: mov    esi,0x1
    0x278d4b7: mov    rdi,r13
    0x278d4ba: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278d4bf: lea    rdi,[rsp+0x58]
    0x278d4c4: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278d4c9: test   eax,eax
    0x278d4cb: je     278d5e7
    0x278d4d1: mov    DWORD PTR [rsp+0xc],0x2
    0x278d4d9: xor    ebx,ebx
    0x278d4db: lea    rbp,[rsp+0x58]
    0x278d4e0: lea    r15,[rsp+0x40]
    0x278d4e5: lea    r12,[rsp+0xa0]
    0x278d4ed: nop    DWORD PTR [rax]
    0x278d4f0: mov    rdi,rbp
    0x278d4f3: mov    esi,ebx
    0x278d4f5: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278d4fa: cmp    DWORD PTR [rax],0x0
    0x278d4fd: je     278d5d4
    0x278d503: xor    esi,esi
    0x278d505: mov    edx,0x1
    0x278d50a: mov    rdi,r13
    0x278d50d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d512: mov    edx,0xffffffff
    0x278d517: lea    rdi,[rsp+0xb8]
    0x278d51f: mov    rsi,r13
    0x278d522: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278d527: xor    r8d,r8d
    0x278d52a: mov    rdi,r15
    0x278d52d: mov    rsi,QWORD PTR [rsp+0x10]
    0x278d532: mov    edx,ebx
    0x278d534: call   1e0eed0 <GameCore::Cache::Lua::IGameEras::GetTextForThresholdShiftType(GameCore::Cache::Game::Eras*, GameCore::Game::Eras::ThresholdShiftTypes, GameCore::PlayerTypes, bool)@plt>
    0x278d539: mov    rdi,rbp
    0x278d53c: mov    esi,ebx
    0x278d53e: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278d543: mov    rdi,r15
    0x278d546: mov    r14d,DWORD PTR [rax]
    0x278d549: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278d54e: mov    rdi,r12
    0x278d551: lea    rsi,[rsp+0xb8]
    0x278d559: mov    rdx,rax
    0x278d55c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278d561: mov    rdi,r12
    0x278d564: mov    esi,r14d
    0x278d567: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278d56c: mov    rdi,r12
    0x278d56f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278d574: lea    rdi,[rsp+0x78]
    0x278d579: lea    rsi,[rsp+0xb8]
    0x278d581: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278d586: lea    rdi,[rsp+0x30]
    0x278d58b: mov    ebp,DWORD PTR [rsp+0xc]
    0x278d58f: mov    esi,ebp
    0x278d591: lea    r14,[rsp+0x78]
    0x278d596: mov    rdx,r14
    0x278d599: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x278d59e: add    ebp,0x1
    0x278d5a1: mov    DWORD PTR [rsp+0xc],ebp
    0x278d5a5: mov    rdi,r14
    0x278d5a8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d5ad: mov    esi,0x1
    0x278d5b2: mov    rdi,r13
    0x278d5b5: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278d5ba: mov    rdi,r15
    0x278d5bd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d5c2: lea    rdi,[rsp+0xb8]
    0x278d5ca: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d5cf: lea    rbp,[rsp+0x58]
    0x278d5d4: add    ebx,0x1
    0x278d5d7: mov    rdi,rbp
    0x278d5da: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278d5df: cmp    ebx,eax
    0x278d5e1: jb     278d4f0
    0x278d5e7: lea    rdi,[rsp+0x18]
    0x278d5ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d5f1: lea    rdi,[rsp+0x20]
    0x278d5f6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d5fb: lea    rdi,[rsp+0x30]
    0x278d600: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d605: lea    rdi,[rsp+0x58]
    0x278d60a: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d60f: mov    eax,0x1
    0x278d614: add    rsp,0x138
    0x278d61b: pop    rbx
    0x278d61c: pop    r12
    0x278d61e: pop    r13
    0x278d620: pop    r14
    0x278d622: pop    r15
    0x278d624: pop    rbp
    0x278d625: ret
    0x278d626: mov    rbx,rax
    0x278d629: lea    rdi,[rsp+0x48]
    0x278d62e: jmp    278d6c8
    0x278d633: mov    rbx,rax
    0x278d636: lea    rdi,[rsp+0x88]
    0x278d63e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278d643: jmp    278d6cd
    0x278d648: mov    rbx,rax
    0x278d64b: jmp    278d6d7
    0x278d650: mov    rbx,rax
    0x278d653: jmp    278d6e1
    0x278d658: mov    rbx,rax
    0x278d65b: jmp    278d6e1
    0x278d660: mov    rbx,rax
    0x278d663: jmp    278d6eb
    0x278d668: mov    rbx,rax
    0x278d66b: jmp    278d6eb
    0x278d66d: mov    rbx,rax
    0x278d670: jmp    278d6eb
    0x278d672: mov    rbx,rax
    0x278d675: lea    rdi,[rsp+0xb8]
    0x278d67d: call   1e2f960 <Localization::String::~String()@plt>
    0x278d682: jmp    278d6d7
    0x278d684: jmp    278d6ae
    0x278d686: mov    rbx,rax
    0x278d689: lea    rdi,[rsp+0x78]
    0x278d68e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d693: jmp    278d6b6
    0x278d695: mov    rbx,rax
    0x278d698: lea    rdi,[rsp+0xa0]
    0x278d6a0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278d6a5: jmp    278d6b6
    0x278d6a7: mov    rbx,rax
    0x278d6aa: jmp    278d6c0
    0x278d6ac: jmp    278d6ae
    0x278d6ae: mov    rbx,rax
    0x278d6b1: jmp    278d6cd
    0x278d6b3: mov    rbx,rax
    0x278d6b6: lea    rdi,[rsp+0x40]
    0x278d6bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d6c0: lea    rdi,[rsp+0xb8]
    0x278d6c8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d6cd: lea    rdi,[rsp+0x18]
    0x278d6d2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d6d7: lea    rdi,[rsp+0x20]
    0x278d6dc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d6e1: lea    rdi,[rsp+0x30]
    0x278d6e6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d6eb: lea    rdi,[rsp+0x58]
    0x278d6f0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d6f5: mov    rdi,rbx
    0x278d6f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278d320";
}
// XP2 pending 0x278d700
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerDarkAgeThresholdBreakdown(lua_State * L) {
    /* XP2 assembly
    0x278d700: push   rbp
    0x278d701: push   r15
    0x278d703: push   r14
    0x278d705: push   r13
    0x278d707: push   r12
    0x278d709: push   rbx
    0x278d70a: sub    rsp,0x138
    0x278d711: mov    r13,rdi
    0x278d714: mov    ebx,0x1
    0x278d719: mov    esi,0x1
    0x278d71e: mov    edx,0x1
    0x278d723: call   1f6a8e0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::GetInstance(lua_State*, int, bool)@plt>
    0x278d728: mov    rbp,rax
    0x278d72b: mov    esi,0x2
    0x278d730: mov    rdi,r13
    0x278d733: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x278d738: mov    r14d,eax
    0x278d73b: lea    r12,[rsp+0x58]
    0x278d740: mov    rdi,r12
    0x278d743: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278d748: mov    QWORD PTR [rsp+0x10],rbp
    0x278d74d: mov    rdi,rbp
    0x278d750: mov    esi,r14d
    0x278d753: mov    rdx,r12
    0x278d756: call   1e5bf60 <GameCore::Cache::Game::Eras::GetPlayerThresholdShifts(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278d75b: lea    r12,[rsp+0x58]
    0x278d760: mov    rdi,r12
    0x278d763: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x278d768: mov    rbp,rax
    0x278d76b: mov    rdi,r12
    0x278d76e: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x278d773: cmp    rbp,rax
    0x278d776: je     278d790
    0x278d778: mov    ebx,0x1
    0x278d77d: nop    DWORD PTR [rax]
    0x278d780: cmp    DWORD PTR [rbp+0x0],0x1
    0x278d784: sbb    ebx,0xffffffff
    0x278d787: add    rbp,0x4
    0x278d78b: cmp    rax,rbp
    0x278d78e: jne    278d780
    0x278d790: xor    edx,edx
    0x278d792: mov    rdi,r13
    0x278d795: mov    esi,ebx
    0x278d797: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d79c: lea    rdi,[rsp+0x30]
    0x278d7a1: mov    edx,0xffffffff
    0x278d7a6: mov    rsi,r13
    0x278d7a9: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278d7ae: xor    esi,esi
    0x278d7b0: mov    edx,0x1
    0x278d7b5: mov    rdi,r13
    0x278d7b8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d7bd: lea    rdi,[rsp+0x20]
    0x278d7c2: mov    edx,0xffffffff
    0x278d7c7: mov    rsi,r13
    0x278d7ca: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278d7cf: lea    rsi,[rip+0x780462]        # 2f0dc38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x418>
    0x278d7d6: lea    rdi,[rsp+0xb8]
    0x278d7de: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278d7e3: lea    rdi,[rsp+0xb8]
    0x278d7eb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x278d7f0: lea    rdi,[rsp+0x18]
    0x278d7f5: mov    rsi,rax
    0x278d7f8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x278d7fd: lea    rdi,[rsp+0xb8]
    0x278d805: call   1e2f960 <Localization::String::~String()@plt>
    0x278d80a: mov    rdi,QWORD PTR [rsp+0x10]
    0x278d80f: mov    esi,r14d
    0x278d812: call   1e1b370 <GameCore::Cache::Game::Eras::GetPlayerDarkAgeBaseThreshold(GameCore::PlayerTypes) const@plt>
    0x278d817: mov    ebx,eax
    0x278d819: mov    rdi,QWORD PTR [rsp+0x10]
    0x278d81e: mov    esi,r14d
    0x278d821: call   1fb97c0 <GameCore::Cache::Game::Eras::GetPlayerThresholdBaseline(GameCore::PlayerTypes) const@plt>
    0x278d826: mov    ebp,eax
    0x278d828: lea    rdi,[rsp+0x18]
    0x278d82d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278d832: lea    rdi,[rsp+0x88]
    0x278d83a: lea    rsi,[rsp+0x20]
    0x278d83f: mov    rdx,rax
    0x278d842: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278d847: sub    ebx,ebp
    0x278d849: lea    rdi,[rsp+0x88]
    0x278d851: mov    esi,ebx
    0x278d853: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278d858: lea    rdi,[rsp+0x88]
    0x278d860: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278d865: lea    rdi,[rsp+0x48]
    0x278d86a: lea    rsi,[rsp+0x20]
    0x278d86f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278d874: lea    rdi,[rsp+0x30]
    0x278d879: lea    rdx,[rsp+0x48]
    0x278d87e: mov    esi,0x1
    0x278d883: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x278d888: lea    rdi,[rsp+0x48]
    0x278d88d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d892: mov    esi,0x1
    0x278d897: mov    rdi,r13
    0x278d89a: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278d89f: lea    rdi,[rsp+0x58]
    0x278d8a4: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278d8a9: test   eax,eax
    0x278d8ab: je     278d9c7
    0x278d8b1: mov    DWORD PTR [rsp+0xc],0x2
    0x278d8b9: xor    ebx,ebx
    0x278d8bb: lea    rbp,[rsp+0x58]
    0x278d8c0: lea    r15,[rsp+0x40]
    0x278d8c5: lea    r12,[rsp+0xa0]
    0x278d8cd: nop    DWORD PTR [rax]
    0x278d8d0: mov    rdi,rbp
    0x278d8d3: mov    esi,ebx
    0x278d8d5: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278d8da: cmp    DWORD PTR [rax],0x0
    0x278d8dd: je     278d9b4
    0x278d8e3: xor    esi,esi
    0x278d8e5: mov    edx,0x1
    0x278d8ea: mov    rdi,r13
    0x278d8ed: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278d8f2: mov    edx,0xffffffff
    0x278d8f7: lea    rdi,[rsp+0xb8]
    0x278d8ff: mov    rsi,r13
    0x278d902: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x278d907: xor    r8d,r8d
    0x278d90a: mov    rdi,r15
    0x278d90d: mov    rsi,QWORD PTR [rsp+0x10]
    0x278d912: mov    edx,ebx
    0x278d914: call   1e0eed0 <GameCore::Cache::Lua::IGameEras::GetTextForThresholdShiftType(GameCore::Cache::Game::Eras*, GameCore::Game::Eras::ThresholdShiftTypes, GameCore::PlayerTypes, bool)@plt>
    0x278d919: mov    rdi,rbp
    0x278d91c: mov    esi,ebx
    0x278d91e: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278d923: mov    rdi,r15
    0x278d926: mov    r14d,DWORD PTR [rax]
    0x278d929: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x278d92e: mov    rdi,r12
    0x278d931: lea    rsi,[rsp+0xb8]
    0x278d939: mov    rdx,rax
    0x278d93c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x278d941: mov    rdi,r12
    0x278d944: mov    esi,r14d
    0x278d947: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x278d94c: mov    rdi,r12
    0x278d94f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278d954: lea    rdi,[rsp+0x78]
    0x278d959: lea    rsi,[rsp+0xb8]
    0x278d961: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x278d966: lea    rdi,[rsp+0x30]
    0x278d96b: mov    ebp,DWORD PTR [rsp+0xc]
    0x278d96f: mov    esi,ebp
    0x278d971: lea    r14,[rsp+0x78]
    0x278d976: mov    rdx,r14
    0x278d979: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x278d97e: add    ebp,0x1
    0x278d981: mov    DWORD PTR [rsp+0xc],ebp
    0x278d985: mov    rdi,r14
    0x278d988: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d98d: mov    esi,0x1
    0x278d992: mov    rdi,r13
    0x278d995: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278d99a: mov    rdi,r15
    0x278d99d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d9a2: lea    rdi,[rsp+0xb8]
    0x278d9aa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d9af: lea    rbp,[rsp+0x58]
    0x278d9b4: add    ebx,0x1
    0x278d9b7: mov    rdi,rbp
    0x278d9ba: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278d9bf: cmp    ebx,eax
    0x278d9c1: jb     278d8d0
    0x278d9c7: lea    rdi,[rsp+0x18]
    0x278d9cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278d9d1: lea    rdi,[rsp+0x20]
    0x278d9d6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d9db: lea    rdi,[rsp+0x30]
    0x278d9e0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278d9e5: lea    rdi,[rsp+0x58]
    0x278d9ea: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278d9ef: mov    eax,0x1
    0x278d9f4: add    rsp,0x138
    0x278d9fb: pop    rbx
    0x278d9fc: pop    r12
    0x278d9fe: pop    r13
    0x278da00: pop    r14
    0x278da02: pop    r15
    0x278da04: pop    rbp
    0x278da05: ret
    0x278da06: mov    rbx,rax
    0x278da09: lea    rdi,[rsp+0x48]
    0x278da0e: jmp    278daa8
    0x278da13: mov    rbx,rax
    0x278da16: lea    rdi,[rsp+0x88]
    0x278da1e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278da23: jmp    278daad
    0x278da28: mov    rbx,rax
    0x278da2b: jmp    278dab7
    0x278da30: mov    rbx,rax
    0x278da33: jmp    278dac1
    0x278da38: mov    rbx,rax
    0x278da3b: jmp    278dac1
    0x278da40: mov    rbx,rax
    0x278da43: jmp    278dacb
    0x278da48: mov    rbx,rax
    0x278da4b: jmp    278dacb
    0x278da4d: mov    rbx,rax
    0x278da50: jmp    278dacb
    0x278da52: mov    rbx,rax
    0x278da55: lea    rdi,[rsp+0xb8]
    0x278da5d: call   1e2f960 <Localization::String::~String()@plt>
    0x278da62: jmp    278dab7
    0x278da64: jmp    278da8e
    0x278da66: mov    rbx,rax
    0x278da69: lea    rdi,[rsp+0x78]
    0x278da6e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278da73: jmp    278da96
    0x278da75: mov    rbx,rax
    0x278da78: lea    rdi,[rsp+0xa0]
    0x278da80: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x278da85: jmp    278da96
    0x278da87: mov    rbx,rax
    0x278da8a: jmp    278daa0
    0x278da8c: jmp    278da8e
    0x278da8e: mov    rbx,rax
    0x278da91: jmp    278daad
    0x278da93: mov    rbx,rax
    0x278da96: lea    rdi,[rsp+0x40]
    0x278da9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278daa0: lea    rdi,[rsp+0xb8]
    0x278daa8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278daad: lea    rdi,[rsp+0x18]
    0x278dab2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x278dab7: lea    rdi,[rsp+0x20]
    0x278dabc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278dac1: lea    rdi,[rsp+0x30]
    0x278dac6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x278dacb: lea    rdi,[rsp+0x58]
    0x278dad0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278dad5: mov    rdi,rbx
    0x278dad8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278d700";
}
// XP2 pending 0x278e870
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousGoldenAgeThreshold(lua_State * L) {
    /* XP2 assembly
    0x278e870: mov    rsi,QWORD PTR [rip+0x137d899]        # 3b0c110 <GameCore::Cache::Game::Eras::GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes) const+0x13c0550>
    0x278e877: xor    edx,edx
    0x278e879: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e870";
}
// XP2 pending 0x278e880
int32 GameCore::Cache::Lua::IGameEras::lGetPlayerPreviousDarkAgeThreshold(lua_State * L) {
    /* XP2 assembly
    0x278e880: mov    rsi,QWORD PTR [rip+0x137fc59]        # 3b0e4e0 <GameCore::Cache::Game::Eras::GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes) const+0x13c28e0>
    0x278e887: xor    edx,edx
    0x278e889: jmp    1ed8fc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e880";
}
// XP2 pending 0x278e890
int32 GameCore::Cache::Lua::IGameEras::lIsPlayerAlwaysAllowedCommemorationQuest(lua_State * L) {
    /* XP2 assembly
    0x278e890: mov    rsi,QWORD PTR [rip+0x1377da9]        # 3b06640 <GameCore::Cache::Game::Eras::IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes) const+0x13baa00>
    0x278e897: xor    edx,edx
    0x278e899: jmp    1e3f6f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278e890";
}
// XP2 pending 0x278e8a0
int32 GameCore::Cache::Lua::IGameEras::lGetFinalEra(lua_State * L) {
    /* XP2 assembly
    0x278e8a0: mov    rsi,QWORD PTR [rip+0x1387369]        # 3b15c10 <GameCore::Cache::Game::Eras::GetFinalEra() const+0x13c9f90>
    0x278e8a7: xor    edx,edx
    0x278e8a9: jmp    1f85280 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>::BasicLuaMethod<GameCore::EraTypes>(lua_State*, GameCore::EraTypes (GameCore::Cache::Game::Eras::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x278e8a0";
}
// XP2 pending 0x278daf0
String::Basic GameCore::Cache::Lua::IGameEras::GetTextForEraScoreType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::EraScoreTypes eEraScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra) {
    /* XP2 assembly
    0x278daf0: push   rbp
    0x278daf1: push   r15
    0x278daf3: push   r14
    0x278daf5: push   r12
    0x278daf7: push   rbx
    0x278daf8: sub    rsp,0x100
    0x278daff: mov    r12d,r8d
    0x278db02: mov    r14d,ecx
    0x278db05: mov    ebx,edx
    0x278db07: mov    rbp,rsi
    0x278db0a: mov    r15,rdi
    0x278db0d: lea    rsi,[rip+0x780157]        # 2f0dc6b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x44b>
    0x278db14: lea    rdi,[rsp+0x80]
    0x278db1c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278db21: test   rbp,rbp
    0x278db24: je     278e30f
    0x278db2a: cmp    ebx,0x15
    0x278db2d: ja     278e30f
    0x278db33: mov    eax,ebx
    0x278db35: lea    rcx,[rip+0x77fd44]        # 2f0d880 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x60>
    0x278db3c: movsxd rax,DWORD PTR [rcx+rax*4]
    0x278db40: add    rax,rcx
    0x278db43: jmp    rax
    0x278db45: lea    rsi,[rip+0x78014d]        # 2f0dc99 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x479>
    0x278db4c: mov    rdi,rsp
    0x278db4f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278db54: lea    rdi,[rsp+0x80]
    0x278db5c: mov    rsi,rsp
    0x278db5f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278db64: mov    rdi,rsp
    0x278db67: call   1e2f960 <Localization::String::~String()@plt>
    0x278db6c: jmp    278e30f
    0x278db71: lea    rsi,[rip+0x78014e]        # 2f0dcc6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x4a6>
    0x278db78: mov    rdi,rsp
    0x278db7b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278db80: lea    rdi,[rsp+0x80]
    0x278db88: mov    rsi,rsp
    0x278db8b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278db90: mov    rdi,rsp
    0x278db93: call   1e2f960 <Localization::String::~String()@plt>
    0x278db98: test   r12b,r12b
    0x278db9b: je     278e09a
    0x278dba1: mov    rdi,rbp
    0x278dba4: mov    esi,r14d
    0x278dba7: call   1f02210 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerTechBoost(GameCore::PlayerTypes) const@plt>
    0x278dbac: jmp    278e0a5
    0x278dbb1: lea    rsi,[rip+0x780139]        # 2f0dcf1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x4d1>
    0x278dbb8: mov    rdi,rsp
    0x278dbbb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dbc0: lea    rdi,[rsp+0x80]
    0x278dbc8: mov    rsi,rsp
    0x278dbcb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dbd0: mov    rdi,rsp
    0x278dbd3: call   1e2f960 <Localization::String::~String()@plt>
    0x278dbd8: test   r12b,r12b
    0x278dbdb: je     278e0b9
    0x278dbe1: mov    rdi,rbp
    0x278dbe4: mov    esi,r14d
    0x278dbe7: call   1f8ef20 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCivicBoost(GameCore::PlayerTypes) const@plt>
    0x278dbec: jmp    278e0c4
    0x278dbf1: lea    rsi,[rip+0x780125]        # 2f0dd1d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x4fd>
    0x278dbf8: mov    rdi,rsp
    0x278dbfb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dc00: lea    rdi,[rsp+0x80]
    0x278dc08: mov    rsi,rsp
    0x278dc0b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dc10: mov    rdi,rsp
    0x278dc13: call   1e2f960 <Localization::String::~String()@plt>
    0x278dc18: test   r12b,r12b
    0x278dc1b: je     278e0d8
    0x278dc21: mov    rdi,rbp
    0x278dc24: mov    esi,r14d
    0x278dc27: call   1ed57d0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCityReligionConversion(GameCore::PlayerTypes) const@plt>
    0x278dc2c: jmp    278e0e3
    0x278dc31: lea    rsi,[rip+0x78011e]        # 2f0dd56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x536>
    0x278dc38: mov    rdi,rsp
    0x278dc3b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dc40: lea    rdi,[rsp+0x80]
    0x278dc48: mov    rsi,rsp
    0x278dc4b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dc50: mov    rdi,rsp
    0x278dc53: call   1e2f960 <Localization::String::~String()@plt>
    0x278dc58: test   r12b,r12b
    0x278dc5b: je     278e0f7
    0x278dc61: mov    rdi,rbp
    0x278dc64: mov    esi,r14d
    0x278dc67: call   1e50ad0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerDistrictConstructed(GameCore::PlayerTypes) const@plt>
    0x278dc6c: jmp    278e102
    0x278dc71: lea    rsi,[rip+0x780114]        # 2f0dd8c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x56c>
    0x278dc78: mov    rdi,rsp
    0x278dc7b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dc80: lea    rdi,[rsp+0x80]
    0x278dc88: mov    rsi,rsp
    0x278dc8b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dc90: mov    rdi,rsp
    0x278dc93: call   1e2f960 <Localization::String::~String()@plt>
    0x278dc98: test   r12b,r12b
    0x278dc9b: je     278e116
    0x278dca1: mov    rdi,rbp
    0x278dca4: mov    esi,r14d
    0x278dca7: call   1ee09a0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCorpsKilled(GameCore::PlayerTypes) const@plt>
    0x278dcac: jmp    278e121
    0x278dcb1: lea    rsi,[rip+0x7800ff]        # 2f0ddb7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x597>
    0x278dcb8: mov    rdi,rsp
    0x278dcbb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dcc0: lea    rdi,[rsp+0x80]
    0x278dcc8: mov    rsi,rsp
    0x278dccb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dcd0: mov    rdi,rsp
    0x278dcd3: call   1e2f960 <Localization::String::~String()@plt>
    0x278dcd8: test   r12b,r12b
    0x278dcdb: je     278e135
    0x278dce1: mov    rdi,rbp
    0x278dce4: mov    esi,r14d
    0x278dce7: call   1f66330 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerArmyKilled(GameCore::PlayerTypes) const@plt>
    0x278dcec: jmp    278e140
    0x278dcf1: lea    rsi,[rip+0x7800e9]        # 2f0dde1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x5c1>
    0x278dcf8: mov    rdi,rsp
    0x278dcfb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dd00: lea    rdi,[rsp+0x80]
    0x278dd08: mov    rsi,rsp
    0x278dd0b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dd10: mov    rdi,rsp
    0x278dd13: call   1e2f960 <Localization::String::~String()@plt>
    0x278dd18: test   r12b,r12b
    0x278dd1b: je     278e154
    0x278dd21: mov    rdi,rbp
    0x278dd24: mov    esi,r14d
    0x278dd27: call   1ee7480 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerTradeRouteCompleted(GameCore::PlayerTypes) const@plt>
    0x278dd2c: jmp    278e15f
    0x278dd31: lea    rsi,[rip+0x7800e0]        # 2f0de18 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x5f8>
    0x278dd38: mov    rdi,rsp
    0x278dd3b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dd40: lea    rdi,[rsp+0x80]
    0x278dd48: mov    rsi,rsp
    0x278dd4b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dd50: mov    rdi,rsp
    0x278dd53: call   1e2f960 <Localization::String::~String()@plt>
    0x278dd58: test   r12b,r12b
    0x278dd5b: je     278e173
    0x278dd61: mov    rdi,rbp
    0x278dd64: mov    esi,r14d
    0x278dd67: call   1f5e6a0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerContinentDiscovered(GameCore::PlayerTypes) const@plt>
    0x278dd6c: lea    rdi,[rsp+0x80]
    0x278dd74: mov    esi,eax
    0x278dd76: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278dd7b: mov    rdi,rbp
    0x278dd7e: mov    esi,r14d
    0x278dd81: call   1f73aa0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes) const@plt>
    0x278dd86: lea    rdi,[rsp+0x80]
    0x278dd8e: mov    esi,eax
    0x278dd90: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278dd95: jmp    278e30f
    0x278dd9a: lea    rsi,[rip+0x7800a6]        # 2f0de47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x627>
    0x278dda1: mov    rdi,rsp
    0x278dda4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dda9: lea    rdi,[rsp+0x80]
    0x278ddb1: mov    rsi,rsp
    0x278ddb4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278ddb9: mov    rdi,rsp
    0x278ddbc: call   1e2f960 <Localization::String::~String()@plt>
    0x278ddc1: test   r12b,r12b
    0x278ddc4: je     278e1ac
    0x278ddca: mov    rdi,rbp
    0x278ddcd: mov    esi,r14d
    0x278ddd0: call   1e958e0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes) const@plt>
    0x278ddd5: jmp    278e1b7
    0x278ddda: lea    rsi,[rip+0x7800a2]        # 2f0de83 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x663>
    0x278dde1: mov    rdi,rsp
    0x278dde4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dde9: lea    rdi,[rsp+0x80]
    0x278ddf1: mov    rsi,rsp
    0x278ddf4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278ddf9: mov    rdi,rsp
    0x278ddfc: call   1e2f960 <Localization::String::~String()@plt>
    0x278de01: test   r12b,r12b
    0x278de04: je     278e1cb
    0x278de0a: mov    rdi,rbp
    0x278de0d: mov    esi,r14d
    0x278de10: call   1ed5e10 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278de15: jmp    278e1d6
    0x278de1a: lea    rsi,[rip+0x7800a0]        # 2f0dec1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x6a1>
    0x278de21: mov    rdi,rsp
    0x278de24: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278de29: lea    rdi,[rsp+0x80]
    0x278de31: mov    rsi,rsp
    0x278de34: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278de39: mov    rdi,rsp
    0x278de3c: call   1e2f960 <Localization::String::~String()@plt>
    0x278de41: test   r12b,r12b
    0x278de44: je     278e1ea
    0x278de4a: mov    rdi,rbp
    0x278de4d: mov    esi,r14d
    0x278de50: call   1e0ace0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278de55: jmp    278e1f5
    0x278de5a: lea    rsi,[rip+0x78009e]        # 2f0deff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x6df>
    0x278de61: mov    rdi,rsp
    0x278de64: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278de69: lea    rdi,[rsp+0x80]
    0x278de71: mov    rsi,rsp
    0x278de74: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278de79: mov    rdi,rsp
    0x278de7c: call   1e2f960 <Localization::String::~String()@plt>
    0x278de81: test   r12b,r12b
    0x278de84: je     278e209
    0x278de8a: mov    rdi,rbp
    0x278de8d: mov    esi,r14d
    0x278de90: call   1ed62a0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278de95: jmp    278e214
    0x278de9a: lea    rsi,[rip+0x78009e]        # 2f0df3f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x71f>
    0x278dea1: mov    rdi,rsp
    0x278dea4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dea9: lea    rdi,[rsp+0x80]
    0x278deb1: mov    rsi,rsp
    0x278deb4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278deb9: mov    rdi,rsp
    0x278debc: call   1e2f960 <Localization::String::~String()@plt>
    0x278dec1: test   r12b,r12b
    0x278dec4: je     278e228
    0x278deca: mov    rdi,rbp
    0x278decd: mov    esi,r14d
    0x278ded0: call   1f63f70 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278ded5: jmp    278e233
    0x278deda: lea    rsi,[rip+0x78009f]        # 2f0df80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x760>
    0x278dee1: mov    rdi,rsp
    0x278dee4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dee9: lea    rdi,[rsp+0x80]
    0x278def1: mov    rsi,rsp
    0x278def4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278def9: mov    rdi,rsp
    0x278defc: call   1e2f960 <Localization::String::~String()@plt>
    0x278df01: test   r12b,r12b
    0x278df04: je     278e247
    0x278df0a: mov    rdi,rbp
    0x278df0d: mov    esi,r14d
    0x278df10: call   1e0df10 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerSpySuccessfulMission(GameCore::PlayerTypes) const@plt>
    0x278df15: jmp    278e252
    0x278df1a: lea    rsi,[rip+0x78008b]        # 2f0dfac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x78c>
    0x278df21: mov    rdi,rsp
    0x278df24: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278df29: lea    rdi,[rsp+0x80]
    0x278df31: mov    rsi,rsp
    0x278df34: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278df39: mov    rdi,rsp
    0x278df3c: call   1e2f960 <Localization::String::~String()@plt>
    0x278df41: test   r12b,r12b
    0x278df44: je     278e266
    0x278df4a: mov    rdi,rbp
    0x278df4d: mov    esi,r14d
    0x278df50: call   1e55a80 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerArtifactExtracted(GameCore::PlayerTypes) const@plt>
    0x278df55: jmp    278e271
    0x278df5a: lea    rsi,[rip+0x78007f]        # 2f0dfe0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x7c0>
    0x278df61: mov    rdi,rsp
    0x278df64: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278df69: lea    rdi,[rsp+0x80]
    0x278df71: mov    rsi,rsp
    0x278df74: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278df79: mov    rdi,rsp
    0x278df7c: call   1e2f960 <Localization::String::~String()@plt>
    0x278df81: test   r12b,r12b
    0x278df84: je     278e285
    0x278df8a: mov    rdi,rbp
    0x278df8d: mov    esi,r14d
    0x278df90: call   1fa5a00 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerGreatPersonEarned(GameCore::PlayerTypes) const@plt>
    0x278df95: jmp    278e290
    0x278df9a: lea    rsi,[rip+0x780072]        # 2f0e013 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x7f3>
    0x278dfa1: mov    rdi,rsp
    0x278dfa4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dfa9: lea    rdi,[rsp+0x80]
    0x278dfb1: mov    rsi,rsp
    0x278dfb4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dfb9: mov    rdi,rsp
    0x278dfbc: call   1e2f960 <Localization::String::~String()@plt>
    0x278dfc1: test   r12b,r12b
    0x278dfc4: je     278e2a1
    0x278dfca: mov    rdi,rbp
    0x278dfcd: mov    esi,r14d
    0x278dfd0: call   1e1abb0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCurrentTech(GameCore::PlayerTypes) const@plt>
    0x278dfd5: jmp    278e2ac
    0x278dfda: lea    rsi,[rip+0x78006a]        # 2f0e04b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x82b>
    0x278dfe1: mov    rdi,rsp
    0x278dfe4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278dfe9: lea    rdi,[rsp+0x80]
    0x278dff1: mov    rsi,rsp
    0x278dff4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278dff9: mov    rdi,rsp
    0x278dffc: call   1e2f960 <Localization::String::~String()@plt>
    0x278e001: test   r12b,r12b
    0x278e004: je     278e2bd
    0x278e00a: mov    rdi,rbp
    0x278e00d: mov    esi,r14d
    0x278e010: call   1f814f0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerCurrentCivic(GameCore::PlayerTypes) const@plt>
    0x278e015: jmp    278e2c8
    0x278e01a: lea    rsi,[rip+0x780063]        # 2f0e084 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x864>
    0x278e021: mov    rdi,rsp
    0x278e024: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e029: lea    rdi,[rsp+0x80]
    0x278e031: mov    rsi,rsp
    0x278e034: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e039: mov    rdi,rsp
    0x278e03c: call   1e2f960 <Localization::String::~String()@plt>
    0x278e041: test   r12b,r12b
    0x278e044: je     278e2d9
    0x278e04a: mov    rdi,rbp
    0x278e04d: mov    esi,r14d
    0x278e050: call   1edbfb0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes) const@plt>
    0x278e055: jmp    278e2e4
    0x278e05a: lea    rsi,[rip+0x780064]        # 2f0e0c5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x8a5>
    0x278e061: mov    rdi,rsp
    0x278e064: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e069: lea    rdi,[rsp+0x80]
    0x278e071: mov    rsi,rsp
    0x278e074: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e079: mov    rdi,rsp
    0x278e07c: call   1e2f960 <Localization::String::~String()@plt>
    0x278e081: test   r12b,r12b
    0x278e084: je     278e2f5
    0x278e08a: mov    rdi,rbp
    0x278e08d: mov    esi,r14d
    0x278e090: call   1e68ea0 <GameCore::Cache::Game::Eras::GetPlayerPreviousEraScorePerUnitPromotionEarned(GameCore::PlayerTypes) const@plt>
    0x278e095: jmp    278e300
    0x278e09a: mov    rdi,rbp
    0x278e09d: mov    esi,r14d
    0x278e0a0: call   1e020e0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerTechBoost(GameCore::PlayerTypes) const@plt>
    0x278e0a5: lea    rdi,[rsp+0x80]
    0x278e0ad: mov    esi,eax
    0x278e0af: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e0b4: jmp    278e30f
    0x278e0b9: mov    rdi,rbp
    0x278e0bc: mov    esi,r14d
    0x278e0bf: call   1f21760 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCivicBoost(GameCore::PlayerTypes) const@plt>
    0x278e0c4: lea    rdi,[rsp+0x80]
    0x278e0cc: mov    esi,eax
    0x278e0ce: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e0d3: jmp    278e30f
    0x278e0d8: mov    rdi,rbp
    0x278e0db: mov    esi,r14d
    0x278e0de: call   1edf4b0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCityReligionConversion(GameCore::PlayerTypes) const@plt>
    0x278e0e3: lea    rdi,[rsp+0x80]
    0x278e0eb: mov    esi,eax
    0x278e0ed: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e0f2: jmp    278e30f
    0x278e0f7: mov    rdi,rbp
    0x278e0fa: mov    esi,r14d
    0x278e0fd: call   1f14860 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerDistrictConstructed(GameCore::PlayerTypes) const@plt>
    0x278e102: lea    rdi,[rsp+0x80]
    0x278e10a: mov    esi,eax
    0x278e10c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e111: jmp    278e30f
    0x278e116: mov    rdi,rbp
    0x278e119: mov    esi,r14d
    0x278e11c: call   1f182a0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCorpsKilled(GameCore::PlayerTypes) const@plt>
    0x278e121: lea    rdi,[rsp+0x80]
    0x278e129: mov    esi,eax
    0x278e12b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e130: jmp    278e30f
    0x278e135: mov    rdi,rbp
    0x278e138: mov    esi,r14d
    0x278e13b: call   1f2b1d0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerArmyKilled(GameCore::PlayerTypes) const@plt>
    0x278e140: lea    rdi,[rsp+0x80]
    0x278e148: mov    esi,eax
    0x278e14a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e14f: jmp    278e30f
    0x278e154: mov    rdi,rbp
    0x278e157: mov    esi,r14d
    0x278e15a: call   1f48f10 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerTradeRouteCompleted(GameCore::PlayerTypes) const@plt>
    0x278e15f: lea    rdi,[rsp+0x80]
    0x278e167: mov    esi,eax
    0x278e169: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e16e: jmp    278e30f
    0x278e173: mov    rdi,rbp
    0x278e176: mov    esi,r14d
    0x278e179: call   1f91500 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerContinentDiscovered(GameCore::PlayerTypes) const@plt>
    0x278e17e: lea    rdi,[rsp+0x80]
    0x278e186: mov    esi,eax
    0x278e188: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e18d: mov    rdi,rbp
    0x278e190: mov    esi,r14d
    0x278e193: call   1e91220 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes) const@plt>
    0x278e198: lea    rdi,[rsp+0x80]
    0x278e1a0: mov    esi,eax
    0x278e1a2: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e1a7: jmp    278e30f
    0x278e1ac: mov    rdi,rbp
    0x278e1af: mov    esi,r14d
    0x278e1b2: call   1eeb4f0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes) const@plt>
    0x278e1b7: lea    rdi,[rsp+0x80]
    0x278e1bf: mov    esi,eax
    0x278e1c1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e1c6: jmp    278e30f
    0x278e1cb: mov    rdi,rbp
    0x278e1ce: mov    esi,r14d
    0x278e1d1: call   1fb46a0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278e1d6: lea    rdi,[rsp+0x80]
    0x278e1de: mov    esi,eax
    0x278e1e0: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e1e5: jmp    278e30f
    0x278e1ea: mov    rdi,rbp
    0x278e1ed: mov    esi,r14d
    0x278e1f0: call   1fa4160 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278e1f5: lea    rdi,[rsp+0x80]
    0x278e1fd: mov    esi,eax
    0x278e1ff: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e204: jmp    278e30f
    0x278e209: mov    rdi,rbp
    0x278e20c: mov    esi,r14d
    0x278e20f: call   1e53a40 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278e214: lea    rdi,[rsp+0x80]
    0x278e21c: mov    esi,eax
    0x278e21e: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e223: jmp    278e30f
    0x278e228: mov    rdi,rbp
    0x278e22b: mov    esi,r14d
    0x278e22e: call   1ec2690 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes) const@plt>
    0x278e233: lea    rdi,[rsp+0x80]
    0x278e23b: mov    esi,eax
    0x278e23d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e242: jmp    278e30f
    0x278e247: mov    rdi,rbp
    0x278e24a: mov    esi,r14d
    0x278e24d: call   1ebf5b0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerSpySuccessfulMission(GameCore::PlayerTypes) const@plt>
    0x278e252: lea    rdi,[rsp+0x80]
    0x278e25a: mov    esi,eax
    0x278e25c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e261: jmp    278e30f
    0x278e266: mov    rdi,rbp
    0x278e269: mov    esi,r14d
    0x278e26c: call   1ef0aa0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerArtifactExtracted(GameCore::PlayerTypes) const@plt>
    0x278e271: lea    rdi,[rsp+0x80]
    0x278e279: mov    esi,eax
    0x278e27b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e280: jmp    278e30f
    0x278e285: mov    rdi,rbp
    0x278e288: mov    esi,r14d
    0x278e28b: call   1e32120 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerGreatPersonEarned(GameCore::PlayerTypes) const@plt>
    0x278e290: lea    rdi,[rsp+0x80]
    0x278e298: mov    esi,eax
    0x278e29a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e29f: jmp    278e30f
    0x278e2a1: mov    rdi,rbp
    0x278e2a4: mov    esi,r14d
    0x278e2a7: call   1eb09c0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCurrentTech(GameCore::PlayerTypes) const@plt>
    0x278e2ac: lea    rdi,[rsp+0x80]
    0x278e2b4: mov    esi,eax
    0x278e2b6: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e2bb: jmp    278e30f
    0x278e2bd: mov    rdi,rbp
    0x278e2c0: mov    esi,r14d
    0x278e2c3: call   1e77200 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerCurrentCivic(GameCore::PlayerTypes) const@plt>
    0x278e2c8: lea    rdi,[rsp+0x80]
    0x278e2d0: mov    esi,eax
    0x278e2d2: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e2d7: jmp    278e30f
    0x278e2d9: mov    rdi,rbp
    0x278e2dc: mov    esi,r14d
    0x278e2df: call   1ef18e0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes) const@plt>
    0x278e2e4: lea    rdi,[rsp+0x80]
    0x278e2ec: mov    esi,eax
    0x278e2ee: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e2f3: jmp    278e30f
    0x278e2f5: mov    rdi,rbp
    0x278e2f8: mov    esi,r14d
    0x278e2fb: call   1f61de0 <GameCore::Cache::Game::Eras::GetPlayerCurrentEraScorePerUnitPromotionEarned(GameCore::PlayerTypes) const@plt>
    0x278e300: lea    rdi,[rsp+0x80]
    0x278e308: mov    esi,eax
    0x278e30a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e30f: lea    rdi,[rsp+0x80]
    0x278e317: call   1e68110 <Localization::String::toUTF8()@plt>
    0x278e31c: mov    rdi,r15
    0x278e31f: mov    rsi,rax
    0x278e322: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x278e327: lea    rdi,[rsp+0x80]
    0x278e32f: call   1e2f960 <Localization::String::~String()@plt>
    0x278e334: mov    rax,r15
    0x278e337: add    rsp,0x100
    0x278e33e: pop    rbx
    0x278e33f: pop    r12
    0x278e341: pop    r14
    0x278e343: pop    r15
    0x278e345: pop    rbp
    0x278e346: ret
    0x278e347: jmp    278e397
    0x278e349: jmp    278e3a6
    0x278e34b: jmp    278e397
    0x278e34d: jmp    278e3a6
    0x278e34f: jmp    278e397
    0x278e351: jmp    278e3a6
    0x278e353: jmp    278e397
    0x278e355: jmp    278e3a6
    0x278e357: jmp    278e397
    0x278e359: jmp    278e3a6
    0x278e35b: jmp    278e397
    0x278e35d: jmp    278e3a6
    0x278e35f: jmp    278e397
    0x278e361: jmp    278e3a6
    0x278e363: jmp    278e397
    0x278e365: jmp    278e3a6
    0x278e367: jmp    278e397
    0x278e369: jmp    278e3a6
    0x278e36b: jmp    278e397
    0x278e36d: jmp    278e3a6
    0x278e36f: jmp    278e397
    0x278e371: jmp    278e3a6
    0x278e373: jmp    278e397
    0x278e375: jmp    278e3a6
    0x278e377: jmp    278e397
    0x278e379: jmp    278e3a6
    0x278e37b: jmp    278e397
    0x278e37d: jmp    278e3a6
    0x278e37f: jmp    278e397
    0x278e381: jmp    278e3a6
    0x278e383: jmp    278e397
    0x278e385: jmp    278e3a6
    0x278e387: jmp    278e397
    0x278e389: jmp    278e3a6
    0x278e38b: jmp    278e397
    0x278e38d: jmp    278e3a6
    0x278e38f: jmp    278e397
    0x278e391: jmp    278e3a6
    0x278e393: jmp    278e397
    0x278e395: jmp    278e3a6
    0x278e397: mov    rbx,rax
    0x278e39a: mov    rdi,rsp
    0x278e39d: call   1e2f960 <Localization::String::~String()@plt>
    0x278e3a2: jmp    278e3a9
    0x278e3a4: jmp    278e3a6
    0x278e3a6: mov    rbx,rax
    0x278e3a9: lea    rdi,[rsp+0x80]
    0x278e3b1: call   1e2f960 <Localization::String::~String()@plt>
    0x278e3b6: mov    rdi,rbx
    0x278e3b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278daf0";
}
// XP2 pending 0x278e3c0
String::Basic GameCore::Cache::Lua::IGameEras::GetTextForThresholdShiftType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::ThresholdShiftTypes eStabilityScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra) {
    /* XP2 assembly
    0x278e3c0: push   rbp
    0x278e3c1: push   r15
    0x278e3c3: push   r14
    0x278e3c5: push   rbx
    0x278e3c6: sub    rsp,0x108
    0x278e3cd: mov    ebp,edx
    0x278e3cf: mov    rbx,rsi
    0x278e3d2: mov    r15,rdi
    0x278e3d5: lea    rsi,[rip+0x77fd1f]        # 2f0e0fb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x8db>
    0x278e3dc: lea    rdi,[rsp+0x88]
    0x278e3e4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e3e9: test   rbx,rbx
    0x278e3ec: je     278e56d
    0x278e3f2: cmp    ebp,0xa
    0x278e3f5: ja     278e56d
    0x278e3fb: mov    eax,ebp
    0x278e3fd: lea    rcx,[rip+0x77f4d4]        # 2f0d8d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xb8>
    0x278e404: movsxd rax,DWORD PTR [rcx+rax*4]
    0x278e408: add    rax,rcx
    0x278e40b: jmp    rax
    0x278e40d: lea    rsi,[rip+0x77fd1b]        # 2f0e12f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x90f>
    0x278e414: lea    rdi,[rsp+0x8]
    0x278e419: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e41e: lea    rdi,[rsp+0x88]
    0x278e426: lea    rsi,[rsp+0x8]
    0x278e42b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e430: lea    rdi,[rsp+0x8]
    0x278e435: call   1e2f960 <Localization::String::~String()@plt>
    0x278e43a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x278e43f: mov    rdi,rax
    0x278e442: call   1efaf80 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_CITY() const@plt>
    0x278e447: lea    rdi,[rsp+0x88]
    0x278e44f: mov    esi,eax
    0x278e451: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e456: jmp    278e56d
    0x278e45b: lea    rsi,[rip+0x77fcf9]        # 2f0e15b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x93b>
    0x278e462: lea    rdi,[rsp+0x8]
    0x278e467: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e46c: lea    rdi,[rsp+0x88]
    0x278e474: lea    rsi,[rsp+0x8]
    0x278e479: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e47e: lea    rdi,[rsp+0x8]
    0x278e483: call   1e2f960 <Localization::String::~String()@plt>
    0x278e488: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x278e48d: mov    rdi,rax
    0x278e490: call   1fb2e70 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_MISSING_AMENITY() const@plt>
    0x278e495: lea    rdi,[rsp+0x88]
    0x278e49d: mov    esi,eax
    0x278e49f: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e4a4: jmp    278e56d
    0x278e4a9: lea    rsi,[rip+0x77fcdf]        # 2f0e18f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x96f>
    0x278e4b0: lea    rdi,[rsp+0x8]
    0x278e4b5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e4ba: lea    rdi,[rsp+0x88]
    0x278e4c2: lea    rsi,[rsp+0x8]
    0x278e4c7: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e4cc: jmp    278e563
    0x278e4d1: lea    rsi,[rip+0x77fce7]        # 2f0e1bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x99f>
    0x278e4d8: lea    rdi,[rsp+0x8]
    0x278e4dd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e4e2: lea    rdi,[rsp+0x88]
    0x278e4ea: lea    rsi,[rsp+0x8]
    0x278e4ef: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e4f4: jmp    278e563
    0x278e4f6: lea    rsi,[rip+0x77fcf7]        # 2f0e1f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0x9d4>
    0x278e4fd: lea    rdi,[rsp+0x8]
    0x278e502: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e507: lea    rdi,[rsp+0x88]
    0x278e50f: lea    rsi,[rsp+0x8]
    0x278e514: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e519: jmp    278e563
    0x278e51b: lea    rsi,[rip+0x77fd08]        # 2f0e22a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xa0a>
    0x278e522: lea    rdi,[rsp+0x8]
    0x278e527: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e52c: lea    rdi,[rsp+0x88]
    0x278e534: lea    rsi,[rsp+0x8]
    0x278e539: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e53e: jmp    278e563
    0x278e540: lea    rsi,[rip+0x77fd1c]        # 2f0e263 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xa43>
    0x278e547: lea    rdi,[rsp+0x8]
    0x278e54c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e551: lea    rdi,[rsp+0x88]
    0x278e559: lea    rsi,[rsp+0x8]
    0x278e55e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e563: lea    rdi,[rsp+0x8]
    0x278e568: call   1e2f960 <Localization::String::~String()@plt>
    0x278e56d: lea    rdi,[rsp+0x88]
    0x278e575: call   1e68110 <Localization::String::toUTF8()@plt>
    0x278e57a: mov    rdi,r15
    0x278e57d: mov    rsi,rax
    0x278e580: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x278e585: lea    rdi,[rsp+0x88]
    0x278e58d: call   1e2f960 <Localization::String::~String()@plt>
    0x278e592: mov    rax,r15
    0x278e595: add    rsp,0x108
    0x278e59c: pop    rbx
    0x278e59d: pop    r14
    0x278e59f: pop    r15
    0x278e5a1: pop    rbp
    0x278e5a2: ret
    0x278e5a3: lea    rsi,[rip+0x77fcf3]        # 2f0e29d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xa7d>
    0x278e5aa: lea    rdi,[rsp+0x8]
    0x278e5af: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e5b4: lea    rdi,[rsp+0x88]
    0x278e5bc: lea    rsi,[rsp+0x8]
    0x278e5c1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e5c6: lea    rdi,[rsp+0x8]
    0x278e5cb: call   1e2f960 <Localization::String::~String()@plt>
    0x278e5d0: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x278e5d5: mov    rdi,rax
    0x278e5d8: call   1e98ae0 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE() const@plt>
    0x278e5dd: lea    rdi,[rsp+0x88]
    0x278e5e5: mov    esi,eax
    0x278e5e7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e5ec: jmp    278e56d
    0x278e5f1: lea    rsi,[rip+0x77fd25]        # 2f0e31d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xafd>
    0x278e5f8: lea    rdi,[rsp+0x8]
    0x278e5fd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e602: lea    rdi,[rsp+0x88]
    0x278e60a: lea    rsi,[rsp+0x8]
    0x278e60f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e614: lea    rdi,[rsp+0x8]
    0x278e619: call   1e2f960 <Localization::String::~String()@plt>
    0x278e61e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x278e623: mov    rdi,rax
    0x278e626: call   1eb3e80 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_ANARCHY() const@plt>
    0x278e62b: lea    rdi,[rsp+0x88]
    0x278e633: mov    esi,eax
    0x278e635: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e63a: jmp    278e56d
    0x278e63f: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x278e644: mov    r14,rax
    0x278e647: mov    rdi,rbx
    0x278e64a: call   1fb8c18 <GameCore::Cache::Game::Eras::GetCurrentEra() const@plt>
    0x278e64f: mov    rdi,r14
    0x278e652: mov    esi,eax
    0x278e654: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x278e659: mov    r14,rax
    0x278e65c: test   r14,r14
    0x278e65f: je     278e56d
    0x278e665: lea    rsi,[rip+0x77fce9]        # 2f0e355 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xb35>
    0x278e66c: lea    rdi,[rsp+0x8]
    0x278e671: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e676: lea    rdi,[rsp+0x88]
    0x278e67e: lea    rsi,[rsp+0x8]
    0x278e683: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e688: lea    rdi,[rsp+0x8]
    0x278e68d: call   1e2f960 <Localization::String::~String()@plt>
    0x278e692: mov    rdi,r14
    0x278e695: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x278e69a: lea    rdi,[rsp+0x88]
    0x278e6a2: mov    rsi,rax
    0x278e6a5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x278e6aa: jmp    278e56d
    0x278e6af: lea    rsi,[rip+0x77fc28]        # 2f0e2de <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>+0xabe>
    0x278e6b6: lea    rdi,[rsp+0x8]
    0x278e6bb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x278e6c0: lea    rdi,[rsp+0x88]
    0x278e6c8: lea    rsi,[rsp+0x8]
    0x278e6cd: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x278e6d2: lea    rdi,[rsp+0x8]
    0x278e6d7: call   1e2f960 <Localization::String::~String()@plt>
    0x278e6dc: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x278e6e1: mov    rdi,rax
    0x278e6e4: call   1f32f60 <GameCore::Game::GlobalParameters::THRESHOLD_SHIFT_PER_PAST_DARK_AGE() const@plt>
    0x278e6e9: lea    rdi,[rsp+0x88]
    0x278e6f1: mov    esi,eax
    0x278e6f3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x278e6f8: jmp    278e56d
    0x278e6fd: jmp    278e725
    0x278e6ff: jmp    278e738
    0x278e701: jmp    278e725
    0x278e703: jmp    278e738
    0x278e705: jmp    278e725
    0x278e707: jmp    278e738
    0x278e709: jmp    278e725
    0x278e70b: jmp    278e738
    0x278e70d: jmp    278e725
    0x278e70f: jmp    278e738
    0x278e711: jmp    278e725
    0x278e713: jmp    278e738
    0x278e715: jmp    278e725
    0x278e717: jmp    278e738
    0x278e719: jmp    278e725
    0x278e71b: jmp    278e738
    0x278e71d: jmp    278e725
    0x278e71f: jmp    278e738
    0x278e721: jmp    278e725
    0x278e723: jmp    278e738
    0x278e725: mov    rbx,rax
    0x278e728: lea    rdi,[rsp+0x8]
    0x278e72d: call   1e2f960 <Localization::String::~String()@plt>
    0x278e732: jmp    278e73b
    0x278e734: jmp    278e738
    0x278e736: jmp    278e738
    0x278e738: mov    rbx,rax
    0x278e73b: lea    rdi,[rsp+0x88]
    0x278e743: call   1e2f960 <Localization::String::~String()@plt>
    0x278e748: mov    rdi,rbx
    0x278e74b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278e3c0";
}
#endif // XP2 scaffold
