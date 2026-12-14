
#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderPlayerManager
// XP2 pending 0x2d46610
void GameCore::Lua::IWorldBuilderPlayerManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2d46610: push   rbp
    0x2d46611: push   rbx
    0x2d46612: push   rax
    0x2d46613: mov    ebp,esi
    0x2d46615: mov    rbx,rdi
    0x2d46618: mov    rsi,QWORD PTR [rip+0xdc3441]        # 3b09a60 <GameCore::Lua::IWorldBuilderPlayerManager::lInitializePlayer(lua_State*)+0xdc2ff0>
    0x2d4661f: lea    rcx,[rip+0x24248e]        # 2f88ab4 <GameSummaryRepository_CurrentVersion+0x1444>
    0x2d46626: xor    edx,edx
    0x2d46628: xor    r8d,r8d
    0x2d4662b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46630: lea    rdx,[rip+0x24247e]        # 2f88ab5 <GameSummaryRepository_CurrentVersion+0x1445>
    0x2d46637: mov    rdi,rbx
    0x2d4663a: mov    esi,ebp
    0x2d4663c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46641: mov    rsi,QWORD PTR [rip+0xdc2180]        # 3b087c8 <GameCore::Lua::IWorldBuilderPlayerManager::lUninitializePlayer(lua_State*)+0xdc1cf8>
    0x2d46648: lea    rcx,[rip+0x242477]        # 2f88ac6 <GameSummaryRepository_CurrentVersion+0x1456>
    0x2d4664f: xor    edx,edx
    0x2d46651: xor    r8d,r8d
    0x2d46654: mov    rdi,rbx
    0x2d46657: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4665c: lea    rdx,[rip+0x242464]        # 2f88ac7 <GameSummaryRepository_CurrentVersion+0x1457>
    0x2d46663: mov    rdi,rbx
    0x2d46666: mov    esi,ebp
    0x2d46668: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4666d: mov    rsi,QWORD PTR [rip+0xdc7894]        # 3b0df08 <GameCore::Lua::IWorldBuilderPlayerManager::lIsPlayerInitialized(lua_State*)+0xdc73e8>
    0x2d46674: lea    rcx,[rip+0x24245f]        # 2f88ada <GameSummaryRepository_CurrentVersion+0x146a>
    0x2d4667b: xor    edx,edx
    0x2d4667d: xor    r8d,r8d
    0x2d46680: mov    rdi,rbx
    0x2d46683: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46688: lea    rdx,[rip+0x24244c]        # 2f88adb <GameSummaryRepository_CurrentVersion+0x146b>
    0x2d4668f: mov    rdi,rbx
    0x2d46692: mov    esi,ebp
    0x2d46694: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46699: mov    rsi,QWORD PTR [rip+0xdc6670]        # 3b0cd10 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerLeader(lua_State*)+0xdc6190>
    0x2d466a0: lea    rcx,[rip+0x242448]        # 2f88aef <GameSummaryRepository_CurrentVersion+0x147f>
    0x2d466a7: xor    edx,edx
    0x2d466a9: xor    r8d,r8d
    0x2d466ac: mov    rdi,rbx
    0x2d466af: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d466b4: lea    rdx,[rip+0x242435]        # 2f88af0 <GameSummaryRepository_CurrentVersion+0x1480>
    0x2d466bb: mov    rdi,rbx
    0x2d466be: mov    esi,ebp
    0x2d466c0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d466c5: mov    rsi,QWORD PTR [rip+0xdc005c]        # 3b06728 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerSlotStatus(lua_State*)+0xdbfad8>
    0x2d466cc: lea    rcx,[rip+0x24242d]        # 2f88b00 <GameSummaryRepository_CurrentVersion+0x1490>
    0x2d466d3: xor    edx,edx
    0x2d466d5: xor    r8d,r8d
    0x2d466d8: mov    rdi,rbx
    0x2d466db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d466e0: lea    rdx,[rip+0x24241a]        # 2f88b01 <GameSummaryRepository_CurrentVersion+0x1491>
    0x2d466e7: mov    rdi,rbx
    0x2d466ea: mov    esi,ebp
    0x2d466ec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d466f1: mov    rsi,QWORD PTR [rip+0xdc8100]        # 3b0e7f8 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerStartingPosition(lua_State*)+0xdc7b38>
    0x2d466f8: lea    rcx,[rip+0x242416]        # 2f88b15 <GameSummaryRepository_CurrentVersion+0x14a5>
    0x2d466ff: xor    edx,edx
    0x2d46701: xor    r8d,r8d
    0x2d46704: mov    rdi,rbx
    0x2d46707: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4670c: lea    rdx,[rip+0x242403]        # 2f88b16 <GameSummaryRepository_CurrentVersion+0x14a6>
    0x2d46713: mov    rdi,rbx
    0x2d46716: mov    esi,ebp
    0x2d46718: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4671d: mov    rsi,QWORD PTR [rip+0xdd789c]        # 3b1dfc0 <GameCore::Lua::IWorldBuilderPlayerManager::lSetLeaderStartingPosition(lua_State*)+0xdd7280>
    0x2d46724: lea    rcx,[rip+0x242405]        # 2f88b30 <GameSummaryRepository_CurrentVersion+0x14c0>
    0x2d4672b: xor    edx,edx
    0x2d4672d: xor    r8d,r8d
    0x2d46730: mov    rdi,rbx
    0x2d46733: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46738: lea    rdx,[rip+0x2423f2]        # 2f88b31 <GameSummaryRepository_CurrentVersion+0x14c1>
    0x2d4673f: mov    rdi,rbx
    0x2d46742: mov    esi,ebp
    0x2d46744: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46749: mov    rsi,QWORD PTR [rip+0xdcc0c8]        # 3b12818 <GameCore::Lua::IWorldBuilderPlayerManager::lSetCivilizationStartingPosition(lua_State*)+0xdcba58>
    0x2d46750: lea    rcx,[rip+0x2423f4]        # 2f88b4b <GameSummaryRepository_CurrentVersion+0x14db>
    0x2d46757: xor    edx,edx
    0x2d46759: xor    r8d,r8d
    0x2d4675c: mov    rdi,rbx
    0x2d4675f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46764: lea    rdx,[rip+0x2423e1]        # 2f88b4c <GameSummaryRepository_CurrentVersion+0x14dc>
    0x2d4676b: mov    rdi,rbx
    0x2d4676e: mov    esi,ebp
    0x2d46770: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46775: mov    rsi,QWORD PTR [rip+0xdc76f4]        # 3b0de70 <GameCore::Lua::IWorldBuilderPlayerManager::lSetRandomMajorStartingPosition(lua_State*)+0xdc7030>
    0x2d4677c: lea    rcx,[rip+0x2423e9]        # 2f88b6c <GameSummaryRepository_CurrentVersion+0x14fc>
    0x2d46783: xor    edx,edx
    0x2d46785: xor    r8d,r8d
    0x2d46788: mov    rdi,rbx
    0x2d4678b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46790: lea    rdx,[rip+0x2423d6]        # 2f88b6d <GameSummaryRepository_CurrentVersion+0x14fd>
    0x2d46797: mov    rdi,rbx
    0x2d4679a: mov    esi,ebp
    0x2d4679c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d467a1: mov    rsi,QWORD PTR [rip+0xdc8140]        # 3b0e8e8 <GameCore::Lua::IWorldBuilderPlayerManager::lSetRandomMinorStartingPosition(lua_State*)+0xdc7a38>
    0x2d467a8: lea    rcx,[rip+0x2423dd]        # 2f88b8c <GameSummaryRepository_CurrentVersion+0x151c>
    0x2d467af: xor    edx,edx
    0x2d467b1: xor    r8d,r8d
    0x2d467b4: mov    rdi,rbx
    0x2d467b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d467bc: lea    rdx,[rip+0x2423ca]        # 2f88b8d <GameSummaryRepository_CurrentVersion+0x151d>
    0x2d467c3: mov    rdi,rbx
    0x2d467c6: mov    esi,ebp
    0x2d467c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d467cd: mov    rsi,QWORD PTR [rip+0xdca71c]        # 3b10ef0 <GameCore::Lua::IWorldBuilderPlayerManager::lClearPlayerStartingPosition(lua_State*)+0xdc9fd0>
    0x2d467d4: lea    rcx,[rip+0x2423d1]        # 2f88bac <GameSummaryRepository_CurrentVersion+0x153c>
    0x2d467db: xor    edx,edx
    0x2d467dd: xor    r8d,r8d
    0x2d467e0: mov    rdi,rbx
    0x2d467e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d467e8: lea    rdx,[rip+0x2423be]        # 2f88bad <GameSummaryRepository_CurrentVersion+0x153d>
    0x2d467ef: mov    rdi,rbx
    0x2d467f2: mov    esi,ebp
    0x2d467f4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d467f9: mov    rsi,QWORD PTR [rip+0xddb480]        # 3b21c80 <GameCore::Lua::IWorldBuilderPlayerManager::lClearStartingPosition(lua_State*)+0xddad10>
    0x2d46800: lea    rcx,[rip+0x2423c2]        # 2f88bc9 <GameSummaryRepository_CurrentVersion+0x1559>
    0x2d46807: xor    edx,edx
    0x2d46809: xor    r8d,r8d
    0x2d4680c: mov    rdi,rbx
    0x2d4680f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46814: lea    rdx,[rip+0x2423af]        # 2f88bca <GameSummaryRepository_CurrentVersion+0x155a>
    0x2d4681b: mov    rdi,rbx
    0x2d4681e: mov    esi,ebp
    0x2d46820: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46825: mov    rsi,QWORD PTR [rip+0xdc731c]        # 3b0db48 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerEra(lua_State*)+0xdc6b68>
    0x2d4682c: lea    rcx,[rip+0x2423ad]        # 2f88be0 <GameSummaryRepository_CurrentVersion+0x1570>
    0x2d46833: xor    edx,edx
    0x2d46835: xor    r8d,r8d
    0x2d46838: mov    rdi,rbx
    0x2d4683b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46840: lea    rdx,[rip+0x24239a]        # 2f88be1 <GameSummaryRepository_CurrentVersion+0x1571>
    0x2d46847: mov    rdi,rbx
    0x2d4684a: mov    esi,ebp
    0x2d4684c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46851: mov    rsi,QWORD PTR [rip+0xdc7260]        # 3b0dab8 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerHasTech(lua_State*)+0xdc6a78>
    0x2d46858: lea    rcx,[rip+0x24238f]        # 2f88bee <GameSummaryRepository_CurrentVersion+0x157e>
    0x2d4685f: xor    edx,edx
    0x2d46861: xor    r8d,r8d
    0x2d46864: mov    rdi,rbx
    0x2d46867: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4686c: lea    rdx,[rip+0x24237c]        # 2f88bef <GameSummaryRepository_CurrentVersion+0x157f>
    0x2d46873: mov    rdi,rbx
    0x2d46876: mov    esi,ebp
    0x2d46878: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4687d: mov    rsi,QWORD PTR [rip+0xdd048c]        # 3b16d10 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerHasCivic(lua_State*)+0xdcfc60>
    0x2d46884: lea    rcx,[rip+0x242375]        # 2f88c00 <GameSummaryRepository_CurrentVersion+0x1590>
    0x2d4688b: xor    edx,edx
    0x2d4688d: xor    r8d,r8d
    0x2d46890: mov    rdi,rbx
    0x2d46893: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46898: lea    rdx,[rip+0x242362]        # 2f88c01 <GameSummaryRepository_CurrentVersion+0x1591>
    0x2d4689f: mov    rdi,rbx
    0x2d468a2: mov    esi,ebp
    0x2d468a4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d468a9: mov    rsi,QWORD PTR [rip+0xdc5de0]        # 3b0c690 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerGold(lua_State*)+0xdc5570>
    0x2d468b0: lea    rcx,[rip+0x24235c]        # 2f88c13 <GameSummaryRepository_CurrentVersion+0x15a3>
    0x2d468b7: xor    edx,edx
    0x2d468b9: xor    r8d,r8d
    0x2d468bc: mov    rdi,rbx
    0x2d468bf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d468c4: lea    rdx,[rip+0x242349]        # 2f88c14 <GameSummaryRepository_CurrentVersion+0x15a4>
    0x2d468cb: mov    rdi,rbx
    0x2d468ce: mov    esi,ebp
    0x2d468d0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d468d5: mov    rsi,QWORD PTR [rip+0xdd78c4]        # 3b1e1a0 <GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerFaith(lua_State*)+0xdd7000>
    0x2d468dc: lea    rcx,[rip+0x24233f]        # 2f88c22 <GameSummaryRepository_CurrentVersion+0x15b2>
    0x2d468e3: xor    edx,edx
    0x2d468e5: xor    r8d,r8d
    0x2d468e8: mov    rdi,rbx
    0x2d468eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d468f0: lea    rdx,[rip+0x24232c]        # 2f88c23 <GameSummaryRepository_CurrentVersion+0x15b3>
    0x2d468f7: mov    rdi,rbx
    0x2d468fa: mov    esi,ebp
    0x2d468fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46901: mov    rsi,QWORD PTR [rip+0xdd0420]        # 3b16d28 <GameCore::Lua::IWorldBuilderPlayerManager::lAddPlayer(lua_State*)+0xdcfb08>
    0x2d46908: lea    rcx,[rip+0x242323]        # 2f88c32 <GameSummaryRepository_CurrentVersion+0x15c2>
    0x2d4690f: xor    edx,edx
    0x2d46911: xor    r8d,r8d
    0x2d46914: mov    rdi,rbx
    0x2d46917: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4691c: lea    rdx,[rip+0x242310]        # 2f88c33 <GameSummaryRepository_CurrentVersion+0x15c3>
    0x2d46923: mov    rdi,rbx
    0x2d46926: mov    esi,ebp
    0x2d46928: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4692d: mov    rsi,QWORD PTR [rip+0xdd766c]        # 3b1dfa0 <GameCore::Lua::IWorldBuilderPlayerManager::lGetSlotStatus(lua_State*)+0xdd6d30>
    0x2d46934: lea    rcx,[rip+0x23b1a1]        # 2f81adc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x17c>
    0x2d4693b: xor    edx,edx
    0x2d4693d: xor    r8d,r8d
    0x2d46940: mov    rdi,rbx
    0x2d46943: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46948: lea    rdx,[rip+0x23b18e]        # 2f81add <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x17d>
    0x2d4694f: mov    rdi,rbx
    0x2d46952: mov    esi,ebp
    0x2d46954: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46959: mov    rsi,QWORD PTR [rip+0xdbf848]        # 3b061a8 <GameCore::Lua::IWorldBuilderPlayerManager::lGetPlayerConfig(lua_State*)+0xdbeeb8>
    0x2d46960: lea    rcx,[rip+0x2422d6]        # 2f88c3d <GameSummaryRepository_CurrentVersion+0x15cd>
    0x2d46967: xor    edx,edx
    0x2d46969: xor    r8d,r8d
    0x2d4696c: mov    rdi,rbx
    0x2d4696f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46974: lea    rdx,[rip+0x2422c3]        # 2f88c3e <GameSummaryRepository_CurrentVersion+0x15ce>
    0x2d4697b: mov    rdi,rbx
    0x2d4697e: mov    esi,ebp
    0x2d46980: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46985: mov    rsi,QWORD PTR [rip+0xdc2244]        # 3b08bd0 <GameCore::Lua::IWorldBuilderPlayerManager::lGetMaxPlayers(lua_State*)+0xdc1490>
    0x2d4698c: lea    rcx,[rip+0x2422bb]        # 2f88c4e <GameSummaryRepository_CurrentVersion+0x15de>
    0x2d46993: xor    edx,edx
    0x2d46995: xor    r8d,r8d
    0x2d46998: mov    rdi,rbx
    0x2d4699b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d469a0: lea    rdx,[rip+0x2422a8]        # 2f88c4f <GameSummaryRepository_CurrentVersion+0x15df>
    0x2d469a7: mov    rdi,rbx
    0x2d469aa: mov    esi,ebp
    0x2d469ac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d469b1: mov    rsi,QWORD PTR [rip+0xdcc108]        # 3b12ac0 <GameCore::Lua::IWorldBuilderPlayerManager::lPlayerHasTech(lua_State*)+0xdcb360>
    0x2d469b8: lea    rcx,[rip+0x24229e]        # 2f88c5d <GameSummaryRepository_CurrentVersion+0x15ed>
    0x2d469bf: xor    edx,edx
    0x2d469c1: xor    r8d,r8d
    0x2d469c4: mov    rdi,rbx
    0x2d469c7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d469cc: lea    rdx,[rip+0x24228b]        # 2f88c5e <GameSummaryRepository_CurrentVersion+0x15ee>
    0x2d469d3: mov    rdi,rbx
    0x2d469d6: mov    esi,ebp
    0x2d469d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d469dd: mov    rsi,QWORD PTR [rip+0xdc67ac]        # 3b0d190 <GameCore::Lua::IWorldBuilderPlayerManager::lPlayerHasCivic(lua_State*)+0xdc5990>
    0x2d469e4: lea    rcx,[rip+0x242281]        # 2f88c6c <GameSummaryRepository_CurrentVersion+0x15fc>
    0x2d469eb: xor    edx,edx
    0x2d469ed: xor    r8d,r8d
    0x2d469f0: mov    rdi,rbx
    0x2d469f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d469f8: lea    rdx,[rip+0x24226e]        # 2f88c6d <GameSummaryRepository_CurrentVersion+0x15fd>
    0x2d469ff: mov    rdi,rbx
    0x2d46a02: mov    esi,ebp
    0x2d46a04: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46a09: mov    rsi,QWORD PTR [rip+0xdd5640]        # 3b1c050 <GameCore::Lua::IWorldBuilderPlayerManager::lGetStartPositionInfo(lua_State*)+0xdd47b0>
    0x2d46a10: lea    rcx,[rip+0x242265]        # 2f88c7c <GameSummaryRepository_CurrentVersion+0x160c>
    0x2d46a17: xor    edx,edx
    0x2d46a19: xor    r8d,r8d
    0x2d46a1c: mov    rdi,rbx
    0x2d46a1f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46a24: lea    rdx,[rip+0x242252]        # 2f88c7d <GameSummaryRepository_CurrentVersion+0x160d>
    0x2d46a2b: mov    rdi,rbx
    0x2d46a2e: mov    esi,ebp
    0x2d46a30: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d46a35: mov    rsi,QWORD PTR [rip+0xdcd6fc]        # 3b14138 <GameCore::Lua::IWorldBuilderPlayerManager::lGetStartPositionPlayer(lua_State*)+0xdcc748>
    0x2d46a3c: lea    rcx,[rip+0x24224f]        # 2f88c92 <GameSummaryRepository_CurrentVersion+0x1622>
    0x2d46a43: xor    edx,edx
    0x2d46a45: xor    r8d,r8d
    0x2d46a48: mov    rdi,rbx
    0x2d46a4b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d46a50: lea    rdx,[rip+0x24223c]        # 2f88c93 <GameSummaryRepository_CurrentVersion+0x1623>
    0x2d46a57: mov    rdi,rbx
    0x2d46a5a: mov    esi,ebp
    0x2d46a5c: add    rsp,0x8
    0x2d46a60: pop    rbx
    0x2d46a61: pop    rbp
    0x2d46a62: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d46610";
}
// XP2 pending 0x2d47aa0
void GameCore::Lua::IWorldBuilderPlayerManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d47aa0: jmp    1e102e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d47aa0";
}
// XP2 pending 0x2d42200
const char * GameCore::Lua::IWorldBuilderPlayerManager::GetTypeName() {
    /* XP2 assembly
    0x2d42200: lea    rax,[rip+0x2459d3]        # 2f87bda <GameSummaryRepository_CurrentVersion+0x56a>
    0x2d42207: ret
    */
    throw "TODO: reconstruct 0x2d42200";
}
// XP2 pending 0x2d46a70
int32 GameCore::Lua::IWorldBuilderPlayerManager::lInitializePlayer(lua_State * L) {
    /* XP2 assembly
    0x2d46a70: push   rbp
    0x2d46a71: push   rbx
    0x2d46a72: push   rax
    0x2d46a73: mov    rbx,rdi
    0x2d46a76: mov    esi,0x1
    0x2d46a7b: mov    edx,0x1
    0x2d46a80: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46a85: mov    rdi,rbx
    0x2d46a88: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46a8d: cmp    eax,0x2
    0x2d46a90: jl     2d46ab7
    0x2d46a92: mov    esi,0x2
    0x2d46a97: mov    rdi,rbx
    0x2d46a9a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46a9f: mov    ebp,eax
    0x2d46aa1: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46aa6: mov    rdi,rax
    0x2d46aa9: mov    esi,ebp
    0x2d46aab: call   1ed7ed0 <GameCore::WorldBuilder::Player::Manager::InitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d46ab0: mov    esi,0x1
    0x2d46ab5: jmp    2d46ab9
    0x2d46ab7: xor    esi,esi
    0x2d46ab9: mov    rdi,rbx
    0x2d46abc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d46ac1: mov    eax,0x1
    0x2d46ac6: add    rsp,0x8
    0x2d46aca: pop    rbx
    0x2d46acb: pop    rbp
    0x2d46acc: ret
    */
    throw "TODO: reconstruct 0x2d46a70";
}
// XP2 pending 0x2d46ad0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lUninitializePlayer(lua_State * L) {
    /* XP2 assembly
    0x2d46ad0: push   rbx
    0x2d46ad1: mov    rbx,rdi
    0x2d46ad4: mov    esi,0x1
    0x2d46ad9: mov    edx,0x1
    0x2d46ade: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46ae3: mov    rdi,rbx
    0x2d46ae6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46aeb: cmp    eax,0x2
    0x2d46aee: jl     2d46b0e
    0x2d46af0: mov    esi,0x2
    0x2d46af5: mov    rdi,rbx
    0x2d46af8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46afd: mov    ebx,eax
    0x2d46aff: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46b04: mov    rdi,rax
    0x2d46b07: mov    esi,ebx
    0x2d46b09: call   1ecff60 <GameCore::WorldBuilder::Player::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x2d46b0e: xor    eax,eax
    0x2d46b10: pop    rbx
    0x2d46b11: ret
    */
    throw "TODO: reconstruct 0x2d46ad0";
}
// XP2 pending 0x2d46b20
int32 GameCore::Lua::IWorldBuilderPlayerManager::lIsPlayerInitialized(lua_State * L) {
    /* XP2 assembly
    0x2d46b20: push   rbp
    0x2d46b21: push   rbx
    0x2d46b22: push   rax
    0x2d46b23: mov    rbx,rdi
    0x2d46b26: mov    esi,0x1
    0x2d46b2b: mov    edx,0x1
    0x2d46b30: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46b35: mov    rdi,rbx
    0x2d46b38: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46b3d: xor    esi,esi
    0x2d46b3f: cmp    eax,0x2
    0x2d46b42: jl     2d46b65
    0x2d46b44: mov    esi,0x2
    0x2d46b49: mov    rdi,rbx
    0x2d46b4c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46b51: mov    ebp,eax
    0x2d46b53: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46b58: mov    rdi,rax
    0x2d46b5b: mov    esi,ebp
    0x2d46b5d: call   1ebf2e0 <GameCore::WorldBuilder::Player::Manager::IsPlayerInitialized(GameCore::PlayerTypes) const@plt>
    0x2d46b62: movzx  esi,al
    0x2d46b65: mov    rdi,rbx
    0x2d46b68: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d46b6d: mov    eax,0x1
    0x2d46b72: add    rsp,0x8
    0x2d46b76: pop    rbx
    0x2d46b77: pop    rbp
    0x2d46b78: ret
    */
    throw "TODO: reconstruct 0x2d46b20";
}
// XP2 pending 0x2d46b80
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerLeader(lua_State * L) {
    /* XP2 assembly
    0x2d46b80: push   rbp
    0x2d46b81: push   r15
    0x2d46b83: push   r14
    0x2d46b85: push   r12
    0x2d46b87: push   rbx
    0x2d46b88: mov    rbx,rdi
    0x2d46b8b: mov    esi,0x1
    0x2d46b90: mov    edx,0x1
    0x2d46b95: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46b9a: mov    rdi,rbx
    0x2d46b9d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46ba2: cmp    eax,0x3
    0x2d46ba5: jl     2d46c2e
    0x2d46bab: mov    esi,0x2
    0x2d46bb0: mov    rdi,rbx
    0x2d46bb3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46bb8: mov    r14d,eax
    0x2d46bbb: mov    esi,0x3
    0x2d46bc0: mov    rdi,rbx
    0x2d46bc3: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d46bc8: mov    r15d,eax
    0x2d46bcb: mov    rdi,rbx
    0x2d46bce: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46bd3: mov    r12d,0xffffffff
    0x2d46bd9: mov    ebp,0xffffffff
    0x2d46bde: cmp    eax,0x4
    0x2d46be1: jl     2d46bf2
    0x2d46be3: mov    esi,0x4
    0x2d46be8: mov    rdi,rbx
    0x2d46beb: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d46bf0: mov    ebp,eax
    0x2d46bf2: mov    rdi,rbx
    0x2d46bf5: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46bfa: cmp    eax,0x5
    0x2d46bfd: jl     2d46c0f
    0x2d46bff: mov    esi,0x5
    0x2d46c04: mov    rdi,rbx
    0x2d46c07: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d46c0c: mov    r12d,eax
    0x2d46c0f: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46c14: mov    rdi,rax
    0x2d46c17: mov    esi,r14d
    0x2d46c1a: mov    edx,r15d
    0x2d46c1d: mov    ecx,ebp
    0x2d46c1f: mov    r8d,r12d
    0x2d46c22: call   1f9c110 <GameCore::WorldBuilder::Player::Manager::SetPlayerLeader(GameCore::PlayerTypes, GameCore::LeaderTypes, GameCore::CivilizationTypes, GameCore::CivilizationLevelTypes)@plt>
    0x2d46c27: mov    esi,0x1
    0x2d46c2c: jmp    2d46c30
    0x2d46c2e: xor    esi,esi
    0x2d46c30: mov    rdi,rbx
    0x2d46c33: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d46c38: xor    eax,eax
    0x2d46c3a: pop    rbx
    0x2d46c3b: pop    r12
    0x2d46c3d: pop    r14
    0x2d46c3f: pop    r15
    0x2d46c41: pop    rbp
    0x2d46c42: ret
    */
    throw "TODO: reconstruct 0x2d46b80";
}
// XP2 pending 0x2d46c50
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerSlotStatus(lua_State * L) {
    /* XP2 assembly
    0x2d46c50: push   rbp
    0x2d46c51: push   r14
    0x2d46c53: push   rbx
    0x2d46c54: mov    rbx,rdi
    0x2d46c57: mov    esi,0x1
    0x2d46c5c: mov    edx,0x1
    0x2d46c61: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46c66: mov    rdi,rbx
    0x2d46c69: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46c6e: cmp    eax,0x3
    0x2d46c71: jl     2d46cab
    0x2d46c73: mov    esi,0x2
    0x2d46c78: mov    rdi,rbx
    0x2d46c7b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46c80: mov    r14d,eax
    0x2d46c83: mov    esi,0x3
    0x2d46c88: mov    rdi,rbx
    0x2d46c8b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46c90: mov    ebp,eax
    0x2d46c92: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46c97: mov    rdi,rax
    0x2d46c9a: mov    esi,r14d
    0x2d46c9d: mov    edx,ebp
    0x2d46c9f: call   1f2e040 <GameCore::WorldBuilder::Player::Manager::SetPlayerSlotStatus(GameCore::PlayerTypes, GameCore::SlotStatus)@plt>
    0x2d46ca4: mov    esi,0x1
    0x2d46ca9: jmp    2d46cad
    0x2d46cab: xor    esi,esi
    0x2d46cad: mov    rdi,rbx
    0x2d46cb0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d46cb5: mov    eax,0x1
    0x2d46cba: pop    rbx
    0x2d46cbb: pop    r14
    0x2d46cbd: pop    rbp
    0x2d46cbe: ret
    */
    throw "TODO: reconstruct 0x2d46c50";
}
// XP2 pending 0x2d46cc0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46cc0: push   rbp
    0x2d46cc1: push   r14
    0x2d46cc3: push   rbx
    0x2d46cc4: sub    rsp,0x10
    0x2d46cc8: mov    rbx,rdi
    0x2d46ccb: mov    esi,0x1
    0x2d46cd0: mov    edx,0x1
    0x2d46cd5: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46cda: mov    rdi,rbx
    0x2d46cdd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46ce2: cmp    eax,0x3
    0x2d46ce5: jl     2d46d32
    0x2d46ce7: mov    esi,0x2
    0x2d46cec: mov    rdi,rbx
    0x2d46cef: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46cf4: mov    r14d,eax
    0x2d46cf7: lea    rbp,[rsp+0x8]
    0x2d46cfc: mov    rdi,rbp
    0x2d46cff: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d46d04: mov    edx,0x3
    0x2d46d09: xor    ecx,ecx
    0x2d46d0b: xor    r8d,r8d
    0x2d46d0e: mov    rdi,rbx
    0x2d46d11: mov    rsi,rbp
    0x2d46d14: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d46d19: test   al,al
    0x2d46d1b: je     2d46d32
    0x2d46d1d: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46d22: lea    rdx,[rsp+0x8]
    0x2d46d27: mov    rdi,rax
    0x2d46d2a: mov    esi,r14d
    0x2d46d2d: call   1f936a0 <GameCore::WorldBuilder::Player::Manager::SetPlayerStartingPosition(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d46d32: xor    eax,eax
    0x2d46d34: add    rsp,0x10
    0x2d46d38: pop    rbx
    0x2d46d39: pop    r14
    0x2d46d3b: pop    rbp
    0x2d46d3c: ret
    */
    throw "TODO: reconstruct 0x2d46cc0";
}
// XP2 pending 0x2d46d40
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetLeaderStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46d40: push   rbp
    0x2d46d41: push   r14
    0x2d46d43: push   rbx
    0x2d46d44: sub    rsp,0x10
    0x2d46d48: mov    rbx,rdi
    0x2d46d4b: mov    esi,0x1
    0x2d46d50: mov    edx,0x1
    0x2d46d55: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46d5a: mov    rdi,rbx
    0x2d46d5d: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46d62: cmp    eax,0x3
    0x2d46d65: jl     2d46db2
    0x2d46d67: mov    esi,0x2
    0x2d46d6c: mov    rdi,rbx
    0x2d46d6f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46d74: mov    r14d,eax
    0x2d46d77: lea    rbp,[rsp+0x8]
    0x2d46d7c: mov    rdi,rbp
    0x2d46d7f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d46d84: mov    edx,0x3
    0x2d46d89: xor    ecx,ecx
    0x2d46d8b: xor    r8d,r8d
    0x2d46d8e: mov    rdi,rbx
    0x2d46d91: mov    rsi,rbp
    0x2d46d94: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d46d99: test   al,al
    0x2d46d9b: je     2d46db2
    0x2d46d9d: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46da2: lea    rdx,[rsp+0x8]
    0x2d46da7: mov    rdi,rax
    0x2d46daa: mov    esi,r14d
    0x2d46dad: call   1f5c5c0 <GameCore::WorldBuilder::Player::Manager::SetLeaderStartingPosition(GameCore::LeaderTypes, GameCore::PlotCoord const&)@plt>
    0x2d46db2: xor    eax,eax
    0x2d46db4: add    rsp,0x10
    0x2d46db8: pop    rbx
    0x2d46db9: pop    r14
    0x2d46dbb: pop    rbp
    0x2d46dbc: ret
    */
    throw "TODO: reconstruct 0x2d46d40";
}
// XP2 pending 0x2d46dc0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetCivilizationStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46dc0: push   rbp
    0x2d46dc1: push   r14
    0x2d46dc3: push   rbx
    0x2d46dc4: sub    rsp,0x10
    0x2d46dc8: mov    rbx,rdi
    0x2d46dcb: mov    esi,0x1
    0x2d46dd0: mov    edx,0x1
    0x2d46dd5: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46dda: mov    rdi,rbx
    0x2d46ddd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46de2: cmp    eax,0x3
    0x2d46de5: jl     2d46e32
    0x2d46de7: mov    esi,0x2
    0x2d46dec: mov    rdi,rbx
    0x2d46def: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46df4: mov    r14d,eax
    0x2d46df7: lea    rbp,[rsp+0x8]
    0x2d46dfc: mov    rdi,rbp
    0x2d46dff: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d46e04: mov    edx,0x3
    0x2d46e09: xor    ecx,ecx
    0x2d46e0b: xor    r8d,r8d
    0x2d46e0e: mov    rdi,rbx
    0x2d46e11: mov    rsi,rbp
    0x2d46e14: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d46e19: test   al,al
    0x2d46e1b: je     2d46e32
    0x2d46e1d: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46e22: lea    rdx,[rsp+0x8]
    0x2d46e27: mov    rdi,rax
    0x2d46e2a: mov    esi,r14d
    0x2d46e2d: call   1e01680 <GameCore::WorldBuilder::Player::Manager::SetCivilizationStartingPosition(GameCore::CivilizationTypes, GameCore::PlotCoord const&)@plt>
    0x2d46e32: xor    eax,eax
    0x2d46e34: add    rsp,0x10
    0x2d46e38: pop    rbx
    0x2d46e39: pop    r14
    0x2d46e3b: pop    rbp
    0x2d46e3c: ret
    */
    throw "TODO: reconstruct 0x2d46dc0";
}
// XP2 pending 0x2d46e40
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetRandomMajorStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46e40: push   r14
    0x2d46e42: push   rbx
    0x2d46e43: push   rax
    0x2d46e44: mov    rbx,rdi
    0x2d46e47: mov    esi,0x1
    0x2d46e4c: mov    edx,0x1
    0x2d46e51: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46e56: mov    rdi,rbx
    0x2d46e59: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46e5e: cmp    eax,0x2
    0x2d46e61: jl     2d46e97
    0x2d46e63: mov    r14,rsp
    0x2d46e66: mov    rdi,r14
    0x2d46e69: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d46e6e: mov    edx,0x2
    0x2d46e73: xor    ecx,ecx
    0x2d46e75: xor    r8d,r8d
    0x2d46e78: mov    rdi,rbx
    0x2d46e7b: mov    rsi,r14
    0x2d46e7e: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d46e83: test   al,al
    0x2d46e85: je     2d46e97
    0x2d46e87: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46e8c: mov    rsi,rsp
    0x2d46e8f: mov    rdi,rax
    0x2d46e92: call   1e8c4d0 <GameCore::WorldBuilder::Player::Manager::SetRandomMajorStartingPosition(GameCore::PlotCoord const&)@plt>
    0x2d46e97: xor    eax,eax
    0x2d46e99: add    rsp,0x8
    0x2d46e9d: pop    rbx
    0x2d46e9e: pop    r14
    0x2d46ea0: ret
    */
    throw "TODO: reconstruct 0x2d46e40";
}
// XP2 pending 0x2d46eb0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetRandomMinorStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46eb0: push   r14
    0x2d46eb2: push   rbx
    0x2d46eb3: push   rax
    0x2d46eb4: mov    rbx,rdi
    0x2d46eb7: mov    esi,0x1
    0x2d46ebc: mov    edx,0x1
    0x2d46ec1: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46ec6: mov    rdi,rbx
    0x2d46ec9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46ece: cmp    eax,0x2
    0x2d46ed1: jl     2d46f07
    0x2d46ed3: mov    r14,rsp
    0x2d46ed6: mov    rdi,r14
    0x2d46ed9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d46ede: mov    edx,0x2
    0x2d46ee3: xor    ecx,ecx
    0x2d46ee5: xor    r8d,r8d
    0x2d46ee8: mov    rdi,rbx
    0x2d46eeb: mov    rsi,r14
    0x2d46eee: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d46ef3: test   al,al
    0x2d46ef5: je     2d46f07
    0x2d46ef7: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46efc: mov    rsi,rsp
    0x2d46eff: mov    rdi,rax
    0x2d46f02: call   1eea830 <GameCore::WorldBuilder::Player::Manager::SetRandomMinorStartingPosition(GameCore::PlotCoord const&)@plt>
    0x2d46f07: xor    eax,eax
    0x2d46f09: add    rsp,0x8
    0x2d46f0d: pop    rbx
    0x2d46f0e: pop    r14
    0x2d46f10: ret
    */
    throw "TODO: reconstruct 0x2d46eb0";
}
// XP2 pending 0x2d46f20
int32 GameCore::Lua::IWorldBuilderPlayerManager::lClearPlayerStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46f20: push   rbx
    0x2d46f21: mov    rbx,rdi
    0x2d46f24: mov    esi,0x1
    0x2d46f29: mov    edx,0x1
    0x2d46f2e: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46f33: mov    rdi,rbx
    0x2d46f36: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46f3b: cmp    eax,0x2
    0x2d46f3e: jl     2d46f5e
    0x2d46f40: mov    esi,0x2
    0x2d46f45: mov    rdi,rbx
    0x2d46f48: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d46f4d: mov    ebx,eax
    0x2d46f4f: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46f54: mov    rdi,rax
    0x2d46f57: mov    esi,ebx
    0x2d46f59: call   1f7ee50 <GameCore::WorldBuilder::Player::Manager::ClearPlayerStartingPosition(GameCore::PlayerTypes)@plt>
    0x2d46f5e: xor    eax,eax
    0x2d46f60: pop    rbx
    0x2d46f61: ret
    */
    throw "TODO: reconstruct 0x2d46f20";
}
// XP2 pending 0x2d46f70
int32 GameCore::Lua::IWorldBuilderPlayerManager::lClearStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2d46f70: push   r14
    0x2d46f72: push   rbx
    0x2d46f73: push   rax
    0x2d46f74: mov    rbx,rdi
    0x2d46f77: mov    esi,0x1
    0x2d46f7c: mov    edx,0x1
    0x2d46f81: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46f86: mov    rdi,rbx
    0x2d46f89: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46f8e: cmp    eax,0x2
    0x2d46f91: jl     2d46fc7
    0x2d46f93: mov    r14,rsp
    0x2d46f96: mov    rdi,r14
    0x2d46f99: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d46f9e: mov    edx,0x2
    0x2d46fa3: xor    ecx,ecx
    0x2d46fa5: xor    r8d,r8d
    0x2d46fa8: mov    rdi,rbx
    0x2d46fab: mov    rsi,r14
    0x2d46fae: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d46fb3: test   al,al
    0x2d46fb5: je     2d46fc7
    0x2d46fb7: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d46fbc: mov    rsi,rsp
    0x2d46fbf: mov    rdi,rax
    0x2d46fc2: call   1e6ec10 <GameCore::WorldBuilder::Player::Manager::ClearStartingPosition(GameCore::PlotCoord const&)@plt>
    0x2d46fc7: xor    eax,eax
    0x2d46fc9: add    rsp,0x8
    0x2d46fcd: pop    rbx
    0x2d46fce: pop    r14
    0x2d46fd0: ret
    */
    throw "TODO: reconstruct 0x2d46f70";
}
// XP2 pending 0x2d46fe0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerEra(lua_State * L) {
    /* XP2 assembly
    0x2d46fe0: push   rbp
    0x2d46fe1: push   rbx
    0x2d46fe2: push   rax
    0x2d46fe3: mov    rbx,rdi
    0x2d46fe6: mov    esi,0x1
    0x2d46feb: mov    edx,0x1
    0x2d46ff0: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d46ff5: mov    rdi,rbx
    0x2d46ff8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d46ffd: cmp    eax,0x3
    0x2d47000: jl     2d47031
    0x2d47002: mov    esi,0x2
    0x2d47007: mov    rdi,rbx
    0x2d4700a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4700f: mov    ebp,eax
    0x2d47011: mov    esi,0x3
    0x2d47016: mov    rdi,rbx
    0x2d47019: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d4701e: mov    ebx,eax
    0x2d47020: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d47025: mov    rdi,rax
    0x2d47028: mov    esi,ebp
    0x2d4702a: mov    edx,ebx
    0x2d4702c: call   1e8cc80 <GameCore::WorldBuilder::Player::Manager::SetEra(GameCore::PlayerTypes, GameCore::EraTypes)@plt>
    0x2d47031: xor    eax,eax
    0x2d47033: add    rsp,0x8
    0x2d47037: pop    rbx
    0x2d47038: pop    rbp
    0x2d47039: ret
    */
    throw "TODO: reconstruct 0x2d46fe0";
}
// XP2 pending 0x2d47040
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerHasTech(lua_State * L) {
    /* XP2 assembly
    0x2d47040: push   rbp
    0x2d47041: push   r14
    0x2d47043: push   rbx
    0x2d47044: mov    rbx,rdi
    0x2d47047: mov    esi,0x1
    0x2d4704c: mov    edx,0x1
    0x2d47051: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d47056: mov    rdi,rbx
    0x2d47059: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4705e: cmp    eax,0x4
    0x2d47061: jl     2d470a5
    0x2d47063: mov    esi,0x2
    0x2d47068: mov    rdi,rbx
    0x2d4706b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d47070: mov    r14d,eax
    0x2d47073: mov    esi,0x3
    0x2d47078: mov    rdi,rbx
    0x2d4707b: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d47080: mov    ebp,eax
    0x2d47082: mov    esi,0x4
    0x2d47087: mov    rdi,rbx
    0x2d4708a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4708f: mov    ebx,eax
    0x2d47091: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d47096: mov    rdi,rax
    0x2d47099: mov    esi,r14d
    0x2d4709c: mov    edx,ebp
    0x2d4709e: mov    ecx,ebx
    0x2d470a0: call   1fa8ec0 <GameCore::WorldBuilder::Player::Manager::SetHasTech(GameCore::PlayerTypes, GameCore::TechTypes, int)@plt>
    0x2d470a5: xor    eax,eax
    0x2d470a7: pop    rbx
    0x2d470a8: pop    r14
    0x2d470aa: pop    rbp
    0x2d470ab: ret
    */
    throw "TODO: reconstruct 0x2d47040";
}
// XP2 pending 0x2d470b0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerHasCivic(lua_State * L) {
    /* XP2 assembly
    0x2d470b0: push   rbp
    0x2d470b1: push   r14
    0x2d470b3: push   rbx
    0x2d470b4: mov    rbx,rdi
    0x2d470b7: mov    esi,0x1
    0x2d470bc: mov    edx,0x1
    0x2d470c1: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d470c6: mov    rdi,rbx
    0x2d470c9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d470ce: cmp    eax,0x4
    0x2d470d1: jl     2d47115
    0x2d470d3: mov    esi,0x2
    0x2d470d8: mov    rdi,rbx
    0x2d470db: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d470e0: mov    r14d,eax
    0x2d470e3: mov    esi,0x3
    0x2d470e8: mov    rdi,rbx
    0x2d470eb: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d470f0: mov    ebp,eax
    0x2d470f2: mov    esi,0x4
    0x2d470f7: mov    rdi,rbx
    0x2d470fa: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d470ff: mov    ebx,eax
    0x2d47101: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d47106: mov    rdi,rax
    0x2d47109: mov    esi,r14d
    0x2d4710c: mov    edx,ebp
    0x2d4710e: mov    ecx,ebx
    0x2d47110: call   1e1d460 <GameCore::WorldBuilder::Player::Manager::SetHasCivic(GameCore::PlayerTypes, GameCore::CivicTypes, int)@plt>
    0x2d47115: xor    eax,eax
    0x2d47117: pop    rbx
    0x2d47118: pop    r14
    0x2d4711a: pop    rbp
    0x2d4711b: ret
    */
    throw "TODO: reconstruct 0x2d470b0";
}
// XP2 pending 0x2d47120
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerGold(lua_State * L) {
    /* XP2 assembly
    0x2d47120: push   rbp
    0x2d47121: push   r15
    0x2d47123: push   r14
    0x2d47125: push   rbx
    0x2d47126: push   rax
    0x2d47127: mov    rbx,rdi
    0x2d4712a: mov    esi,0x1
    0x2d4712f: mov    edx,0x1
    0x2d47134: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d47139: mov    rdi,rbx
    0x2d4713c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47141: cmp    eax,0x3
    0x2d47144: jl     2d47188
    0x2d47146: mov    esi,0x2
    0x2d4714b: mov    rdi,rbx
    0x2d4714e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d47153: mov    r14d,eax
    0x2d47156: mov    esi,0x3
    0x2d4715b: mov    rdi,rbx
    0x2d4715e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d47163: mov    ebx,eax
    0x2d47165: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d4716a: mov    rbp,rax
    0x2d4716d: mov    r15,rsp
    0x2d47170: mov    rdi,r15
    0x2d47173: mov    esi,ebx
    0x2d47175: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d4717a: mov    rdi,rbp
    0x2d4717d: mov    esi,r14d
    0x2d47180: mov    rdx,r15
    0x2d47183: call   1e4ece0 <GameCore::WorldBuilder::Player::Manager::SetGold(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2d47188: xor    eax,eax
    0x2d4718a: add    rsp,0x8
    0x2d4718e: pop    rbx
    0x2d4718f: pop    r14
    0x2d47191: pop    r15
    0x2d47193: pop    rbp
    0x2d47194: ret
    */
    throw "TODO: reconstruct 0x2d47120";
}
// XP2 pending 0x2d471a0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lSetPlayerFaith(lua_State * L) {
    /* XP2 assembly
    0x2d471a0: push   rbp
    0x2d471a1: push   r15
    0x2d471a3: push   r14
    0x2d471a5: push   rbx
    0x2d471a6: push   rax
    0x2d471a7: mov    rbx,rdi
    0x2d471aa: mov    esi,0x1
    0x2d471af: mov    edx,0x1
    0x2d471b4: call   1e8ac70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d471b9: mov    rdi,rbx
    0x2d471bc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d471c1: cmp    eax,0x3
    0x2d471c4: jl     2d47208
    0x2d471c6: mov    esi,0x2
    0x2d471cb: mov    rdi,rbx
    0x2d471ce: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d471d3: mov    r14d,eax
    0x2d471d6: mov    esi,0x3
    0x2d471db: mov    rdi,rbx
    0x2d471de: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d471e3: mov    ebx,eax
    0x2d471e5: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d471ea: mov    rbp,rax
    0x2d471ed: mov    r15,rsp
    0x2d471f0: mov    rdi,r15
    0x2d471f3: mov    esi,ebx
    0x2d471f5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2d471fa: mov    rdi,rbp
    0x2d471fd: mov    esi,r14d
    0x2d47200: mov    rdx,r15
    0x2d47203: call   1f25220 <GameCore::WorldBuilder::Player::Manager::SetFaith(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2d47208: xor    eax,eax
    0x2d4720a: add    rsp,0x8
    0x2d4720e: pop    rbx
    0x2d4720f: pop    r14
    0x2d47211: pop    r15
    0x2d47213: pop    rbp
    0x2d47214: ret
    */
    throw "TODO: reconstruct 0x2d471a0";
}
// XP2 pending 0x2d47220
int32 GameCore::Lua::IWorldBuilderPlayerManager::lAddPlayer(lua_State * L) {
    /* XP2 assembly
    0x2d47220: push   rbp
    0x2d47221: push   rbx
    0x2d47222: push   rax
    0x2d47223: mov    rbx,rdi
    0x2d47226: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4722b: cmp    eax,0x2
    0x2d4722e: jne    2d47257
    0x2d47230: mov    esi,0x2
    0x2d47235: mov    rdi,rbx
    0x2d47238: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2d4723d: mov    ebp,eax
    0x2d4723f: call   1eaf490 <GameCore::WorldBuilder::Player::Manager::GetInstance()@plt>
    0x2d47244: movzx  esi,bpl
    0x2d47248: mov    rdi,rax
    0x2d4724b: call   1f37d80 <GameCore::WorldBuilder::Player::Manager::AddPlayer(bool)@plt>
    0x2d47250: mov    rdi,rbx
    0x2d47253: mov    esi,eax
    0x2d47255: jmp    2d4725f
    0x2d47257: mov    esi,0xffffffff
    0x2d4725c: mov    rdi,rbx
    0x2d4725f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d47264: mov    eax,0x1
    0x2d47269: add    rsp,0x8
    0x2d4726d: pop    rbx
    0x2d4726e: pop    rbp
    0x2d4726f: ret
    */
    throw "TODO: reconstruct 0x2d47220";
}
// XP2 pending 0x2d47270
int32 GameCore::Lua::IWorldBuilderPlayerManager::lGetSlotStatus(lua_State * L) {
    /* XP2 assembly
    0x2d47270: push   rbp
    0x2d47271: push   rbx
    0x2d47272: push   rax
    0x2d47273: mov    rbx,rdi
    0x2d47276: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4727b: cmp    eax,0x2
    0x2d4727e: jne    2d472d3
    0x2d47280: mov    esi,0x2
    0x2d47285: mov    rdi,rbx
    0x2d47288: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4728d: test   eax,eax
    0x2d4728f: je     2d472d3
    0x2d47291: mov    esi,0x2
    0x2d47296: mov    rdi,rbx
    0x2d47299: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4729e: mov    ebp,eax
    0x2d472a0: cmp    ebp,0x3f
    0x2d472a3: ja     2d472d3
    0x2d472a5: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2d472aa: mov    rdi,rax
    0x2d472ad: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2d472b2: mov    rdi,rax
    0x2d472b5: call   1f7b210 <GameCore::Configuration::Game::Instance::GetPlayers() const@plt>
    0x2d472ba: mov    rdi,rax
    0x2d472bd: mov    esi,ebp
    0x2d472bf: call   1fa4300 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x2d472c4: mov    rdi,rax
    0x2d472c7: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d472cc: mov    rdi,rbx
    0x2d472cf: mov    esi,eax
    0x2d472d1: jmp    2d472db
    0x2d472d3: mov    esi,0x2
    0x2d472d8: mov    rdi,rbx
    0x2d472db: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d472e0: mov    eax,0x1
    0x2d472e5: add    rsp,0x8
    0x2d472e9: pop    rbx
    0x2d472ea: pop    rbp
    0x2d472eb: ret
    */
    throw "TODO: reconstruct 0x2d47270";
}
// XP2 pending 0x2d472f0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lGetPlayerConfig(lua_State * L) {
    /* XP2 assembly
    0x2d472f0: push   rbp
    0x2d472f1: push   r15
    0x2d472f3: push   r14
    0x2d472f5: push   r13
    0x2d472f7: push   r12
    0x2d472f9: push   rbx
    0x2d472fa: sub    rsp,0xd8
    0x2d47301: mov    rbx,rdi
    0x2d47304: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47309: cmp    eax,0x2
    0x2d4730c: jne    2d473b1
    0x2d47312: mov    esi,0x2
    0x2d47317: mov    rdi,rbx
    0x2d4731a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4731f: test   eax,eax
    0x2d47321: je     2d473b1
    0x2d47327: mov    esi,0x2
    0x2d4732c: mov    rdi,rbx
    0x2d4732f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d47334: mov    ebp,eax
    0x2d47336: cmp    ebp,0x3f
    0x2d47339: ja     2d473b1
    0x2d4733b: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2d47340: mov    rdi,rax
    0x2d47343: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2d47348: mov    rdi,rax
    0x2d4734b: call   1f7b210 <GameCore::Configuration::Game::Instance::GetPlayers() const@plt>
    0x2d47350: mov    rdi,rax
    0x2d47353: mov    esi,ebp
    0x2d47355: call   1fa4300 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x2d4735a: mov    r15,rax
    0x2d4735d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d47362: mov    rdi,rax
    0x2d47365: mov    esi,ebp
    0x2d47367: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2d4736c: mov    QWORD PTR [rsp+0x28],rax
    0x2d47371: mov    rdi,r15
    0x2d47374: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x2d47379: mov    DWORD PTR [rsp+0xc],eax
    0x2d4737d: mov    rdi,r15
    0x2d47380: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2d47385: mov    r14d,eax
    0x2d47388: mov    rdi,r15
    0x2d4738b: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2d47390: mov    r13d,eax
    0x2d47393: lea    eax,[r14+0x1]
    0x2d47397: cmp    eax,0x2
    0x2d4739a: jb     2d473d0
    0x2d4739c: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2d473a1: mov    rdi,rax
    0x2d473a4: mov    esi,r14d
    0x2d473a7: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2d473ac: mov    r14,rax
    0x2d473af: jmp    2d473d3
    0x2d473b1: mov    rdi,rbx
    0x2d473b4: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2d473b9: mov    eax,0x1
    0x2d473be: add    rsp,0xd8
    0x2d473c5: pop    rbx
    0x2d473c6: pop    r12
    0x2d473c8: pop    r13
    0x2d473ca: pop    r14
    0x2d473cc: pop    r15
    0x2d473ce: pop    rbp
    0x2d473cf: ret
    0x2d473d0: xor    r14d,r14d
    0x2d473d3: lea    rsi,[rip+0x2418d0]        # 2f88caa <GameSummaryRepository_CurrentVersion+0x163a>
    0x2d473da: lea    r12,[rsp+0x58]
    0x2d473df: mov    rdi,r12
    0x2d473e2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d473e7: mov    rdi,r12
    0x2d473ea: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2d473ef: mov    rcx,rax
    0x2d473f2: add    ebp,0x1
    0x2d473f5: lea    rdx,[rip+0x2418c6]        # 2f88cc2 <GameSummaryRepository_CurrentVersion+0x1652>
    0x2d473fc: lea    rdi,[rsp+0x30]
    0x2d47401: mov    esi,0x20
    0x2d47406: xor    eax,eax
    0x2d47408: mov    r8d,ebp
    0x2d4740b: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d47410: test   r14,r14
    0x2d47413: je     2d47430
    0x2d47415: mov    rdi,r14
    0x2d47418: call   1ed8ff0 <GameCore::Definition::Civilization::GetName() const@plt>
    0x2d4741d: mov    ebp,DWORD PTR [rsp+0xc]
    0x2d47421: lea    rdi,[rsp+0x10]
    0x2d47426: mov    rsi,rax
    0x2d47429: call   1f93620 <String::TempT<(String::Encoding)0>::TempT(char const*)@plt>
    0x2d4742e: jmp    2d47443
    0x2d47430: lea    rdi,[rsp+0x10]
    0x2d47435: lea    rsi,[rsp+0x30]
    0x2d4743a: call   1f93620 <String::TempT<(String::Encoding)0>::TempT(char const*)@plt>
    0x2d4743f: mov    ebp,DWORD PTR [rsp+0xc]
    0x2d47443: xor    esi,esi
    0x2d47445: mov    edx,0x11
    0x2d4744a: mov    rdi,rbx
    0x2d4744d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d47452: lea    rdi,[rsp+0x10]
    0x2d47457: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2d4745c: mov    rdi,rbx
    0x2d4745f: mov    rsi,rax
    0x2d47462: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d47467: lea    rdx,[rip+0x21ea41]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2d4746e: mov    esi,0xfffffffe
    0x2d47473: mov    rdi,rbx
    0x2d47476: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4747b: mov    rdi,rbx
    0x2d4747e: mov    esi,ebp
    0x2d47480: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d47485: lea    rdx,[rip+0x24167e]        # 2f88b0a <GameSummaryRepository_CurrentVersion+0x149a>
    0x2d4748c: mov    esi,0xfffffffe
    0x2d47491: mov    rdi,rbx
    0x2d47494: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47499: xor    esi,esi
    0x2d4749b: cmp    ebp,0x3
    0x2d4749e: sete   sil
    0x2d474a2: mov    rdi,rbx
    0x2d474a5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d474aa: lea    rdx,[rip+0x1c8bf2]        # 2f100a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe3>
    0x2d474b1: mov    esi,0xfffffffe
    0x2d474b6: mov    rdi,rbx
    0x2d474b9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d474be: xor    esi,esi
    0x2d474c0: cmp    r13d,0x253718b0
    0x2d474c7: sete   sil
    0x2d474cb: mov    rdi,rbx
    0x2d474ce: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d474d3: lea    rdx,[rip+0x2417ee]        # 2f88cc8 <GameSummaryRepository_CurrentVersion+0x1658>
    0x2d474da: mov    esi,0xfffffffe
    0x2d474df: mov    rdi,rbx
    0x2d474e2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d474e7: xor    esi,esi
    0x2d474e9: cmp    r13d,0xc2577075
    0x2d474f0: sete   sil
    0x2d474f4: mov    rdi,rbx
    0x2d474f7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d474fc: lea    rdx,[rip+0x2417cf]        # 2f88cd2 <GameSummaryRepository_CurrentVersion+0x1662>
    0x2d47503: mov    esi,0xfffffffe
    0x2d47508: mov    rdi,rbx
    0x2d4750b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47510: xor    esi,esi
    0x2d47512: cmp    r13d,0xd959ec24
    0x2d47519: sete   sil
    0x2d4751d: mov    rdi,rbx
    0x2d47520: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d47525: lea    rdx,[rip+0x1c8ba1]        # 2f100cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x10d>
    0x2d4752c: mov    esi,0xfffffffe
    0x2d47531: mov    rdi,rbx
    0x2d47534: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47539: xor    esi,esi
    0x2d4753b: cmp    r13d,0x4e6b0a0
    0x2d47542: sete   sil
    0x2d47546: mov    rdi,rbx
    0x2d47549: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d4754e: lea    rdx,[rip+0x1cee12]        # 2f16367 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x77>
    0x2d47555: mov    esi,0xfffffffe
    0x2d4755a: mov    rdi,rbx
    0x2d4755d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47562: mov    esi,0x1
    0x2d47567: mov    rdi,r15
    0x2d4756a: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2d4756f: mov    rdi,rbx
    0x2d47572: mov    rsi,rax
    0x2d47575: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d4757a: lea    rdx,[rip+0x21e8cb]        # 2f65e4c <Serialization::CurrentVersion+0xe4>
    0x2d47581: mov    esi,0xfffffffe
    0x2d47586: mov    rdi,rbx
    0x2d47589: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4758e: mov    esi,0x1
    0x2d47593: mov    rdi,r15
    0x2d47596: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x2d4759b: mov    rdi,rbx
    0x2d4759e: mov    rsi,rax
    0x2d475a1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d475a6: lea    rdx,[rip+0x244f3c]        # 2f8c4e9 <rapidjson::internal::Pow10(int)::e+0x9d9>
    0x2d475ad: mov    esi,0xfffffffe
    0x2d475b2: mov    rdi,rbx
    0x2d475b5: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d475ba: mov    rdi,r15
    0x2d475bd: call   1fb89a8 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const@plt>
    0x2d475c2: mov    rdi,rbx
    0x2d475c5: mov    rsi,rax
    0x2d475c8: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d475cd: lea    rdx,[rip+0x154767]        # 2e9bd3b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x660b>
    0x2d475d4: mov    esi,0xfffffffe
    0x2d475d9: mov    rdi,rbx
    0x2d475dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d475e1: mov    rdi,r15
    0x2d475e4: call   1f094c0 <GameCore::Configuration::Player::Instance::GetStartingEraTypeID() const@plt>
    0x2d475e9: mov    r14,QWORD PTR [rsp+0x28]
    0x2d475ee: test   eax,eax
    0x2d475f0: je     2d47601
    0x2d475f2: xor    esi,esi
    0x2d475f4: mov    rdi,r15
    0x2d475f7: call   1ed29f0 <GameCore::Configuration::Player::Instance::GetStartingEraTypeName(bool) const@plt>
    0x2d475fc: mov    rsi,rax
    0x2d475ff: jmp    2d47630
    0x2d47601: test   r14,r14
    0x2d47604: je     2d4762e
    0x2d47606: mov    rdi,r14
    0x2d47609: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2d4760e: mov    edi,eax
    0x2d47610: call   1f033d0 <GameCore::Types::GetIndex(GameCore::EraTypes)@plt>
    0x2d47615: cmp    eax,0xffffffff
    0x2d47618: je     2d4762e
    0x2d4761a: mov    rdi,r14
    0x2d4761d: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2d47622: mov    edi,eax
    0x2d47624: call   1f50f70 <GameCore::Types::GetName(GameCore::EraTypes)@plt>
    0x2d47629: mov    rsi,rax
    0x2d4762c: jmp    2d47630
    0x2d4762e: xor    esi,esi
    0x2d47630: mov    rdi,rbx
    0x2d47633: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d47638: lea    rdx,[rip+0x244ebc]        # 2f8c4fb <rapidjson::internal::Pow10(int)::e+0x9eb>
    0x2d4763f: mov    esi,0xfffffffe
    0x2d47644: mov    rdi,rbx
    0x2d47647: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4764c: test   r14,r14
    0x2d4764f: je     2d47677
    0x2d47651: mov    rdi,r14
    0x2d47654: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2d47659: lea    rdi,[rsp+0x20]
    0x2d4765e: mov    rsi,rax
    0x2d47661: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2d47666: lea    rdi,[rsp+0x20]
    0x2d4766b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2d47670: mov    esi,eax
    0x2d47672: mov    bpl,0x1
    0x2d47675: jmp    2d4767b
    0x2d47677: xor    ebp,ebp
    0x2d47679: xor    esi,esi
    0x2d4767b: mov    rdi,rbx
    0x2d4767e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d47683: test   bpl,bpl
    0x2d47686: lea    rdx,[rip+0x244e9e]        # 2f8c52b <rapidjson::internal::Pow10(int)::e+0xa1b>
    0x2d4768d: mov    esi,0xfffffffe
    0x2d47692: mov    rdi,rbx
    0x2d47695: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4769a: test   r14,r14
    0x2d4769d: je     2d476c5
    0x2d4769f: mov    rdi,r14
    0x2d476a2: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2d476a7: lea    rdi,[rsp+0x18]
    0x2d476ac: mov    rsi,rax
    0x2d476af: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2d476b4: lea    rdi,[rsp+0x18]
    0x2d476b9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2d476be: mov    esi,eax
    0x2d476c0: mov    bpl,0x1
    0x2d476c3: jmp    2d476c9
    0x2d476c5: xor    ebp,ebp
    0x2d476c7: xor    esi,esi
    0x2d476c9: mov    rdi,rbx
    0x2d476cc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d476d1: test   bpl,bpl
    0x2d476d4: lea    rdx,[rip+0x21a1f4]        # 2f618cf <Serialization::CurrentVersion+0x10b>
    0x2d476db: mov    esi,0xfffffffe
    0x2d476e0: mov    rdi,rbx
    0x2d476e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d476e8: lea    rdi,[rsp+0x10]
    0x2d476ed: call   1eecb00 <String::BasicT<Platform::StaticTempAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d476f2: lea    rdi,[rsp+0x58]
    0x2d476f7: call   1e2f960 <Localization::String::~String()@plt>
    0x2d476fc: jmp    2d473b9
    0x2d47701: jmp    2d4771b
    0x2d47703: jmp    2d4771b
    0x2d47705: jmp    2d47707
    0x2d47707: mov    rbx,rax
    0x2d4770a: test   bpl,bpl
    0x2d4770d: jmp    2d4771e
    0x2d4770f: mov    rbx,rax
    0x2d47712: jmp    2d47728
    0x2d47714: mov    rbx,rax
    0x2d47717: jmp    2d47728
    0x2d47719: jmp    2d4771b
    0x2d4771b: mov    rbx,rax
    0x2d4771e: lea    rdi,[rsp+0x10]
    0x2d47723: call   1eecb00 <String::BasicT<Platform::StaticTempAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d47728: lea    rdi,[rsp+0x58]
    0x2d4772d: call   1e2f960 <Localization::String::~String()@plt>
    0x2d47732: mov    rdi,rbx
    0x2d47735: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d472f0";
}
// XP2 pending 0x2d47740
int32 GameCore::Lua::IWorldBuilderPlayerManager::lGetMaxPlayers(lua_State * L) {
    /* XP2 assembly
    0x2d47740: push   rax
    0x2d47741: mov    esi,0x40
    0x2d47746: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d4774b: mov    eax,0x1
    0x2d47750: pop    rcx
    0x2d47751: ret
    */
    throw "TODO: reconstruct 0x2d47740";
}
// XP2 pending 0x2d47760
int32 GameCore::Lua::IWorldBuilderPlayerManager::lPlayerHasTech(lua_State * L) {
    /* XP2 assembly
    0x2d47760: push   rbp
    0x2d47761: push   r14
    0x2d47763: push   rbx
    0x2d47764: mov    rbx,rdi
    0x2d47767: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4776c: cmp    eax,0x3
    0x2d4776f: jne    2d477e9
    0x2d47771: mov    esi,0x2
    0x2d47776: mov    rdi,rbx
    0x2d47779: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4777e: test   eax,eax
    0x2d47780: je     2d477e9
    0x2d47782: mov    esi,0x3
    0x2d47787: mov    rdi,rbx
    0x2d4778a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4778f: test   eax,eax
    0x2d47791: je     2d477e9
    0x2d47793: mov    esi,0x2
    0x2d47798: mov    rdi,rbx
    0x2d4779b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d477a0: mov    ebp,eax
    0x2d477a2: mov    esi,0x3
    0x2d477a7: mov    rdi,rbx
    0x2d477aa: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d477af: mov    r14d,eax
    0x2d477b2: cmp    ebp,0x3f
    0x2d477b5: ja     2d477e9
    0x2d477b7: cmp    r14d,0xffffffff
    0x2d477bb: je     2d477e9
    0x2d477bd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d477c2: mov    rdi,rax
    0x2d477c5: mov    esi,ebp
    0x2d477c7: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2d477cc: test   rax,rax
    0x2d477cf: je     2d477e9
    0x2d477d1: mov    rdi,rax
    0x2d477d4: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2d477d9: mov    rdi,rax
    0x2d477dc: mov    esi,r14d
    0x2d477df: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2d477e4: movzx  esi,al
    0x2d477e7: jmp    2d477eb
    0x2d477e9: xor    esi,esi
    0x2d477eb: mov    rdi,rbx
    0x2d477ee: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d477f3: mov    eax,0x1
    0x2d477f8: pop    rbx
    0x2d477f9: pop    r14
    0x2d477fb: pop    rbp
    0x2d477fc: ret
    */
    throw "TODO: reconstruct 0x2d47760";
}
// XP2 pending 0x2d47800
int32 GameCore::Lua::IWorldBuilderPlayerManager::lPlayerHasCivic(lua_State * L) {
    /* XP2 assembly
    0x2d47800: push   rbp
    0x2d47801: push   r14
    0x2d47803: push   rbx
    0x2d47804: mov    rbx,rdi
    0x2d47807: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4780c: cmp    eax,0x3
    0x2d4780f: jne    2d47889
    0x2d47811: mov    esi,0x2
    0x2d47816: mov    rdi,rbx
    0x2d47819: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4781e: test   eax,eax
    0x2d47820: je     2d47889
    0x2d47822: mov    esi,0x3
    0x2d47827: mov    rdi,rbx
    0x2d4782a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2d4782f: test   eax,eax
    0x2d47831: je     2d47889
    0x2d47833: mov    esi,0x2
    0x2d47838: mov    rdi,rbx
    0x2d4783b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d47840: mov    ebp,eax
    0x2d47842: mov    esi,0x3
    0x2d47847: mov    rdi,rbx
    0x2d4784a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4784f: mov    r14d,eax
    0x2d47852: cmp    ebp,0x3f
    0x2d47855: ja     2d47889
    0x2d47857: cmp    r14d,0xffffffff
    0x2d4785b: je     2d47889
    0x2d4785d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d47862: mov    rdi,rax
    0x2d47865: mov    esi,ebp
    0x2d47867: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2d4786c: test   rax,rax
    0x2d4786f: je     2d47889
    0x2d47871: mov    rdi,rax
    0x2d47874: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2d47879: mov    rdi,rax
    0x2d4787c: mov    esi,r14d
    0x2d4787f: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2d47884: movzx  esi,al
    0x2d47887: jmp    2d4788b
    0x2d47889: xor    esi,esi
    0x2d4788b: mov    rdi,rbx
    0x2d4788e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2d47893: mov    eax,0x1
    0x2d47898: pop    rbx
    0x2d47899: pop    r14
    0x2d4789b: pop    rbp
    0x2d4789c: ret
    */
    throw "TODO: reconstruct 0x2d47800";
}
// XP2 pending 0x2d478a0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lGetStartPositionInfo(lua_State * L) {
    /* XP2 assembly
    0x2d478a0: push   r15
    0x2d478a2: push   r14
    0x2d478a4: push   rbx
    0x2d478a5: sub    rsp,0x10
    0x2d478a9: mov    r15,rdi
    0x2d478ac: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d478b1: mov    rbx,rax
    0x2d478b4: mov    rdi,rsp
    0x2d478b7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d478bc: mov    rdi,r15
    0x2d478bf: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d478c4: cmp    eax,0x2
    0x2d478c7: jl     2d47954
    0x2d478cd: mov    rsi,rsp
    0x2d478d0: lea    r8,[rsp+0xc]
    0x2d478d5: mov    edx,0x2
    0x2d478da: xor    ecx,ecx
    0x2d478dc: mov    rdi,r15
    0x2d478df: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d478e4: test   al,al
    0x2d478e6: je     2d47954
    0x2d478e8: mov    rsi,rsp
    0x2d478eb: mov    rdi,rbx
    0x2d478ee: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d478f3: test   al,al
    0x2d478f5: je     2d47954
    0x2d478f7: mov    rdi,rbx
    0x2d478fa: call   1ec1cd0 <GameCore::Map::Instance::GetStartPositioner() const@plt>
    0x2d478ff: mov    r14,rax
    0x2d47902: mov    rsi,rsp
    0x2d47905: mov    rdi,rbx
    0x2d47908: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d4790d: mov    rdi,r14
    0x2d47910: mov    esi,eax
    0x2d47912: call   1f124a0 <GameCore::Map::StartPositioner::GetStartPosInfo(int) const@plt>
    0x2d47917: mov    r14,rax
    0x2d4791a: test   r14d,r14d
    0x2d4791d: je     2d47954
    0x2d4791f: xor    esi,esi
    0x2d47921: mov    edx,0x2
    0x2d47926: mov    rdi,r15
    0x2d47929: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2d4792e: lea    eax,[r14-0x1]
    0x2d47932: cmp    eax,0x4
    0x2d47935: ja     2d4795c
    0x2d47937: shr    r14,0x20
    0x2d4793b: lea    rcx,[rip+0x24115e]        # 2f88aa0 <GameSummaryRepository_CurrentVersion+0x1430>
    0x2d47942: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2d47946: add    rax,rcx
    0x2d47949: jmp    rax
    0x2d4794b: lea    rbx,[rip+0x1a82d9]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x2d47952: jmp    2d4797b
    0x2d47954: mov    rdi,r15
    0x2d47957: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2d4795c: mov    eax,0x1
    0x2d47961: add    rsp,0x10
    0x2d47965: pop    rbx
    0x2d47966: pop    r14
    0x2d47968: pop    r15
    0x2d4796a: ret
    0x2d4796b: lea    rbx,[rip+0x244b77]        # 2f8c4e9 <rapidjson::internal::Pow10(int)::e+0x9d9>
    0x2d47972: jmp    2d4797b
    0x2d47974: lea    rbx,[rip+0x229409]        # 2f70d84 <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x54>
    0x2d4797b: mov    rdi,r15
    0x2d4797e: mov    rsi,rbx
    0x2d47981: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d47986: lea    rdx,[rip+0x219891]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2d4798d: mov    esi,0xfffffffe
    0x2d47992: mov    rdi,r15
    0x2d47995: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d4799a: mov    rdi,r15
    0x2d4799d: mov    esi,r14d
    0x2d479a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d479a5: mov    esi,0xfffffffe
    0x2d479aa: mov    rdi,r15
    0x2d479ad: mov    rdx,rbx
    0x2d479b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d479b5: jmp    2d4795c
    0x2d479b7: lea    rsi,[rip+0x241320]        # 2f88cde <GameSummaryRepository_CurrentVersion+0x166e>
    0x2d479be: jmp    2d479c7
    0x2d479c0: lea    rsi,[rip+0x241323]        # 2f88cea <GameSummaryRepository_CurrentVersion+0x167a>
    0x2d479c7: mov    rdi,r15
    0x2d479ca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2d479cf: lea    rdx,[rip+0x219848]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2d479d6: mov    esi,0xfffffffe
    0x2d479db: mov    rdi,r15
    0x2d479de: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d479e3: jmp    2d4795c
    */
    throw "TODO: reconstruct 0x2d478a0";
}
// XP2 pending 0x2d479f0
int32 GameCore::Lua::IWorldBuilderPlayerManager::lGetStartPositionPlayer(lua_State * L) {
    /* XP2 assembly
    0x2d479f0: push   rbp
    0x2d479f1: push   r14
    0x2d479f3: push   rbx
    0x2d479f4: sub    rsp,0x10
    0x2d479f8: mov    rbx,rdi
    0x2d479fb: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d47a00: mov    r14,rax
    0x2d47a03: mov    rdi,rsp
    0x2d47a06: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d47a0b: mov    rdi,rbx
    0x2d47a0e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47a13: mov    ebp,0xffffffff
    0x2d47a18: cmp    eax,0x2
    0x2d47a1b: jl     2d47a79
    0x2d47a1d: mov    rsi,rsp
    0x2d47a20: lea    r8,[rsp+0xc]
    0x2d47a25: mov    edx,0x2
    0x2d47a2a: xor    ecx,ecx
    0x2d47a2c: mov    rdi,rbx
    0x2d47a2f: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d47a34: test   al,al
    0x2d47a36: je     2d47a79
    0x2d47a38: mov    rsi,rsp
    0x2d47a3b: mov    rdi,r14
    0x2d47a3e: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d47a43: test   al,al
    0x2d47a45: je     2d47a79
    0x2d47a47: mov    rdi,r14
    0x2d47a4a: call   1ec1cd0 <GameCore::Map::Instance::GetStartPositioner() const@plt>
    0x2d47a4f: mov    rbp,rax
    0x2d47a52: mov    rsi,rsp
    0x2d47a55: mov    rdi,r14
    0x2d47a58: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d47a5d: mov    rdi,rbp
    0x2d47a60: mov    esi,eax
    0x2d47a62: call   1f124a0 <GameCore::Map::StartPositioner::GetStartPosInfo(int) const@plt>
    0x2d47a67: mov    rcx,rax
    0x2d47a6a: shr    rcx,0x20
    0x2d47a6e: cmp    eax,0x1
    0x2d47a71: mov    ebp,0xffffffff
    0x2d47a76: cmove  ebp,ecx
    0x2d47a79: mov    rdi,rbx
    0x2d47a7c: mov    esi,ebp
    0x2d47a7e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d47a83: mov    eax,0x1
    0x2d47a88: add    rsp,0x10
    0x2d47a8c: pop    rbx
    0x2d47a8d: pop    r14
    0x2d47a8f: pop    rbp
    0x2d47a90: ret
    */
    throw "TODO: reconstruct 0x2d479f0";
}
#endif // XP2 scaffold
