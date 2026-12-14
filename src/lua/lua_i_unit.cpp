
#if 0 // XP2 scaffold
// GameCore::Lua::IUnit
// XP2 pending 0x2ce1050
void GameCore::Lua::IUnit::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ce1050: push   rbp
    0x2ce1051: push   rbx
    0x2ce1052: push   rax
    0x2ce1053: mov    ebp,esi
    0x2ce1055: mov    rbx,rdi
    0x2ce1058: mov    rsi,QWORD PTR [rip+0xe40009]        # 3b21068 <GameCore::Lua::IUnit::lGetID(lua_State*)+0xe3f3f8>
    0x2ce105f: lea    rcx,[rip+0x228d64]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2ce1066: xor    edx,edx
    0x2ce1068: xor    r8d,r8d
    0x2ce106b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1070: lea    rdx,[rip+0x228d54]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2ce1077: mov    rdi,rbx
    0x2ce107a: mov    esi,ebp
    0x2ce107c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1081: mov    rsi,QWORD PTR [rip+0xe25850]        # 3b068d8 <GameCore::Lua::IUnit::lGetX(lua_State*)+0xe24c38>
    0x2ce1088: lea    rcx,[rip+0x228d22]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2ce108f: xor    edx,edx
    0x2ce1091: xor    r8d,r8d
    0x2ce1094: mov    rdi,rbx
    0x2ce1097: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce109c: lea    rdx,[rip+0x228d0f]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x2ce10a3: mov    rdi,rbx
    0x2ce10a6: mov    esi,ebp
    0x2ce10a8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce10ad: mov    rsi,QWORD PTR [rip+0xe26814]        # 3b078c8 <GameCore::Lua::IUnit::lGetY(lua_State*)+0xe25bf8>
    0x2ce10b4: lea    rcx,[rip+0x228cfc]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2ce10bb: xor    edx,edx
    0x2ce10bd: xor    r8d,r8d
    0x2ce10c0: mov    rdi,rbx
    0x2ce10c3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce10c8: lea    rdx,[rip+0x228ce9]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x2ce10cf: mov    rdi,rbx
    0x2ce10d2: mov    esi,ebp
    0x2ce10d4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce10d9: mov    rsi,QWORD PTR [rip+0xe2e050]        # 3b0f130 <GameCore::Lua::IUnit::lGetType(lua_State*)+0xe2d430>
    0x2ce10e0: lea    rcx,[rip+0x22b818]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x2ce10e7: xor    edx,edx
    0x2ce10e9: xor    r8d,r8d
    0x2ce10ec: mov    rdi,rbx
    0x2ce10ef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce10f4: lea    rdx,[rip+0x22b805]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x2ce10fb: mov    rdi,rbx
    0x2ce10fe: mov    esi,ebp
    0x2ce1100: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1105: mov    rsi,QWORD PTR [rip+0xe2616c]        # 3b07278 <GameCore::Lua::IUnit::lGetTypeHash(lua_State*)+0xe25548>
    0x2ce110c: lea    rcx,[rip+0x22b536]        # 2f0c649 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x59>
    0x2ce1113: xor    edx,edx
    0x2ce1115: xor    r8d,r8d
    0x2ce1118: mov    rdi,rbx
    0x2ce111b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1120: lea    rdx,[rip+0x22b523]        # 2f0c64a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x5a>
    0x2ce1127: mov    rdi,rbx
    0x2ce112a: mov    esi,ebp
    0x2ce112c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1131: mov    rsi,QWORD PTR [rip+0xe29030]        # 3b0a168 <GameCore::Lua::IUnit::lGetLocation(lua_State*)+0xe283d8>
    0x2ce1138: lea    rcx,[rip+0x228c7e]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x2ce113f: xor    edx,edx
    0x2ce1141: xor    r8d,r8d
    0x2ce1144: mov    rdi,rbx
    0x2ce1147: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce114c: lea    rdx,[rip+0x228c6b]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x2ce1153: mov    rdi,rbx
    0x2ce1156: mov    esi,ebp
    0x2ce1158: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce115d: mov    rsi,QWORD PTR [rip+0xe409dc]        # 3b21b40 <GameCore::Lua::IUnit::lGetOwner(lua_State*)+0xe3fd80>
    0x2ce1164: lea    rcx,[rip+0x228c75]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x2ce116b: xor    edx,edx
    0x2ce116d: xor    r8d,r8d
    0x2ce1170: mov    rdi,rbx
    0x2ce1173: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1178: lea    rdx,[rip+0x228c62]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2ce117f: mov    rdi,rbx
    0x2ce1182: mov    esi,ebp
    0x2ce1184: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1189: mov    rsi,QWORD PTR [rip+0xe390e8]        # 3b1a278 <GameCore::Lua::IUnit::lGetOriginalOwner(lua_State*)+0xe38488>
    0x2ce1190: lea    rcx,[rip+0x228c53]        # 2f09dea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xda>
    0x2ce1197: xor    edx,edx
    0x2ce1199: xor    r8d,r8d
    0x2ce119c: mov    rdi,rbx
    0x2ce119f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce11a4: lea    rdx,[rip+0x228c40]        # 2f09deb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xdb>
    0x2ce11ab: mov    rdi,rbx
    0x2ce11ae: mov    esi,ebp
    0x2ce11b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce11b5: mov    rsi,QWORD PTR [rip+0xe2e174]        # 3b0f330 <GameCore::Lua::IUnit::lGetDamage(lua_State*)+0xe2d510>
    0x2ce11bc: lea    rcx,[rip+0x22b745]        # 2f0c908 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb8>
    0x2ce11c3: xor    edx,edx
    0x2ce11c5: xor    r8d,r8d
    0x2ce11c8: mov    rdi,rbx
    0x2ce11cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce11d0: lea    rdx,[rip+0x22b732]        # 2f0c909 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb9>
    0x2ce11d7: mov    rdi,rbx
    0x2ce11da: mov    esi,ebp
    0x2ce11dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce11e1: mov    rsi,QWORD PTR [rip+0xe28978]        # 3b09b60 <GameCore::Lua::IUnit::lChangeDamage(lua_State*)+0xe27d10>
    0x2ce11e8: lea    rcx,[rip+0x29aa97]        # 2f7bc86 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x416>
    0x2ce11ef: xor    edx,edx
    0x2ce11f1: xor    r8d,r8d
    0x2ce11f4: mov    rdi,rbx
    0x2ce11f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce11fc: lea    rdx,[rip+0x29aa84]        # 2f7bc87 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x417>
    0x2ce1203: mov    rdi,rbx
    0x2ce1206: mov    esi,ebp
    0x2ce1208: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce120d: mov    rsi,QWORD PTR [rip+0xe275e4]        # 3b087f8 <GameCore::Lua::IUnit::lSetDamage(lua_State*)+0xe26968>
    0x2ce1214: lea    rcx,[rip+0x29aa60]        # 2f7bc7b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x40b>
    0x2ce121b: xor    edx,edx
    0x2ce121d: xor    r8d,r8d
    0x2ce1220: mov    rdi,rbx
    0x2ce1223: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1228: lea    rdx,[rip+0x29aa4d]        # 2f7bc7c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x40c>
    0x2ce122f: mov    rdi,rbx
    0x2ce1232: mov    esi,ebp
    0x2ce1234: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1239: mov    rsi,QWORD PTR [rip+0xe318c0]        # 3b12b00 <GameCore::Lua::IUnit::lGetMaxDamage(lua_State*)+0xe30c30>
    0x2ce1240: lea    rcx,[rip+0x22b6cc]        # 2f0c913 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc3>
    0x2ce1247: xor    edx,edx
    0x2ce1249: xor    r8d,r8d
    0x2ce124c: mov    rdi,rbx
    0x2ce124f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1254: lea    rdx,[rip+0x22b6b9]        # 2f0c914 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xc4>
    0x2ce125b: mov    rdi,rbx
    0x2ce125e: mov    esi,ebp
    0x2ce1260: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1265: mov    rsi,QWORD PTR [rip+0xe3dd6c]        # 3b1efd8 <GameCore::Lua::IUnit::lGetMaxMoves(lua_State*)+0xe3d0d8>
    0x2ce126c: lea    rcx,[rip+0x232539]        # 2f137ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1fc>
    0x2ce1273: xor    edx,edx
    0x2ce1275: xor    r8d,r8d
    0x2ce1278: mov    rdi,rbx
    0x2ce127b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1280: lea    rdx,[rip+0x232526]        # 2f137ad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1fd>
    0x2ce1287: mov    rdi,rbx
    0x2ce128a: mov    esi,ebp
    0x2ce128c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1291: mov    rsi,QWORD PTR [rip+0xe36528]        # 3b177c0 <GameCore::Lua::IUnit::lGetComponentID(lua_State*)+0xe35890>
    0x2ce1298: lea    rcx,[rip+0x228cef]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x2ce129f: xor    edx,edx
    0x2ce12a1: xor    r8d,r8d
    0x2ce12a4: mov    rdi,rbx
    0x2ce12a7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce12ac: lea    rdx,[rip+0x228cdc]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2ce12b3: mov    rdi,rbx
    0x2ce12b6: mov    esi,ebp
    0x2ce12b8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce12bd: mov    rsi,QWORD PTR [rip+0xe2b824]        # 3b0cae8 <GameCore::Lua::IUnit::lGetExtraMoves(lua_State*)+0xe2ab78>
    0x2ce12c4: lea    rcx,[rip+0x2a1795]        # 2f82a60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x160>
    0x2ce12cb: xor    edx,edx
    0x2ce12cd: xor    r8d,r8d
    0x2ce12d0: mov    rdi,rbx
    0x2ce12d3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce12d8: lea    rdx,[rip+0x2a1782]        # 2f82a61 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x161>
    0x2ce12df: mov    rdi,rbx
    0x2ce12e2: mov    esi,ebp
    0x2ce12e4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce12e9: mov    rsi,QWORD PTR [rip+0xe37260]        # 3b18550 <GameCore::Lua::IUnit::lChangeExtraMoves(lua_State*)+0xe365a0>
    0x2ce12f0: lea    rcx,[rip+0x2a1778]        # 2f82a6f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x16f>
    0x2ce12f7: xor    edx,edx
    0x2ce12f9: xor    r8d,r8d
    0x2ce12fc: mov    rdi,rbx
    0x2ce12ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1304: lea    rdx,[rip+0x2a1765]        # 2f82a70 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x170>
    0x2ce130b: mov    rdi,rbx
    0x2ce130e: mov    esi,ebp
    0x2ce1310: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1315: mov    rsi,QWORD PTR [rip+0xe2e734]        # 3b0fa50 <GameCore::Lua::IUnit::lGetMovesRemaining(lua_State*)+0xe2da50>
    0x2ce131c: lea    rcx,[rip+0x232496]        # 2f137b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x209>
    0x2ce1323: xor    edx,edx
    0x2ce1325: xor    r8d,r8d
    0x2ce1328: mov    rdi,rbx
    0x2ce132b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1330: lea    rdx,[rip+0x232483]        # 2f137ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x20a>
    0x2ce1337: mov    rdi,rbx
    0x2ce133a: mov    esi,ebp
    0x2ce133c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1341: mov    rsi,QWORD PTR [rip+0xe2fca0]        # 3b10fe8 <GameCore::Lua::IUnit::lChangeMovesRemaining(lua_State*)+0xe2e0f8>
    0x2ce1348: lea    rcx,[rip+0x2a1732]        # 2f82a81 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x181>
    0x2ce134f: xor    edx,edx
    0x2ce1351: xor    r8d,r8d
    0x2ce1354: mov    rdi,rbx
    0x2ce1357: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce135c: lea    rdx,[rip+0x2a171f]        # 2f82a82 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x182>
    0x2ce1363: mov    rdi,rbx
    0x2ce1366: mov    esi,ebp
    0x2ce1368: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce136d: mov    rsi,QWORD PTR [rip+0xe2544c]        # 3b067c0 <GameCore::Lua::IUnit::lGetName(lua_State*)+0xe24770>
    0x2ce1374: lea    rcx,[rip+0x228aaa]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x2ce137b: xor    edx,edx
    0x2ce137d: xor    r8d,r8d
    0x2ce1380: mov    rdi,rbx
    0x2ce1383: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1388: lea    rdx,[rip+0x228a97]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x2ce138f: mov    rdi,rbx
    0x2ce1392: mov    esi,ebp
    0x2ce1394: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1399: mov    rsi,QWORD PTR [rip+0xe2e468]        # 3b0f808 <GameCore::Lua::IUnit::lGetDomain(lua_State*)+0xe2d788>
    0x2ce13a0: lea    rcx,[rip+0x2a16f0]        # 2f82a97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x197>
    0x2ce13a7: xor    edx,edx
    0x2ce13a9: xor    r8d,r8d
    0x2ce13ac: mov    rdi,rbx
    0x2ce13af: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce13b4: lea    rdx,[rip+0x2a16dd]        # 2f82a98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x198>
    0x2ce13bb: mov    rdi,rbx
    0x2ce13be: mov    esi,ebp
    0x2ce13c0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce13c5: mov    rsi,QWORD PTR [rip+0xe36cec]        # 3b180b8 <GameCore::Lua::IUnit::lGetExperience(lua_State*)+0xe36008>
    0x2ce13cc: lea    rcx,[rip+0x23229b]        # 2f1366e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xbe>
    0x2ce13d3: xor    edx,edx
    0x2ce13d5: xor    r8d,r8d
    0x2ce13d8: mov    rdi,rbx
    0x2ce13db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce13e0: lea    rdx,[rip+0x232288]        # 2f1366f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xbf>
    0x2ce13e7: mov    rdi,rbx
    0x2ce13ea: mov    esi,ebp
    0x2ce13ec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce13f1: mov    rsi,QWORD PTR [rip+0xe29a18]        # 3b0ae10 <GameCore::Lua::IUnit::lSetFortifyTurns(lua_State*)+0xe28d30>
    0x2ce13f8: lea    rcx,[rip+0x2a16a3]        # 2f82aa2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1a2>
    0x2ce13ff: xor    edx,edx
    0x2ce1401: xor    r8d,r8d
    0x2ce1404: mov    rdi,rbx
    0x2ce1407: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce140c: lea    rdx,[rip+0x2a1690]        # 2f82aa3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1a3>
    0x2ce1413: mov    rdi,rbx
    0x2ce1416: mov    esi,ebp
    0x2ce1418: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce141d: mov    rsi,QWORD PTR [rip+0xe347d4]        # 3b15bf8 <GameCore::Lua::IUnit::lGetFortifyTurns(lua_State*)+0xe33ad8>
    0x2ce1424: lea    rcx,[rip+0x23249c]        # 2f138c7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x317>
    0x2ce142b: xor    edx,edx
    0x2ce142d: xor    r8d,r8d
    0x2ce1430: mov    rdi,rbx
    0x2ce1433: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1438: lea    rdx,[rip+0x232489]        # 2f138c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x318>
    0x2ce143f: mov    rdi,rbx
    0x2ce1442: mov    esi,ebp
    0x2ce1444: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1449: mov    rsi,QWORD PTR [rip+0xe2f488]        # 3b108d8 <GameCore::Lua::IUnit::lGetUpgradeCost(lua_State*)+0xe2e788>
    0x2ce1450: lea    rcx,[rip+0x2324e3]        # 2f1393a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x38a>
    0x2ce1457: xor    edx,edx
    0x2ce1459: xor    r8d,r8d
    0x2ce145c: mov    rdi,rbx
    0x2ce145f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1464: lea    rdx,[rip+0x2324d0]        # 2f1393b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x38b>
    0x2ce146b: mov    rdi,rbx
    0x2ce146e: mov    esi,ebp
    0x2ce1470: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1475: mov    rsi,QWORD PTR [rip+0xe2e414]        # 3b0f890 <GameCore::Lua::IUnit::lIsGreatPerson(lua_State*)+0xe2d700>
    0x2ce147c: lea    rcx,[rip+0x232b80]        # 2f14003 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xb3>
    0x2ce1483: xor    edx,edx
    0x2ce1485: xor    r8d,r8d
    0x2ce1488: mov    rdi,rbx
    0x2ce148b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1490: lea    rdx,[rip+0x232b6d]        # 2f14004 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>+0xb4>
    0x2ce1497: mov    rdi,rbx
    0x2ce149a: mov    esi,ebp
    0x2ce149c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce14a1: mov    rsi,QWORD PTR [rip+0xe383b8]        # 3b19860 <GameCore::Lua::IUnit::lIsDelayedDeath(lua_State*)+0xe376a0>
    0x2ce14a8: lea    rcx,[rip+0x232204]        # 2f136b3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x103>
    0x2ce14af: xor    edx,edx
    0x2ce14b1: xor    r8d,r8d
    0x2ce14b4: mov    rdi,rbx
    0x2ce14b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce14bc: lea    rdx,[rip+0x2321f1]        # 2f136b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x104>
    0x2ce14c3: mov    rdi,rbx
    0x2ce14c6: mov    esi,ebp
    0x2ce14c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce14cd: mov    rsi,QWORD PTR [rip+0xe37acc]        # 3b18fa0 <GameCore::Lua::IUnit::lIsDead(lua_State*)+0xe36db0>
    0x2ce14d4: lea    rcx,[rip+0x2321e8]        # 2f136c3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x113>
    0x2ce14db: xor    edx,edx
    0x2ce14dd: xor    r8d,r8d
    0x2ce14e0: mov    rdi,rbx
    0x2ce14e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce14e8: lea    rdx,[rip+0x2321d5]        # 2f136c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x114>
    0x2ce14ef: mov    rdi,rbx
    0x2ce14f2: mov    esi,ebp
    0x2ce14f4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce14f9: mov    rsi,QWORD PTR [rip+0xe2f998]        # 3b10e98 <GameCore::Lua::IUnit::lIsReadyToAutomate(lua_State*)+0xe2ec78>
    0x2ce1500: lea    rcx,[rip+0x2321c4]        # 2f136cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x11b>
    0x2ce1507: xor    edx,edx
    0x2ce1509: xor    r8d,r8d
    0x2ce150c: mov    rdi,rbx
    0x2ce150f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1514: lea    rdx,[rip+0x2321b1]        # 2f136cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x11c>
    0x2ce151b: mov    rdi,rbx
    0x2ce151e: mov    esi,ebp
    0x2ce1520: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1525: mov    rsi,QWORD PTR [rip+0xe32244]        # 3b13770 <GameCore::Lua::IUnit::lIsReadyToSelect(lua_State*)+0xe31520>
    0x2ce152c: lea    rcx,[rip+0x2321ab]        # 2f136de <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x12e>
    0x2ce1533: xor    edx,edx
    0x2ce1535: xor    r8d,r8d
    0x2ce1538: mov    rdi,rbx
    0x2ce153b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1540: lea    rdx,[rip+0x232198]        # 2f136df <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x12f>
    0x2ce1547: mov    rdi,rbx
    0x2ce154a: mov    esi,ebp
    0x2ce154c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1551: mov    rsi,QWORD PTR [rip+0xe2f350]        # 3b108a8 <GameCore::Lua::IUnit::lIsReadyToMove(lua_State*)+0xe2e628>
    0x2ce1558: lea    rcx,[rip+0x232190]        # 2f136ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x13f>
    0x2ce155f: xor    edx,edx
    0x2ce1561: xor    r8d,r8d
    0x2ce1564: mov    rdi,rbx
    0x2ce1567: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce156c: lea    rdx,[rip+0x23217d]        # 2f136f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x140>
    0x2ce1573: mov    rdi,rbx
    0x2ce1576: mov    esi,ebp
    0x2ce1578: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce157d: mov    rsi,QWORD PTR [rip+0xe33bb4]        # 3b15138 <GameCore::Lua::IUnit::lIsEmbarked(lua_State*)+0xe32e88>
    0x2ce1584: lea    rcx,[rip+0x232183]        # 2f1370e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x15e>
    0x2ce158b: xor    edx,edx
    0x2ce158d: xor    r8d,r8d
    0x2ce1590: mov    rdi,rbx
    0x2ce1593: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1598: lea    rdx,[rip+0x25359c]        # 2f34b3b <GameCore::INVALID_ID+0x23>
    0x2ce159f: mov    rdi,rbx
    0x2ce15a2: mov    esi,ebp
    0x2ce15a4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce15a9: mov    rsi,QWORD PTR [rip+0xe3db08]        # 3b1f0b8 <GameCore::Lua::IUnit::lIsHuman(lua_State*)+0xe3cdd8>
    0x2ce15b0: lea    rcx,[rip+0x22eaeb]        # 2f100a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe2>
    0x2ce15b7: xor    edx,edx
    0x2ce15b9: xor    r8d,r8d
    0x2ce15bc: mov    rdi,rbx
    0x2ce15bf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce15c4: lea    rdx,[rip+0x22ead8]        # 2f100a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe3>
    0x2ce15cb: mov    rdi,rbx
    0x2ce15ce: mov    esi,ebp
    0x2ce15d0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce15d5: mov    rsi,QWORD PTR [rip+0xe3217c]        # 3b13758 <GameCore::Lua::IUnit::lHasPendingOperations(lua_State*)+0xe31448>
    0x2ce15dc: lea    rcx,[rip+0x232137]        # 2f1371a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x16a>
    0x2ce15e3: xor    edx,edx
    0x2ce15e5: xor    r8d,r8d
    0x2ce15e8: mov    rdi,rbx
    0x2ce15eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce15f0: lea    rdx,[rip+0x232124]        # 2f1371b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x16b>
    0x2ce15f7: mov    rdi,rbx
    0x2ce15fa: mov    esi,ebp
    0x2ce15fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1601: mov    rsi,QWORD PTR [rip+0xe2c0b8]        # 3b0d6c0 <GameCore::Lua::IUnit::lHasMovedIntoZOC(lua_State*)+0xe2b380>
    0x2ce1608: lea    rcx,[rip+0x232121]        # 2f13730 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x180>
    0x2ce160f: xor    edx,edx
    0x2ce1611: xor    r8d,r8d
    0x2ce1614: mov    rdi,rbx
    0x2ce1617: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce161c: lea    rdx,[rip+0x25356c]        # 2f34b8f <GameCore::INVALID_ID+0x77>
    0x2ce1623: mov    rdi,rbx
    0x2ce1626: mov    esi,ebp
    0x2ce1628: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce162d: mov    rsi,QWORD PTR [rip+0xe2ab64]        # 3b0c198 <GameCore::Lua::IUnit::lHasHiddenVisibility(lua_State*)+0xe29e28>
    0x2ce1634: lea    rcx,[rip+0x232106]        # 2f13741 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x191>
    0x2ce163b: xor    edx,edx
    0x2ce163d: xor    r8d,r8d
    0x2ce1640: mov    rdi,rbx
    0x2ce1643: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1648: lea    rdx,[rip+0x290a76]        # 2f720c5 <typeinfo name for GameCore::Unit::Instance+0x2d5>
    0x2ce164f: mov    rdi,rbx
    0x2ce1652: mov    esi,ebp
    0x2ce1654: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1659: mov    rsi,QWORD PTR [rip+0xe2bb80]        # 3b0d1e0 <GameCore::Lua::IUnit::lIgnoresZOC(lua_State*)+0xe2ae40>
    0x2ce1660: lea    rcx,[rip+0x2320ef]        # 2f13756 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1a6>
    0x2ce1667: xor    edx,edx
    0x2ce1669: xor    r8d,r8d
    0x2ce166c: mov    rdi,rbx
    0x2ce166f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1674: lea    rdx,[rip+0x253527]        # 2f34ba2 <GameCore::INVALID_ID+0x8a>
    0x2ce167b: mov    rdi,rbx
    0x2ce167e: mov    esi,ebp
    0x2ce1680: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1685: mov    rsi,QWORD PTR [rip+0xe2e8a4]        # 3b0ff30 <GameCore::Lua::IUnit::lGetCombat(lua_State*)+0xe2db60>
    0x2ce168c: lea    rcx,[rip+0x2320cf]        # 2f13762 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1b2>
    0x2ce1693: xor    edx,edx
    0x2ce1695: xor    r8d,r8d
    0x2ce1698: mov    rdi,rbx
    0x2ce169b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce16a0: lea    rdx,[rip+0x2320bc]        # 2f13763 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1b3>
    0x2ce16a7: mov    rdi,rbx
    0x2ce16aa: mov    esi,ebp
    0x2ce16ac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce16b1: mov    rsi,QWORD PTR [rip+0xe3ce00]        # 3b1e4b8 <GameCore::Lua::IUnit::lGetRangedCombat(lua_State*)+0xe3c088>
    0x2ce16b8: lea    rcx,[rip+0x2320ae]        # 2f1376d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1bd>
    0x2ce16bf: xor    edx,edx
    0x2ce16c1: xor    r8d,r8d
    0x2ce16c4: mov    rdi,rbx
    0x2ce16c7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce16cc: lea    rdx,[rip+0x23209b]        # 2f1376e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1be>
    0x2ce16d3: mov    rdi,rbx
    0x2ce16d6: mov    esi,ebp
    0x2ce16d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce16dd: mov    rsi,QWORD PTR [rip+0xe3b75c]        # 3b1ce40 <GameCore::Lua::IUnit::lGetBombardCombat(lua_State*)+0xe3a9e0>
    0x2ce16e4: lea    rcx,[rip+0x232093]        # 2f1377e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1ce>
    0x2ce16eb: xor    edx,edx
    0x2ce16ed: xor    r8d,r8d
    0x2ce16f0: mov    rdi,rbx
    0x2ce16f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce16f8: lea    rdx,[rip+0x232080]        # 2f1377f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1cf>
    0x2ce16ff: mov    rdi,rbx
    0x2ce1702: mov    esi,ebp
    0x2ce1704: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1709: mov    rsi,QWORD PTR [rip+0xe40738]        # 3b21e48 <GameCore::Lua::IUnit::lGetAntiAirCombat(lua_State*)+0xe3f9b8>
    0x2ce1710: lea    rcx,[rip+0x232079]        # 2f13790 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1e0>
    0x2ce1717: xor    edx,edx
    0x2ce1719: xor    r8d,r8d
    0x2ce171c: mov    rdi,rbx
    0x2ce171f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1724: lea    rdx,[rip+0x232066]        # 2f13791 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1e1>
    0x2ce172b: mov    rdi,rbx
    0x2ce172e: mov    esi,ebp
    0x2ce1730: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1735: mov    rsi,QWORD PTR [rip+0xe305a4]        # 3b11ce0 <GameCore::Lua::IUnit::lGetRange(lua_State*)+0xe2f820>
    0x2ce173c: lea    rcx,[rip+0x23205f]        # 2f137a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1f2>
    0x2ce1743: xor    edx,edx
    0x2ce1745: xor    r8d,r8d
    0x2ce1748: mov    rdi,rbx
    0x2ce174b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1750: lea    rdx,[rip+0x23204c]        # 2f137a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x1f3>
    0x2ce1757: mov    rdi,rbx
    0x2ce175a: mov    esi,ebp
    0x2ce175c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1761: mov    rsi,QWORD PTR [rip+0xe39520]        # 3b1ac88 <GameCore::Lua::IUnit::lGetMovementMovesRemaining(lua_State*)+0xe38798>
    0x2ce1768: lea    rcx,[rip+0x23205d]        # 2f137cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x21c>
    0x2ce176f: xor    edx,edx
    0x2ce1771: xor    r8d,r8d
    0x2ce1774: mov    rdi,rbx
    0x2ce1777: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce177c: lea    rdx,[rip+0x23204a]        # 2f137cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x21d>
    0x2ce1783: mov    rdi,rbx
    0x2ce1786: mov    esi,ebp
    0x2ce1788: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce178d: mov    rsi,QWORD PTR [rip+0xe2446c]        # 3b05c00 <GameCore::Lua::IUnit::lGetFormationMovesRemaining(lua_State*)+0xe236c0>
    0x2ce1794: lea    rcx,[rip+0x23204c]        # 2f137e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x237>
    0x2ce179b: xor    edx,edx
    0x2ce179d: xor    r8d,r8d
    0x2ce17a0: mov    rdi,rbx
    0x2ce17a3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce17a8: lea    rdx,[rip+0x232039]        # 2f137e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x238>
    0x2ce17af: mov    rdi,rbx
    0x2ce17b2: mov    esi,ebp
    0x2ce17b4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce17b9: mov    rsi,QWORD PTR [rip+0xe3a9f8]        # 3b1c1b8 <GameCore::Lua::IUnit::lGetAttacksRemaining(lua_State*)+0xe39c28>
    0x2ce17c0: lea    rcx,[rip+0x23203c]        # 2f13803 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x253>
    0x2ce17c7: xor    edx,edx
    0x2ce17c9: xor    r8d,r8d
    0x2ce17cc: mov    rdi,rbx
    0x2ce17cf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce17d4: lea    rdx,[rip+0x232029]        # 2f13804 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x254>
    0x2ce17db: mov    rdi,rbx
    0x2ce17de: mov    esi,ebp
    0x2ce17e0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce17e5: mov    rsi,QWORD PTR [rip+0xe29dac]        # 3b0b598 <GameCore::Lua::IUnit::lGetFormationMaxMoves(lua_State*)+0xe28fd8>
    0x2ce17ec: lea    rcx,[rip+0x232025]        # 2f13818 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x268>
    0x2ce17f3: xor    edx,edx
    0x2ce17f5: xor    r8d,r8d
    0x2ce17f8: mov    rdi,rbx
    0x2ce17fb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1800: lea    rdx,[rip+0x232012]        # 2f13819 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x269>
    0x2ce1807: mov    rdi,rbx
    0x2ce180a: mov    esi,ebp
    0x2ce180c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1811: mov    rsi,QWORD PTR [rip+0xe295c8]        # 3b0ade0 <GameCore::Lua::IUnit::lGetBuildCharges(lua_State*)+0xe287f0>
    0x2ce1818: lea    rcx,[rip+0x23200f]        # 2f1382e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x27e>
    0x2ce181f: xor    edx,edx
    0x2ce1821: xor    r8d,r8d
    0x2ce1824: mov    rdi,rbx
    0x2ce1827: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce182c: lea    rdx,[rip+0x231ffc]        # 2f1382f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x27f>
    0x2ce1833: mov    rdi,rbx
    0x2ce1836: mov    esi,ebp
    0x2ce1838: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce183d: mov    rsi,QWORD PTR [rip+0xe3cf2c]        # 3b1e770 <GameCore::Lua::IUnit::lGetDisasterCharges(lua_State*)+0xe3c150>
    0x2ce1844: lea    rcx,[rip+0x231ff4]        # 2f1383f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x28f>
    0x2ce184b: xor    edx,edx
    0x2ce184d: xor    r8d,r8d
    0x2ce1850: mov    rdi,rbx
    0x2ce1853: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1858: lea    rdx,[rip+0x231fe1]        # 2f13840 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x290>
    0x2ce185f: mov    rdi,rbx
    0x2ce1862: mov    esi,ebp
    0x2ce1864: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1869: mov    rsi,QWORD PTR [rip+0xe32f38]        # 3b147a8 <GameCore::Lua::IUnit::lGetParkCharges(lua_State*)+0xe32158>
    0x2ce1870: lea    rcx,[rip+0x231fdc]        # 2f13853 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2a3>
    0x2ce1877: xor    edx,edx
    0x2ce1879: xor    r8d,r8d
    0x2ce187c: mov    rdi,rbx
    0x2ce187f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1884: lea    rdx,[rip+0x231fc9]        # 2f13854 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2a4>
    0x2ce188b: mov    rdi,rbx
    0x2ce188e: mov    esi,ebp
    0x2ce1890: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1895: mov    rsi,QWORD PTR [rip+0xe2c684]        # 3b0df20 <GameCore::Lua::IUnit::lGetActionCharges(lua_State*)+0xe2b8a0>
    0x2ce189c: lea    rcx,[rip+0x231feb]        # 2f1388e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2de>
    0x2ce18a3: xor    edx,edx
    0x2ce18a5: xor    r8d,r8d
    0x2ce18a8: mov    rdi,rbx
    0x2ce18ab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce18b0: lea    rdx,[rip+0x231fd8]        # 2f1388f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x2df>
    0x2ce18b7: mov    rdi,rbx
    0x2ce18ba: mov    esi,ebp
    0x2ce18bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce18c1: mov    rsi,QWORD PTR [rip+0xe3dbe0]        # 3b1f4a8 <GameCore::Lua::IUnit::lSetActionCharges(lua_State*)+0xe3c5a8>
    0x2ce18c8: lea    rcx,[rip+0x2a11e4]        # 2f82ab3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1b3>
    0x2ce18cf: xor    edx,edx
    0x2ce18d1: xor    r8d,r8d
    0x2ce18d4: mov    rdi,rbx
    0x2ce18d7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce18dc: lea    rdx,[rip+0x2a11d1]        # 2f82ab4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1b4>
    0x2ce18e3: mov    rdi,rbx
    0x2ce18e6: mov    esi,ebp
    0x2ce18e8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce18ed: mov    rsi,QWORD PTR [rip+0xe3696c]        # 3b18260 <GameCore::Lua::IUnit::lChangeActionCharges(lua_State*)+0xe35350>
    0x2ce18f4: lea    rcx,[rip+0x2a11ca]        # 2f82ac5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1c5>
    0x2ce18fb: xor    edx,edx
    0x2ce18fd: xor    r8d,r8d
    0x2ce1900: mov    rdi,rbx
    0x2ce1903: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1908: lea    rdx,[rip+0x2a11b7]        # 2f82ac6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1c6>
    0x2ce190f: mov    rdi,rbx
    0x2ce1912: mov    esi,ebp
    0x2ce1914: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1919: mov    rsi,QWORD PTR [rip+0xe2e698]        # 3b0ffb8 <GameCore::Lua::IUnit::lIsHero(lua_State*)+0xe2d098>
    0x2ce1920: lea    rcx,[rip+0x2a11b3]        # 2f82ada <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1da>
    0x2ce1927: xor    edx,edx
    0x2ce1929: xor    r8d,r8d
    0x2ce192c: mov    rdi,rbx
    0x2ce192f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1934: lea    rdx,[rip+0x2a11a0]        # 2f82adb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1db>
    0x2ce193b: mov    rdi,rbx
    0x2ce193e: mov    esi,ebp
    0x2ce1940: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1945: mov    rsi,QWORD PTR [rip+0xe3ffcc]        # 3b21918 <GameCore::Lua::IUnit::lGetHeroClassType(lua_State*)+0xe3f268>
    0x2ce194c: lea    rcx,[rip+0x231fac]        # 2f138ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x34f>
    0x2ce1953: xor    edx,edx
    0x2ce1955: xor    r8d,r8d
    0x2ce1958: mov    rdi,rbx
    0x2ce195b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1960: lea    rdx,[rip+0x231f99]        # 2f13900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x350>
    0x2ce1967: mov    rdi,rbx
    0x2ce196a: mov    esi,ebp
    0x2ce196c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1971: mov    rsi,QWORD PTR [rip+0xe306d0]        # 3b12048 <GameCore::Lua::IUnit::lGetMilitaryFormation(lua_State*)+0xe2f958>
    0x2ce1978: lea    rcx,[rip+0x231f92]        # 2f13911 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x361>
    0x2ce197f: xor    edx,edx
    0x2ce1981: xor    r8d,r8d
    0x2ce1984: mov    rdi,rbx
    0x2ce1987: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce198c: lea    rdx,[rip+0x231f7f]        # 2f13912 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x362>
    0x2ce1993: mov    rdi,rbx
    0x2ce1996: mov    esi,ebp
    0x2ce1998: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce199d: mov    rsi,QWORD PTR [rip+0xe33644]        # 3b14fe8 <GameCore::Lua::IUnit::lSetMilitaryFormation(lua_State*)+0xe328c8>
    0x2ce19a4: lea    rcx,[rip+0x2a1137]        # 2f82ae2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1e2>
    0x2ce19ab: xor    edx,edx
    0x2ce19ad: xor    r8d,r8d
    0x2ce19b0: mov    rdi,rbx
    0x2ce19b3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce19b8: lea    rdx,[rip+0x2a1124]        # 2f82ae3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1e3>
    0x2ce19bf: mov    rdi,rbx
    0x2ce19c2: mov    esi,ebp
    0x2ce19c4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce19c9: mov    rsi,QWORD PTR [rip+0xe3ec60]        # 3b20630 <GameCore::Lua::IUnit::lGetFormationClass(lua_State*)+0xe3ded0>
    0x2ce19d0: lea    rcx,[rip+0x231f50]        # 2f13927 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x377>
    0x2ce19d7: xor    edx,edx
    0x2ce19d9: xor    r8d,r8d
    0x2ce19dc: mov    rdi,rbx
    0x2ce19df: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce19e4: lea    rdx,[rip+0x231f3d]        # 2f13928 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x378>
    0x2ce19eb: mov    rdi,rbx
    0x2ce19ee: mov    esi,ebp
    0x2ce19f0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce19f5: mov    rsi,QWORD PTR [rip+0xe3eca4]        # 3b206a0 <GameCore::Lua::IUnit::lGetFormationUnitCount(lua_State*)+0xe3df10>
    0x2ce19fc: lea    rcx,[rip+0x231ed5]        # 2f138d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x328>
    0x2ce1a03: xor    edx,edx
    0x2ce1a05: xor    r8d,r8d
    0x2ce1a08: mov    rdi,rbx
    0x2ce1a0b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1a10: lea    rdx,[rip+0x231ec2]        # 2f138d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x329>
    0x2ce1a17: mov    rdi,rbx
    0x2ce1a1a: mov    esi,ebp
    0x2ce1a1c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1a21: mov    rsi,QWORD PTR [rip+0xe2e3f0]        # 3b0fe18 <GameCore::Lua::IUnit::lGetFormationID(lua_State*)+0xe2d658>
    0x2ce1a28: lea    rcx,[rip+0x231ec0]        # 2f138ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x33f>
    0x2ce1a2f: xor    edx,edx
    0x2ce1a31: xor    r8d,r8d
    0x2ce1a34: mov    rdi,rbx
    0x2ce1a37: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1a3c: lea    rdx,[rip+0x231ead]        # 2f138f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x340>
    0x2ce1a43: mov    rdi,rbx
    0x2ce1a46: mov    esi,ebp
    0x2ce1a48: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1a4d: mov    rsi,QWORD PTR [rip+0xe30904]        # 3b12358 <GameCore::Lua::IUnit::lGetFormationUnits(lua_State*)+0xe2fb68>
    0x2ce1a54: lea    rcx,[rip+0x2a109d]        # 2f82af8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1f8>
    0x2ce1a5b: xor    edx,edx
    0x2ce1a5d: xor    r8d,r8d
    0x2ce1a60: mov    rdi,rbx
    0x2ce1a63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1a68: lea    rdx,[rip+0x2a108a]        # 2f82af9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x1f9>
    0x2ce1a6f: mov    rdi,rbx
    0x2ce1a72: mov    esi,ebp
    0x2ce1a74: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1a79: mov    rsi,QWORD PTR [rip+0xe26288]        # 3b07d08 <GameCore::Lua::IUnit::lGetFormationUnitIDs(lua_State*)+0xe253f8>
    0x2ce1a80: lea    rcx,[rip+0x2a1084]        # 2f82b0b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x20b>
    0x2ce1a87: xor    edx,edx
    0x2ce1a89: xor    r8d,r8d
    0x2ce1a8c: mov    rdi,rbx
    0x2ce1a8f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1a94: lea    rdx,[rip+0x2a1071]        # 2f82b0c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x20c>
    0x2ce1a9b: mov    rdi,rbx
    0x2ce1a9e: mov    esi,ebp
    0x2ce1aa0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1aa5: mov    rsi,QWORD PTR [rip+0xe3bb94]        # 3b1d640 <GameCore::Lua::IUnit::lGetReligion(lua_State*)+0xe3ac30>
    0x2ce1aac: lea    rcx,[rip+0x2283ef]        # 2f09ea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x192>
    0x2ce1ab3: xor    edx,edx
    0x2ce1ab5: xor    r8d,r8d
    0x2ce1ab8: mov    rdi,rbx
    0x2ce1abb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1ac0: lea    rdx,[rip+0x2283dc]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x2ce1ac7: mov    rdi,rbx
    0x2ce1aca: mov    esi,ebp
    0x2ce1acc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1ad1: mov    rsi,QWORD PTR [rip+0xe27f00]        # 3b099d8 <GameCore::Lua::IUnit::lGetAbility(lua_State*)+0xe26f98>
    0x2ce1ad8: lea    rcx,[rip+0x231b9e]        # 2f1367d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xcd>
    0x2ce1adf: xor    edx,edx
    0x2ce1ae1: xor    r8d,r8d
    0x2ce1ae4: mov    rdi,rbx
    0x2ce1ae7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1aec: lea    rdx,[rip+0x231b8b]        # 2f1367e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xce>
    0x2ce1af3: mov    rdi,rbx
    0x2ce1af6: mov    esi,ebp
    0x2ce1af8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1afd: mov    rsi,QWORD PTR [rip+0xe2c46c]        # 3b0df70 <GameCore::Lua::IUnit::lGetGreatPerson(lua_State*)+0xe2b500>
    0x2ce1b04: lea    rcx,[rip+0x231b7e]        # 2f13689 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xd9>
    0x2ce1b0b: xor    edx,edx
    0x2ce1b0d: xor    r8d,r8d
    0x2ce1b10: mov    rdi,rbx
    0x2ce1b13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1b18: lea    rdx,[rip+0x231b6b]        # 2f1368a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xda>
    0x2ce1b1f: mov    rdi,rbx
    0x2ce1b22: mov    esi,ebp
    0x2ce1b24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1b29: mov    rsi,QWORD PTR [rip+0xe328c8]        # 3b143f8 <GameCore::Lua::IUnit::lGetProperty(lua_State*)+0xe31958>
    0x2ce1b30: lea    rcx,[rip+0x2282f7]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x2ce1b37: xor    edx,edx
    0x2ce1b39: xor    r8d,r8d
    0x2ce1b3c: mov    rdi,rbx
    0x2ce1b3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1b44: lea    rdx,[rip+0x2282e4]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2ce1b4b: mov    rdi,rbx
    0x2ce1b4e: mov    esi,ebp
    0x2ce1b50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1b55: mov    rsi,QWORD PTR [rip+0xe3f47c]        # 3b20fd8 <GameCore::Lua::IUnit::lGetProperties(lua_State*)+0xe3e508>
    0x2ce1b5c: lea    rcx,[rip+0x2282d8]        # 2f09e3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12b>
    0x2ce1b63: xor    edx,edx
    0x2ce1b65: xor    r8d,r8d
    0x2ce1b68: mov    rdi,rbx
    0x2ce1b6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1b70: lea    rdx,[rip+0x2282c5]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x2ce1b77: mov    rdi,rbx
    0x2ce1b7a: mov    esi,ebp
    0x2ce1b7c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1b81: mov    rsi,QWORD PTR [rip+0xe29fa0]        # 3b0bb28 <GameCore::Lua::IUnit::lSetProperty(lua_State*)+0xe29008>
    0x2ce1b88: lea    rcx,[rip+0x299637]        # 2f7b1c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f6>
    0x2ce1b8f: xor    edx,edx
    0x2ce1b91: xor    r8d,r8d
    0x2ce1b94: mov    rdi,rbx
    0x2ce1b97: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1b9c: lea    rdx,[rip+0x299624]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2ce1ba3: mov    rdi,rbx
    0x2ce1ba6: mov    esi,ebp
    0x2ce1ba8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1bad: mov    rsi,QWORD PTR [rip+0xe27cbc]        # 3b09870 <GameCore::Lua::IUnit::lGetOperationType(lua_State*)+0xe26cd0>
    0x2ce1bb4: lea    rcx,[rip+0x2a0f65]        # 2f82b20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x220>
    0x2ce1bbb: xor    edx,edx
    0x2ce1bbd: xor    r8d,r8d
    0x2ce1bc0: mov    rdi,rbx
    0x2ce1bc3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1bc8: lea    rdx,[rip+0x2a0f52]        # 2f82b21 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x221>
    0x2ce1bcf: mov    rdi,rbx
    0x2ce1bd2: mov    esi,ebp
    0x2ce1bd4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1bd9: mov    rsi,QWORD PTR [rip+0xe33fc0]        # 3b15ba0 <GameCore::Lua::IUnit::lGetOperationParameter(lua_State*)+0xe32fa0>
    0x2ce1be0: lea    rcx,[rip+0x2a0f4b]        # 2f82b32 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x232>
    0x2ce1be7: xor    edx,edx
    0x2ce1be9: xor    r8d,r8d
    0x2ce1bec: mov    rdi,rbx
    0x2ce1bef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1bf4: lea    rdx,[rip+0x2a0f38]        # 2f82b33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x233>
    0x2ce1bfb: mov    rdi,rbx
    0x2ce1bfe: mov    esi,ebp
    0x2ce1c00: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1c05: mov    rsi,QWORD PTR [rip+0xe357dc]        # 3b173e8 <GameCore::Lua::IUnit::lGetParentID(lua_State*)+0xe34678>
    0x2ce1c0c: lea    rcx,[rip+0x299e60]        # 2f7ba73 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x203>
    0x2ce1c13: xor    edx,edx
    0x2ce1c15: xor    r8d,r8d
    0x2ce1c18: mov    rdi,rbx
    0x2ce1c1b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1c20: lea    rdx,[rip+0x299e4d]        # 2f7ba74 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x204>
    0x2ce1c27: mov    rdi,rbx
    0x2ce1c2a: mov    esi,ebp
    0x2ce1c2c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce1c31: mov    rsi,QWORD PTR [rip+0xe2b590]        # 3b0d1c8 <GameCore::Lua::IUnit::lGetChildIDs(lua_State*)+0xe2a3c8>
    0x2ce1c38: lea    rcx,[rip+0x2a0f0a]        # 2f82b49 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x249>
    0x2ce1c3f: xor    edx,edx
    0x2ce1c41: xor    r8d,r8d
    0x2ce1c44: mov    rdi,rbx
    0x2ce1c47: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce1c4c: lea    rdx,[rip+0x2a0ef7]        # 2f82b4a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x24a>
    0x2ce1c53: mov    rdi,rbx
    0x2ce1c56: mov    esi,ebp
    0x2ce1c58: add    rsp,0x8
    0x2ce1c5c: pop    rbx
    0x2ce1c5d: pop    rbp
    0x2ce1c5e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce1050";
}
// XP2 pending 0x2ce2ee0
void GameCore::Lua::IUnit::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce2ee0: jmp    1e1fe00 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce2ee0";
}
// XP2 pending 0x2cb5600
const char * GameCore::Lua::IUnit::GetTypeName() {
    /* XP2 assembly
    0x2cb5600: lea    rax,[rip+0x2bb770]        # 2f70d77 <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x47>
    0x2cb5607: ret
    */
    throw "TODO: reconstruct 0x2cb5600";
}
// XP2 pending 0x2ce1c70
int32 GameCore::Lua::IUnit::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ce1c70: push   rbx
    0x2ce1c71: mov    rbx,rdi
    0x2ce1c74: mov    esi,0x1
    0x2ce1c79: mov    edx,0x1
    0x2ce1c7e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1c83: mov    rdi,rax
    0x2ce1c86: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2ce1c8b: mov    rdi,rbx
    0x2ce1c8e: mov    esi,eax
    0x2ce1c90: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1c95: mov    eax,0x1
    0x2ce1c9a: pop    rbx
    0x2ce1c9b: ret
    */
    throw "TODO: reconstruct 0x2ce1c70";
}
// XP2 pending 0x2ce1ca0
int32 GameCore::Lua::IUnit::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2ce1ca0: push   rbx
    0x2ce1ca1: mov    rbx,rdi
    0x2ce1ca4: mov    esi,0x1
    0x2ce1ca9: mov    edx,0x1
    0x2ce1cae: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1cb3: mov    rdi,rax
    0x2ce1cb6: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2ce1cbb: mov    rdi,rbx
    0x2ce1cbe: mov    esi,eax
    0x2ce1cc0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1cc5: mov    eax,0x1
    0x2ce1cca: pop    rbx
    0x2ce1ccb: ret
    */
    throw "TODO: reconstruct 0x2ce1ca0";
}
// XP2 pending 0x2ce1cd0
int32 GameCore::Lua::IUnit::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2ce1cd0: push   rbx
    0x2ce1cd1: mov    rbx,rdi
    0x2ce1cd4: mov    esi,0x1
    0x2ce1cd9: mov    edx,0x1
    0x2ce1cde: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1ce3: mov    rdi,rax
    0x2ce1ce6: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2ce1ceb: mov    rdi,rbx
    0x2ce1cee: mov    esi,eax
    0x2ce1cf0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1cf5: mov    eax,0x1
    0x2ce1cfa: pop    rbx
    0x2ce1cfb: ret
    */
    throw "TODO: reconstruct 0x2ce1cd0";
}
// XP2 pending 0x2ce1d90
int32 GameCore::Lua::IUnit::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2ce1d90: push   rbx
    0x2ce1d91: mov    rbx,rdi
    0x2ce1d94: mov    esi,0x1
    0x2ce1d99: mov    edx,0x1
    0x2ce1d9e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1da3: mov    rdi,rax
    0x2ce1da6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ce1dab: mov    rdi,rbx
    0x2ce1dae: mov    rsi,rax
    0x2ce1db1: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2ce1db6: mov    eax,0x1
    0x2ce1dbb: pop    rbx
    0x2ce1dbc: ret
    */
    throw "TODO: reconstruct 0x2ce1d90";
}
// XP2 pending 0x2ce1d00
int32 GameCore::Lua::IUnit::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2ce1d00: push   rbx
    0x2ce1d01: mov    rbx,rdi
    0x2ce1d04: mov    esi,0x1
    0x2ce1d09: mov    edx,0x1
    0x2ce1d0e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1d13: mov    rdi,rax
    0x2ce1d16: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2ce1d1b: mov    rdi,rbx
    0x2ce1d1e: mov    esi,eax
    0x2ce1d20: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1d25: mov    eax,0x1
    0x2ce1d2a: pop    rbx
    0x2ce1d2b: ret
    */
    throw "TODO: reconstruct 0x2ce1d00";
}
// XP2 pending 0x2ce1d30
int32 GameCore::Lua::IUnit::lGetTypeHash(lua_State * L) {
    /* XP2 assembly
    0x2ce1d30: push   r15
    0x2ce1d32: push   r14
    0x2ce1d34: push   rbx
    0x2ce1d35: mov    r14,rdi
    0x2ce1d38: mov    esi,0x1
    0x2ce1d3d: mov    edx,0x1
    0x2ce1d42: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1d47: mov    rbx,rax
    0x2ce1d4a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2ce1d4f: mov    r15,rax
    0x2ce1d52: mov    rdi,rbx
    0x2ce1d55: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2ce1d5a: mov    rdi,r15
    0x2ce1d5d: mov    esi,eax
    0x2ce1d5f: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2ce1d64: mov    rdi,rax
    0x2ce1d67: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2ce1d6c: mov    rdi,r14
    0x2ce1d6f: mov    esi,eax
    0x2ce1d71: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1d76: mov    eax,0x1
    0x2ce1d7b: pop    rbx
    0x2ce1d7c: pop    r14
    0x2ce1d7e: pop    r15
    0x2ce1d80: ret
    */
    throw "TODO: reconstruct 0x2ce1d30";
}
// XP2 pending 0x2ce1dc0
int32 GameCore::Lua::IUnit::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2ce1dc0: push   rbx
    0x2ce1dc1: mov    rbx,rdi
    0x2ce1dc4: mov    esi,0x1
    0x2ce1dc9: mov    edx,0x1
    0x2ce1dce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1dd3: mov    rdi,rax
    0x2ce1dd6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ce1ddb: mov    rdi,rbx
    0x2ce1dde: mov    esi,eax
    0x2ce1de0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1de5: mov    eax,0x1
    0x2ce1dea: pop    rbx
    0x2ce1deb: ret
    */
    throw "TODO: reconstruct 0x2ce1dc0";
}
// XP2 pending 0x2ce1df0
int32 GameCore::Lua::IUnit::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x2ce1df0: push   rbx
    0x2ce1df1: mov    rbx,rdi
    0x2ce1df4: mov    esi,0x1
    0x2ce1df9: mov    edx,0x1
    0x2ce1dfe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1e03: mov    rdi,rax
    0x2ce1e06: call   1f7e020 <GameCore::Unit::IInstance::GetOriginalOwner() const@plt>
    0x2ce1e0b: mov    rdi,rbx
    0x2ce1e0e: mov    esi,eax
    0x2ce1e10: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1e15: mov    eax,0x1
    0x2ce1e1a: pop    rbx
    0x2ce1e1b: ret
    */
    throw "TODO: reconstruct 0x2ce1df0";
}
// XP2 pending 0x2ce1e20
int32 GameCore::Lua::IUnit::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1e20: push   rbx
    0x2ce1e21: mov    rbx,rdi
    0x2ce1e24: mov    esi,0x1
    0x2ce1e29: mov    edx,0x1
    0x2ce1e2e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1e33: mov    rdi,rax
    0x2ce1e36: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2ce1e3b: mov    rdi,rbx
    0x2ce1e3e: mov    esi,eax
    0x2ce1e40: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1e45: mov    eax,0x1
    0x2ce1e4a: pop    rbx
    0x2ce1e4b: ret
    */
    throw "TODO: reconstruct 0x2ce1e20";
}
// XP2 pending 0x2ce1e50
int32 GameCore::Lua::IUnit::lChangeDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1e50: push   r14
    0x2ce1e52: push   rbx
    0x2ce1e53: push   rax
    0x2ce1e54: mov    rbx,rdi
    0x2ce1e57: mov    esi,0x1
    0x2ce1e5c: mov    edx,0x1
    0x2ce1e61: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1e66: mov    r14,rax
    0x2ce1e69: mov    esi,0x2
    0x2ce1e6e: mov    rdi,rbx
    0x2ce1e71: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce1e76: mov    rdi,r14
    0x2ce1e79: mov    esi,eax
    0x2ce1e7b: call   1f8ac00 <GameCore::Unit::Instance::ChangeDamage(int)@plt>
    0x2ce1e80: xor    eax,eax
    0x2ce1e82: add    rsp,0x8
    0x2ce1e86: pop    rbx
    0x2ce1e87: pop    r14
    0x2ce1e89: ret
    */
    throw "TODO: reconstruct 0x2ce1e50";
}
// XP2 pending 0x2ce1e90
int32 GameCore::Lua::IUnit::lSetDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1e90: push   r14
    0x2ce1e92: push   rbx
    0x2ce1e93: push   rax
    0x2ce1e94: mov    rbx,rdi
    0x2ce1e97: mov    esi,0x1
    0x2ce1e9c: mov    edx,0x1
    0x2ce1ea1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1ea6: mov    r14,rax
    0x2ce1ea9: mov    esi,0x2
    0x2ce1eae: mov    rdi,rbx
    0x2ce1eb1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce1eb6: mov    rdi,r14
    0x2ce1eb9: mov    esi,eax
    0x2ce1ebb: call   1f4c960 <GameCore::Unit::Instance::SetDamage(int)@plt>
    0x2ce1ec0: xor    eax,eax
    0x2ce1ec2: add    rsp,0x8
    0x2ce1ec6: pop    rbx
    0x2ce1ec7: pop    r14
    0x2ce1ec9: ret
    */
    throw "TODO: reconstruct 0x2ce1e90";
}
// XP2 pending 0x2ce1ed0
int32 GameCore::Lua::IUnit::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1ed0: push   rbx
    0x2ce1ed1: mov    rbx,rdi
    0x2ce1ed4: mov    esi,0x1
    0x2ce1ed9: mov    edx,0x1
    0x2ce1ede: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1ee3: mov    rdi,rax
    0x2ce1ee6: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2ce1eeb: mov    rdi,rbx
    0x2ce1eee: mov    esi,eax
    0x2ce1ef0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1ef5: mov    eax,0x1
    0x2ce1efa: pop    rbx
    0x2ce1efb: ret
    */
    throw "TODO: reconstruct 0x2ce1ed0";
}
// XP2 pending 0x2ce1f00
int32 GameCore::Lua::IUnit::lGetMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce1f00: push   rbx
    0x2ce1f01: mov    rbx,rdi
    0x2ce1f04: mov    esi,0x1
    0x2ce1f09: mov    edx,0x1
    0x2ce1f0e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1f13: mov    rdi,rax
    0x2ce1f16: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2ce1f1b: mov    rdi,rbx
    0x2ce1f1e: mov    esi,eax
    0x2ce1f20: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1f25: mov    eax,0x1
    0x2ce1f2a: pop    rbx
    0x2ce1f2b: ret
    */
    throw "TODO: reconstruct 0x2ce1f00";
}
// XP2 pending 0x2ce1f30
int32 GameCore::Lua::IUnit::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2ce1f30: push   r14
    0x2ce1f32: push   rbx
    0x2ce1f33: push   rax
    0x2ce1f34: mov    rbx,rdi
    0x2ce1f37: mov    esi,0x1
    0x2ce1f3c: mov    edx,0x1
    0x2ce1f41: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1f46: mov    r14,rsp
    0x2ce1f49: mov    rdi,r14
    0x2ce1f4c: mov    rsi,rax
    0x2ce1f4f: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce1f54: mov    rdi,rbx
    0x2ce1f57: mov    rsi,r14
    0x2ce1f5a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce1f5f: mov    eax,0x1
    0x2ce1f64: add    rsp,0x8
    0x2ce1f68: pop    rbx
    0x2ce1f69: pop    r14
    0x2ce1f6b: ret
    */
    throw "TODO: reconstruct 0x2ce1f30";
}
// XP2 pending 0x2ce1f70
int32 GameCore::Lua::IUnit::lGetExtraMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce1f70: push   rbx
    0x2ce1f71: mov    rbx,rdi
    0x2ce1f74: mov    esi,0x1
    0x2ce1f79: mov    edx,0x1
    0x2ce1f7e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1f83: mov    rdi,rax
    0x2ce1f86: call   1f2eec0 <GameCore::Unit::Instance::GetMovementModifiers() const@plt>
    0x2ce1f8b: mov    rdi,rax
    0x2ce1f8e: call   1e47250 <GameCore::Unit::MovementModifiers::GetExtraMoves() const@plt>
    0x2ce1f93: mov    rdi,rbx
    0x2ce1f96: mov    esi,eax
    0x2ce1f98: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1f9d: mov    eax,0x1
    0x2ce1fa2: pop    rbx
    0x2ce1fa3: ret
    */
    throw "TODO: reconstruct 0x2ce1f70";
}
// XP2 pending 0x2ce1fb0
int32 GameCore::Lua::IUnit::lChangeExtraMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce1fb0: push   r14
    0x2ce1fb2: push   rbx
    0x2ce1fb3: push   rax
    0x2ce1fb4: mov    rbx,rdi
    0x2ce1fb7: mov    esi,0x1
    0x2ce1fbc: mov    edx,0x1
    0x2ce1fc1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1fc6: mov    r14,rax
    0x2ce1fc9: mov    esi,0x2
    0x2ce1fce: mov    rdi,rbx
    0x2ce1fd1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce1fd6: mov    ebx,eax
    0x2ce1fd8: mov    rdi,r14
    0x2ce1fdb: call   1f4fdc0 <GameCore::Unit::Instance::EditMovementModifiers()@plt>
    0x2ce1fe0: mov    rdi,rax
    0x2ce1fe3: mov    esi,ebx
    0x2ce1fe5: call   1e41e60 <GameCore::Unit::MovementModifiers::ChangeExtraMoves(int)@plt>
    0x2ce1fea: mov    eax,0x1
    0x2ce1fef: add    rsp,0x8
    0x2ce1ff3: pop    rbx
    0x2ce1ff4: pop    r14
    0x2ce1ff6: ret
    */
    throw "TODO: reconstruct 0x2ce1fb0";
}
// XP2 pending 0x2ce2000
int32 GameCore::Lua::IUnit::lGetMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2000: push   r14
    0x2ce2002: push   rbx
    0x2ce2003: push   rax
    0x2ce2004: mov    rbx,rdi
    0x2ce2007: mov    esi,0x1
    0x2ce200c: mov    edx,0x1
    0x2ce2011: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2016: mov    r14,rsp
    0x2ce2019: mov    rdi,r14
    0x2ce201c: mov    rsi,rax
    0x2ce201f: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2ce2024: mov    rdi,r14
    0x2ce2027: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2ce202c: mov    rdi,rbx
    0x2ce202f: mov    esi,eax
    0x2ce2031: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2036: mov    eax,0x1
    0x2ce203b: add    rsp,0x8
    0x2ce203f: pop    rbx
    0x2ce2040: pop    r14
    0x2ce2042: ret
    */
    throw "TODO: reconstruct 0x2ce2000";
}
// XP2 pending 0x2ce2ef0
int32 GameCore::Lua::IUnit::lChangeMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2ef0: mov    rsi,QWORD PTR [rip+0xe31771]        # 3b14668 <GameCore::Unit::Instance::ChangeMovesRemaining(FixedPointT<8u>)+0xeece78>
    0x2ce2ef7: xor    edx,edx
    0x2ce2ef9: jmp    1f97fc0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<bool, FixedPointT<8u> >(lua_State*, bool (GameCore::Unit::Instance::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2ce2ef0";
}
// XP2 pending 0x2ce20b0
int32 GameCore::Lua::IUnit::lGetExperience(lua_State * L) {
    /* XP2 assembly
    0x2ce20b0: push   rbx
    0x2ce20b1: mov    rbx,rdi
    0x2ce20b4: mov    esi,0x1
    0x2ce20b9: mov    edx,0x1
    0x2ce20be: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce20c3: mov    rdi,rax
    0x2ce20c6: call   1f402a0 <GameCore::Unit::Instance::EditExperience()@plt>
    0x2ce20cb: mov    rdi,rbx
    0x2ce20ce: mov    rsi,rax
    0x2ce20d1: call   1fa1e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::Push(lua_State*, GameCore::Unit::Experience*)@plt>
    0x2ce20d6: mov    eax,0x1
    0x2ce20db: pop    rbx
    0x2ce20dc: ret
    */
    throw "TODO: reconstruct 0x2ce20b0";
}
// XP2 pending 0x2ce2a70
int32 GameCore::Lua::IUnit::lGetGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x2ce2a70: push   rbx
    0x2ce2a71: mov    rbx,rdi
    0x2ce2a74: mov    esi,0x1
    0x2ce2a79: mov    edx,0x1
    0x2ce2a7e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2a83: mov    rdi,rax
    0x2ce2a86: call   1ec10d0 <GameCore::Unit::Instance::EditGreatPerson()@plt>
    0x2ce2a8b: mov    rdi,rbx
    0x2ce2a8e: mov    rsi,rax
    0x2ce2a91: call   1e8f810 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::Push(lua_State*, GameCore::Unit::GreatPerson*)@plt>
    0x2ce2a96: mov    eax,0x1
    0x2ce2a9b: pop    rbx
    0x2ce2a9c: ret
    */
    throw "TODO: reconstruct 0x2ce2a70";
}
// XP2 pending 0x2ce2050
int32 GameCore::Lua::IUnit::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2ce2050: push   rbx
    0x2ce2051: mov    rbx,rdi
    0x2ce2054: mov    esi,0x1
    0x2ce2059: mov    edx,0x1
    0x2ce205e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2063: mov    rcx,QWORD PTR [rax]
    0x2ce2066: mov    rdi,rax
    0x2ce2069: call   QWORD PTR [rcx+0x30]
    0x2ce206c: mov    rdi,rbx
    0x2ce206f: mov    rsi,rax
    0x2ce2072: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce2077: mov    eax,0x1
    0x2ce207c: pop    rbx
    0x2ce207d: ret
    */
    throw "TODO: reconstruct 0x2ce2050";
}
// XP2 pending 0x2ce2080
int32 GameCore::Lua::IUnit::lGetDomain(lua_State * L) {
    /* XP2 assembly
    0x2ce2080: push   rbx
    0x2ce2081: mov    rbx,rdi
    0x2ce2084: mov    esi,0x1
    0x2ce2089: mov    edx,0x1
    0x2ce208e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2093: mov    rdi,rax
    0x2ce2096: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ce209b: mov    rdi,rbx
    0x2ce209e: mov    esi,eax
    0x2ce20a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce20a5: mov    eax,0x1
    0x2ce20aa: pop    rbx
    0x2ce20ab: ret
    */
    throw "TODO: reconstruct 0x2ce2080";
}
// XP2 pending 0x2ce20e0
int32 GameCore::Lua::IUnit::lSetFortifyTurns(lua_State * L) {
    /* XP2 assembly
    0x2ce20e0: push   r14
    0x2ce20e2: push   rbx
    0x2ce20e3: push   rax
    0x2ce20e4: mov    rbx,rdi
    0x2ce20e7: mov    esi,0x1
    0x2ce20ec: mov    edx,0x1
    0x2ce20f1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce20f6: mov    r14,rax
    0x2ce20f9: mov    esi,0x2
    0x2ce20fe: mov    rdi,rbx
    0x2ce2101: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce2106: mov    rdi,r14
    0x2ce2109: mov    esi,eax
    0x2ce210b: call   1e93610 <GameCore::Unit::Instance::SetFortifyTurns(int)@plt>
    0x2ce2110: xor    eax,eax
    0x2ce2112: add    rsp,0x8
    0x2ce2116: pop    rbx
    0x2ce2117: pop    r14
    0x2ce2119: ret
    */
    throw "TODO: reconstruct 0x2ce20e0";
}
// XP2 pending 0x2ce2120
int32 GameCore::Lua::IUnit::lGetFortifyTurns(lua_State * L) {
    /* XP2 assembly
    0x2ce2120: push   rbx
    0x2ce2121: mov    rbx,rdi
    0x2ce2124: mov    esi,0x1
    0x2ce2129: mov    edx,0x1
    0x2ce212e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2133: mov    rdi,rax
    0x2ce2136: call   1f58db0 <GameCore::Unit::Instance::GetFortifyTurns() const@plt>
    0x2ce213b: mov    rdi,rbx
    0x2ce213e: mov    esi,eax
    0x2ce2140: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2145: mov    eax,0x1
    0x2ce214a: pop    rbx
    0x2ce214b: ret
    */
    throw "TODO: reconstruct 0x2ce2120";
}
// XP2 pending 0x2ce2150
int32 GameCore::Lua::IUnit::lGetUpgradeCost(lua_State * L) {
    /* XP2 assembly
    0x2ce2150: push   r14
    0x2ce2152: push   rbx
    0x2ce2153: push   rax
    0x2ce2154: mov    rbx,rdi
    0x2ce2157: mov    esi,0x1
    0x2ce215c: mov    edx,0x1
    0x2ce2161: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2166: mov    r14,rax
    0x2ce2169: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x2ce216e: mov    rdi,rax
    0x2ce2171: mov    rsi,r14
    0x2ce2174: call   1ea9580 <GameCore::Unit::Upgrade::Manager::GetUpgradeCost(GameCore::Unit::Instance const*) const@plt>
    0x2ce2179: mov    rdi,rbx
    0x2ce217c: mov    esi,eax
    0x2ce217e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2183: mov    eax,0x1
    0x2ce2188: add    rsp,0x8
    0x2ce218c: pop    rbx
    0x2ce218d: pop    r14
    0x2ce218f: ret
    */
    throw "TODO: reconstruct 0x2ce2150";
}
// XP2 pending 0x2ce2190
int32 GameCore::Lua::IUnit::lIsGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x2ce2190: push   rbx
    0x2ce2191: mov    rbx,rdi
    0x2ce2194: mov    esi,0x1
    0x2ce2199: mov    edx,0x1
    0x2ce219e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce21a3: mov    rdi,rax
    0x2ce21a6: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2ce21ab: movzx  esi,al
    0x2ce21ae: mov    rdi,rbx
    0x2ce21b1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce21b6: mov    eax,0x1
    0x2ce21bb: pop    rbx
    0x2ce21bc: ret
    */
    throw "TODO: reconstruct 0x2ce2190";
}
// XP2 pending 0x2ce21c0
int32 GameCore::Lua::IUnit::lIsDelayedDeath(lua_State * L) {
    /* XP2 assembly
    0x2ce21c0: push   rbx
    0x2ce21c1: mov    rbx,rdi
    0x2ce21c4: mov    esi,0x1
    0x2ce21c9: mov    edx,0x1
    0x2ce21ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce21d3: mov    rdi,rax
    0x2ce21d6: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2ce21db: movzx  esi,al
    0x2ce21de: mov    rdi,rbx
    0x2ce21e1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce21e6: mov    eax,0x1
    0x2ce21eb: pop    rbx
    0x2ce21ec: ret
    */
    throw "TODO: reconstruct 0x2ce21c0";
}
// XP2 pending 0x2ce21f0
int32 GameCore::Lua::IUnit::lIsDead(lua_State * L) {
    /* XP2 assembly
    0x2ce21f0: push   rbx
    0x2ce21f1: mov    rbx,rdi
    0x2ce21f4: mov    esi,0x1
    0x2ce21f9: mov    edx,0x1
    0x2ce21fe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2203: mov    rdi,rax
    0x2ce2206: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2ce220b: movzx  esi,al
    0x2ce220e: mov    rdi,rbx
    0x2ce2211: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2216: mov    eax,0x1
    0x2ce221b: pop    rbx
    0x2ce221c: ret
    */
    throw "TODO: reconstruct 0x2ce21f0";
}
// XP2 pending 0x2ce2220
int32 GameCore::Lua::IUnit::lIsReadyToAutomate(lua_State * L) {
    /* XP2 assembly
    0x2ce2220: push   rbx
    0x2ce2221: mov    rbx,rdi
    0x2ce2224: mov    esi,0x1
    0x2ce2229: mov    edx,0x1
    0x2ce222e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2233: mov    rdi,rax
    0x2ce2236: call   1f98dd0 <GameCore::Unit::Instance::IsReadyToAutomate() const@plt>
    0x2ce223b: movzx  esi,al
    0x2ce223e: mov    rdi,rbx
    0x2ce2241: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2246: mov    eax,0x1
    0x2ce224b: pop    rbx
    0x2ce224c: ret
    */
    throw "TODO: reconstruct 0x2ce2220";
}
// XP2 pending 0x2ce2250
int32 GameCore::Lua::IUnit::lIsReadyToSelect(lua_State * L) {
    /* XP2 assembly
    0x2ce2250: push   rbx
    0x2ce2251: mov    rbx,rdi
    0x2ce2254: mov    esi,0x1
    0x2ce2259: mov    edx,0x1
    0x2ce225e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2263: mov    rdi,rax
    0x2ce2266: call   1f6aeb0 <GameCore::Unit::Instance::IsReadyToSelect() const@plt>
    0x2ce226b: movzx  esi,al
    0x2ce226e: mov    rdi,rbx
    0x2ce2271: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2276: mov    eax,0x1
    0x2ce227b: pop    rbx
    0x2ce227c: ret
    */
    throw "TODO: reconstruct 0x2ce2250";
}
// XP2 pending 0x2ce2280
int32 GameCore::Lua::IUnit::lIsReadyToMove(lua_State * L) {
    /* XP2 assembly
    0x2ce2280: push   rbx
    0x2ce2281: mov    rbx,rdi
    0x2ce2284: mov    esi,0x1
    0x2ce2289: mov    edx,0x1
    0x2ce228e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2293: mov    rdi,rax
    0x2ce2296: call   1e356f0 <GameCore::Unit::Instance::IsReadyToMove() const@plt>
    0x2ce229b: movzx  esi,al
    0x2ce229e: mov    rdi,rbx
    0x2ce22a1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce22a6: mov    eax,0x1
    0x2ce22ab: pop    rbx
    0x2ce22ac: ret
    */
    throw "TODO: reconstruct 0x2ce2280";
}
// XP2 pending 0x2ce22b0
int32 GameCore::Lua::IUnit::lIsEmbarked(lua_State * L) {
    /* XP2 assembly
    0x2ce22b0: push   rbx
    0x2ce22b1: mov    rbx,rdi
    0x2ce22b4: mov    esi,0x1
    0x2ce22b9: mov    edx,0x1
    0x2ce22be: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce22c3: mov    rdi,rax
    0x2ce22c6: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2ce22cb: movzx  esi,al
    0x2ce22ce: mov    rdi,rbx
    0x2ce22d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce22d6: mov    eax,0x1
    0x2ce22db: pop    rbx
    0x2ce22dc: ret
    */
    throw "TODO: reconstruct 0x2ce22b0";
}
// XP2 pending 0x2ce22e0
int32 GameCore::Lua::IUnit::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x2ce22e0: push   rbx
    0x2ce22e1: mov    rbx,rdi
    0x2ce22e4: mov    esi,0x1
    0x2ce22e9: mov    edx,0x1
    0x2ce22ee: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce22f3: mov    rdi,rax
    0x2ce22f6: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2ce22fb: movzx  esi,al
    0x2ce22fe: mov    rdi,rbx
    0x2ce2301: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2306: mov    eax,0x1
    0x2ce230b: pop    rbx
    0x2ce230c: ret
    */
    throw "TODO: reconstruct 0x2ce22e0";
}
// XP2 pending 0x2ce2310
int32 GameCore::Lua::IUnit::lHasPendingOperations(lua_State * L) {
    /* XP2 assembly
    0x2ce2310: push   rbx
    0x2ce2311: mov    rbx,rdi
    0x2ce2314: mov    esi,0x1
    0x2ce2319: mov    edx,0x1
    0x2ce231e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2323: mov    rdi,rax
    0x2ce2326: call   1f66b90 <GameCore::Unit::Instance::HasPendingOperations() const@plt>
    0x2ce232b: movzx  esi,al
    0x2ce232e: mov    rdi,rbx
    0x2ce2331: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2336: mov    eax,0x1
    0x2ce233b: pop    rbx
    0x2ce233c: ret
    */
    throw "TODO: reconstruct 0x2ce2310";
}
// XP2 pending 0x2ce2340
int32 GameCore::Lua::IUnit::lHasMovedIntoZOC(lua_State * L) {
    /* XP2 assembly
    0x2ce2340: push   rbx
    0x2ce2341: mov    rbx,rdi
    0x2ce2344: mov    esi,0x1
    0x2ce2349: mov    edx,0x1
    0x2ce234e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2353: mov    rdi,rax
    0x2ce2356: call   1f4d760 <GameCore::Unit::Instance::HasMovedIntoZOC() const@plt>
    0x2ce235b: movzx  esi,al
    0x2ce235e: mov    rdi,rbx
    0x2ce2361: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2366: mov    eax,0x1
    0x2ce236b: pop    rbx
    0x2ce236c: ret
    */
    throw "TODO: reconstruct 0x2ce2340";
}
// XP2 pending 0x2ce2370
int32 GameCore::Lua::IUnit::lHasHiddenVisibility(lua_State * L) {
    /* XP2 assembly
    0x2ce2370: push   rbx
    0x2ce2371: mov    rbx,rdi
    0x2ce2374: mov    esi,0x1
    0x2ce2379: mov    edx,0x1
    0x2ce237e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2383: mov    rdi,rax
    0x2ce2386: call   1e764f0 <GameCore::Unit::Instance::HasHiddenVisibility() const@plt>
    0x2ce238b: movzx  esi,al
    0x2ce238e: mov    rdi,rbx
    0x2ce2391: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2396: mov    eax,0x1
    0x2ce239b: pop    rbx
    0x2ce239c: ret
    */
    throw "TODO: reconstruct 0x2ce2370";
}
// XP2 pending 0x2ce23a0
int32 GameCore::Lua::IUnit::lIgnoresZOC(lua_State * L) {
    /* XP2 assembly
    0x2ce23a0: push   rbx
    0x2ce23a1: mov    rbx,rdi
    0x2ce23a4: mov    esi,0x1
    0x2ce23a9: mov    edx,0x1
    0x2ce23ae: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce23b3: mov    rdi,rax
    0x2ce23b6: call   1eeee90 <GameCore::Unit::Instance::IgnoresZOC() const@plt>
    0x2ce23bb: movzx  esi,al
    0x2ce23be: mov    rdi,rbx
    0x2ce23c1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce23c6: mov    eax,0x1
    0x2ce23cb: pop    rbx
    0x2ce23cc: ret
    */
    throw "TODO: reconstruct 0x2ce23a0";
}
// XP2 pending 0x2ce23d0
int32 GameCore::Lua::IUnit::lGetCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce23d0: push   r14
    0x2ce23d2: push   rbx
    0x2ce23d3: push   rax
    0x2ce23d4: mov    rbx,rdi
    0x2ce23d7: mov    esi,0x1
    0x2ce23dc: mov    edx,0x1
    0x2ce23e1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce23e6: mov    r14,rax
    0x2ce23e9: mov    rdi,rbx
    0x2ce23ec: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce23f1: cmp    eax,0x2
    0x2ce23f4: jl     2ce2408
    0x2ce23f6: mov    esi,0x2
    0x2ce23fb: mov    rdi,rbx
    0x2ce23fe: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ce2403: movzx  esi,al
    0x2ce2406: jmp    2ce240a
    0x2ce2408: xor    esi,esi
    0x2ce240a: mov    rdi,r14
    0x2ce240d: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2ce2412: mov    rdi,rbx
    0x2ce2415: mov    esi,eax
    0x2ce2417: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce241c: mov    eax,0x1
    0x2ce2421: add    rsp,0x8
    0x2ce2425: pop    rbx
    0x2ce2426: pop    r14
    0x2ce2428: ret
    */
    throw "TODO: reconstruct 0x2ce23d0";
}
// XP2 pending 0x2ce2430
int32 GameCore::Lua::IUnit::lGetRangedCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce2430: push   rbx
    0x2ce2431: mov    rbx,rdi
    0x2ce2434: mov    esi,0x1
    0x2ce2439: mov    edx,0x1
    0x2ce243e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2443: mov    rdi,rax
    0x2ce2446: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2ce244b: mov    rdi,rbx
    0x2ce244e: mov    esi,eax
    0x2ce2450: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2455: mov    eax,0x1
    0x2ce245a: pop    rbx
    0x2ce245b: ret
    */
    throw "TODO: reconstruct 0x2ce2430";
}
// XP2 pending 0x2ce2460
int32 GameCore::Lua::IUnit::lGetBombardCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce2460: push   rbx
    0x2ce2461: mov    rbx,rdi
    0x2ce2464: mov    esi,0x1
    0x2ce2469: mov    edx,0x1
    0x2ce246e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2473: mov    rdi,rax
    0x2ce2476: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2ce247b: mov    rdi,rbx
    0x2ce247e: mov    esi,eax
    0x2ce2480: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2485: mov    eax,0x1
    0x2ce248a: pop    rbx
    0x2ce248b: ret
    */
    throw "TODO: reconstruct 0x2ce2460";
}
// XP2 pending 0x2ce2490
int32 GameCore::Lua::IUnit::lGetAntiAirCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce2490: push   rbx
    0x2ce2491: mov    rbx,rdi
    0x2ce2494: mov    esi,0x1
    0x2ce2499: mov    edx,0x1
    0x2ce249e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce24a3: mov    rdi,rax
    0x2ce24a6: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2ce24ab: mov    rdi,rbx
    0x2ce24ae: mov    esi,eax
    0x2ce24b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce24b5: mov    eax,0x1
    0x2ce24ba: pop    rbx
    0x2ce24bb: ret
    */
    throw "TODO: reconstruct 0x2ce2490";
}
// XP2 pending 0x2ce24c0
int32 GameCore::Lua::IUnit::lGetRange(lua_State * L) {
    /* XP2 assembly
    0x2ce24c0: push   rbx
    0x2ce24c1: mov    rbx,rdi
    0x2ce24c4: mov    esi,0x1
    0x2ce24c9: mov    edx,0x1
    0x2ce24ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce24d3: mov    rdi,rax
    0x2ce24d6: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2ce24db: mov    rdi,rbx
    0x2ce24de: mov    esi,eax
    0x2ce24e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce24e5: mov    eax,0x1
    0x2ce24ea: pop    rbx
    0x2ce24eb: ret
    */
    throw "TODO: reconstruct 0x2ce24c0";
}
// XP2 pending 0x2ce24f0
int32 GameCore::Lua::IUnit::lGetMovementMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce24f0: push   r14
    0x2ce24f2: push   rbx
    0x2ce24f3: push   rax
    0x2ce24f4: mov    rbx,rdi
    0x2ce24f7: mov    esi,0x1
    0x2ce24fc: mov    edx,0x1
    0x2ce2501: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2506: mov    r14,rsp
    0x2ce2509: mov    rdi,r14
    0x2ce250c: mov    rsi,rax
    0x2ce250f: call   1fb8c98 <GameCore::Unit::Instance::GetMovementMovesRemaining() const@plt>
    0x2ce2514: mov    rdi,r14
    0x2ce2517: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce251c: cvtss2sd xmm0,xmm0
    0x2ce2520: mov    rdi,rbx
    0x2ce2523: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce2528: mov    eax,0x1
    0x2ce252d: add    rsp,0x8
    0x2ce2531: pop    rbx
    0x2ce2532: pop    r14
    0x2ce2534: ret
    */
    throw "TODO: reconstruct 0x2ce24f0";
}
// XP2 pending 0x2ce2540
int32 GameCore::Lua::IUnit::lGetFormationMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2540: push   r14
    0x2ce2542: push   rbx
    0x2ce2543: push   rax
    0x2ce2544: mov    rbx,rdi
    0x2ce2547: mov    esi,0x1
    0x2ce254c: mov    edx,0x1
    0x2ce2551: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2556: mov    r14,rsp
    0x2ce2559: mov    rdi,r14
    0x2ce255c: mov    rsi,rax
    0x2ce255f: call   1f462c0 <GameCore::Unit::Instance::GetFormationMovesRemaining() const@plt>
    0x2ce2564: mov    rdi,r14
    0x2ce2567: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce256c: cvtss2sd xmm0,xmm0
    0x2ce2570: mov    rdi,rbx
    0x2ce2573: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce2578: mov    eax,0x1
    0x2ce257d: add    rsp,0x8
    0x2ce2581: pop    rbx
    0x2ce2582: pop    r14
    0x2ce2584: ret
    */
    throw "TODO: reconstruct 0x2ce2540";
}
// XP2 pending 0x2ce2590
int32 GameCore::Lua::IUnit::lGetAttacksRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2590: push   rbx
    0x2ce2591: mov    rbx,rdi
    0x2ce2594: mov    esi,0x1
    0x2ce2599: mov    edx,0x1
    0x2ce259e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce25a3: mov    rdi,rax
    0x2ce25a6: call   1f6f0b0 <GameCore::Unit::Instance::GetAttacksRemaining() const@plt>
    0x2ce25ab: mov    rdi,rbx
    0x2ce25ae: mov    esi,eax
    0x2ce25b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce25b5: mov    eax,0x1
    0x2ce25ba: pop    rbx
    0x2ce25bb: ret
    */
    throw "TODO: reconstruct 0x2ce2590";
}
// XP2 pending 0x2ce25c0
int32 GameCore::Lua::IUnit::lGetFormationMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce25c0: push   rbx
    0x2ce25c1: mov    rbx,rdi
    0x2ce25c4: mov    esi,0x1
    0x2ce25c9: mov    edx,0x1
    0x2ce25ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce25d3: mov    rdi,rax
    0x2ce25d6: call   1eec360 <GameCore::Unit::Instance::GetFormationMaxMoves() const@plt>
    0x2ce25db: mov    rdi,rbx
    0x2ce25de: mov    esi,eax
    0x2ce25e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce25e5: mov    eax,0x1
    0x2ce25ea: pop    rbx
    0x2ce25eb: ret
    */
    throw "TODO: reconstruct 0x2ce25c0";
}
// XP2 pending 0x2ce25f0
int32 GameCore::Lua::IUnit::lGetBuildCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce25f0: push   rbx
    0x2ce25f1: mov    rbx,rdi
    0x2ce25f4: mov    esi,0x1
    0x2ce25f9: mov    edx,0x1
    0x2ce25fe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2603: mov    rdi,rax
    0x2ce2606: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2ce260b: mov    rdi,rbx
    0x2ce260e: mov    esi,eax
    0x2ce2610: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2615: mov    eax,0x1
    0x2ce261a: pop    rbx
    0x2ce261b: ret
    */
    throw "TODO: reconstruct 0x2ce25f0";
}
// XP2 pending 0x2ce2620
int32 GameCore::Lua::IUnit::lGetDisasterCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2620: push   rbx
    0x2ce2621: mov    rbx,rdi
    0x2ce2624: mov    esi,0x1
    0x2ce2629: mov    edx,0x1
    0x2ce262e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2633: mov    rdi,rax
    0x2ce2636: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x2ce263b: mov    rdi,rbx
    0x2ce263e: mov    esi,eax
    0x2ce2640: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2645: mov    eax,0x1
    0x2ce264a: pop    rbx
    0x2ce264b: ret
    */
    throw "TODO: reconstruct 0x2ce2620";
}
// XP2 pending 0x2ce2650
int32 GameCore::Lua::IUnit::lGetParkCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2650: push   rbx
    0x2ce2651: mov    rbx,rdi
    0x2ce2654: mov    esi,0x1
    0x2ce2659: mov    edx,0x1
    0x2ce265e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2663: mov    rdi,rax
    0x2ce2666: call   1fb4090 <GameCore::Unit::Instance::GetParkCharges() const@plt>
    0x2ce266b: mov    rdi,rbx
    0x2ce266e: mov    esi,eax
    0x2ce2670: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2675: mov    eax,0x1
    0x2ce267a: pop    rbx
    0x2ce267b: ret
    */
    throw "TODO: reconstruct 0x2ce2650";
}
// XP2 pending 0x2ce2680
int32 GameCore::Lua::IUnit::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2680: push   rbx
    0x2ce2681: mov    rbx,rdi
    0x2ce2684: mov    esi,0x1
    0x2ce2689: mov    edx,0x1
    0x2ce268e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2693: mov    rdi,rax
    0x2ce2696: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x2ce269b: mov    rdi,rbx
    0x2ce269e: mov    esi,eax
    0x2ce26a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce26a5: mov    eax,0x1
    0x2ce26aa: pop    rbx
    0x2ce26ab: ret
    */
    throw "TODO: reconstruct 0x2ce2680";
}
// XP2 pending 0x2ce2f00
int32 GameCore::Lua::IUnit::lSetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2f00: mov    rsi,QWORD PTR [rip+0xe2b2c1]        # 3b0e1c8 <GameCore::Unit::Instance::SetActionCharges(int)+0x14b3008>
    0x2ce2f07: xor    edx,edx
    0x2ce2f09: jmp    1f36c30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Instance::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce2f00";
}
// XP2 pending 0x2ce2f10
int32 GameCore::Lua::IUnit::lChangeActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2f10: mov    rsi,QWORD PTR [rip+0xe2dec1]        # 3b10dd8 <GameCore::Unit::Instance::ChangeActionCharges(int)+0xee81d8>
    0x2ce2f17: xor    edx,edx
    0x2ce2f19: jmp    1f36c30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Instance::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ce2f10";
}
// XP2 pending 0x2ce2f20
int32 GameCore::Lua::IUnit::lIsHero(lua_State * L) {
    /* XP2 assembly
    0x2ce2f20: mov    rsi,QWORD PTR [rip+0xe31149]        # 3b14070 <GameCore::Unit::Instance::IsHero() const+0x14b9140>
    0x2ce2f27: xor    edx,edx
    0x2ce2f29: jmp    1f1ecf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce2f20";
}
// XP2 pending 0x2ce26b0
int32 GameCore::Lua::IUnit::lGetHeroClassType(lua_State * L) {
    /* XP2 assembly
    0x2ce26b0: push   rbx
    0x2ce26b1: mov    rbx,rdi
    0x2ce26b4: mov    esi,0x1
    0x2ce26b9: mov    edx,0x1
    0x2ce26be: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce26c3: mov    rdi,rax
    0x2ce26c6: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2ce26cb: mov    rdi,rax
    0x2ce26ce: call   1ec0f50 <GameCore::Unit::Hero::GetClass() const@plt>
    0x2ce26d3: mov    rdi,rbx
    0x2ce26d6: mov    esi,eax
    0x2ce26d8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce26dd: mov    eax,0x1
    0x2ce26e2: pop    rbx
    0x2ce26e3: ret
    */
    throw "TODO: reconstruct 0x2ce26b0";
}
// XP2 pending 0x2ce26f0
int32 GameCore::Lua::IUnit::lGetMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x2ce26f0: push   rbx
    0x2ce26f1: mov    rbx,rdi
    0x2ce26f4: mov    esi,0x1
    0x2ce26f9: mov    edx,0x1
    0x2ce26fe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2703: mov    rdi,rax
    0x2ce2706: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x2ce270b: mov    rdi,rbx
    0x2ce270e: mov    esi,eax
    0x2ce2710: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2715: mov    eax,0x1
    0x2ce271a: pop    rbx
    0x2ce271b: ret
    */
    throw "TODO: reconstruct 0x2ce26f0";
}
// XP2 pending 0x2ce2720
int32 GameCore::Lua::IUnit::lSetMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x2ce2720: push   r14
    0x2ce2722: push   rbx
    0x2ce2723: push   rax
    0x2ce2724: mov    rbx,rdi
    0x2ce2727: mov    esi,0x1
    0x2ce272c: mov    edx,0x1
    0x2ce2731: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2736: mov    r14,rax
    0x2ce2739: mov    esi,0x2
    0x2ce273e: mov    rdi,rbx
    0x2ce2741: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce2746: mov    rdi,r14
    0x2ce2749: mov    esi,eax
    0x2ce274b: call   1ea1dc0 <GameCore::Unit::Instance::SetMilitaryFormation(GameCore::MilitaryFormationTypes)@plt>
    0x2ce2750: xor    eax,eax
    0x2ce2752: add    rsp,0x8
    0x2ce2756: pop    rbx
    0x2ce2757: pop    r14
    0x2ce2759: ret
    */
    throw "TODO: reconstruct 0x2ce2720";
}
// XP2 pending 0x2ce2760
int32 GameCore::Lua::IUnit::lGetFormationClass(lua_State * L) {
    /* XP2 assembly
    0x2ce2760: push   rbx
    0x2ce2761: mov    rbx,rdi
    0x2ce2764: mov    esi,0x1
    0x2ce2769: mov    edx,0x1
    0x2ce276e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2773: mov    rdi,rax
    0x2ce2776: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2ce277b: mov    rdi,rbx
    0x2ce277e: mov    esi,eax
    0x2ce2780: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2785: mov    eax,0x1
    0x2ce278a: pop    rbx
    0x2ce278b: ret
    */
    throw "TODO: reconstruct 0x2ce2760";
}
// XP2 pending 0x2ce2790
int32 GameCore::Lua::IUnit::lGetFormationUnitCount(lua_State * L) {
    /* XP2 assembly
    0x2ce2790: push   rbx
    0x2ce2791: mov    rbx,rdi
    0x2ce2794: mov    esi,0x1
    0x2ce2799: mov    edx,0x1
    0x2ce279e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce27a3: mov    rdi,rax
    0x2ce27a6: call   1e0af60 <GameCore::Unit::Instance::GetFormationUnitCount() const@plt>
    0x2ce27ab: mov    rdi,rbx
    0x2ce27ae: mov    esi,eax
    0x2ce27b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce27b5: mov    eax,0x1
    0x2ce27ba: pop    rbx
    0x2ce27bb: ret
    */
    throw "TODO: reconstruct 0x2ce2790";
}
// XP2 pending 0x2ce27c0
int32 GameCore::Lua::IUnit::lGetFormationID(lua_State * L) {
    /* XP2 assembly
    0x2ce27c0: push   rbx
    0x2ce27c1: mov    rbx,rdi
    0x2ce27c4: mov    esi,0x1
    0x2ce27c9: mov    edx,0x1
    0x2ce27ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce27d3: mov    rdi,rax
    0x2ce27d6: call   1e077e0 <GameCore::Unit::Instance::GetFormationID() const@plt>
    0x2ce27db: mov    rdi,rbx
    0x2ce27de: mov    esi,eax
    0x2ce27e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce27e5: mov    eax,0x1
    0x2ce27ea: pop    rbx
    0x2ce27eb: ret
    */
    throw "TODO: reconstruct 0x2ce27c0";
}
// XP2 pending 0x2ce27f0
int32 GameCore::Lua::IUnit::lGetFormationUnits(lua_State * L) {
    /* XP2 assembly
    0x2ce27f0: push   rbp
    0x2ce27f1: push   r15
    0x2ce27f3: push   r14
    0x2ce27f5: push   r13
    0x2ce27f7: push   r12
    0x2ce27f9: push   rbx
    0x2ce27fa: sub    rsp,0x18
    0x2ce27fe: mov    r14,rdi
    0x2ce2801: mov    r13d,0x1
    0x2ce2807: mov    esi,0x1
    0x2ce280c: mov    edx,0x1
    0x2ce2811: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2816: mov    rdi,rax
    0x2ce2819: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2ce281e: mov    rbx,rax
    0x2ce2821: test   rbx,rbx
    0x2ce2824: je     2ce28f1
    0x2ce282a: mov    rdi,rbx
    0x2ce282d: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce2832: mov    rdi,rax
    0x2ce2835: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x2ce283a: xor    edx,edx
    0x2ce283c: mov    rdi,r14
    0x2ce283f: mov    esi,eax
    0x2ce2841: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2846: mov    QWORD PTR [rsp],rbx
    0x2ce284a: mov    rdi,rbx
    0x2ce284d: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce2852: mov    rbp,rax
    0x2ce2855: mov    rdi,rbp
    0x2ce2858: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x2ce285d: mov    rbx,rax
    0x2ce2860: mov    rdi,rbp
    0x2ce2863: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x2ce2868: mov    r12,rax
    0x2ce286b: cmp    rbx,r12
    0x2ce286e: je     2ce28f4
    0x2ce2874: mov    QWORD PTR [rsp+0x8],r14
    0x2ce2879: mov    r15d,0x1
    0x2ce287f: lea    r13,[rsp+0x10]
    0x2ce2884: mov    rbp,QWORD PTR [rsp]
    0x2ce2888: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ce2890: mov    r14d,DWORD PTR [rbx]
    0x2ce2893: mov    rdi,rbp
    0x2ce2896: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2ce289b: mov    rdi,r13
    0x2ce289e: mov    esi,eax
    0x2ce28a0: mov    edx,r14d
    0x2ce28a3: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce28a8: mov    rdi,r13
    0x2ce28ab: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2ce28b0: test   rax,rax
    0x2ce28b3: je     2ce28e0
    0x2ce28b5: mov    rbp,QWORD PTR [rsp+0x8]
    0x2ce28ba: mov    rdi,rbp
    0x2ce28bd: mov    rsi,rax
    0x2ce28c0: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce28c5: lea    r14d,[r15+0x1]
    0x2ce28c9: mov    esi,0xfffffffe
    0x2ce28ce: mov    rdi,rbp
    0x2ce28d1: mov    rbp,QWORD PTR [rsp]
    0x2ce28d5: mov    edx,r15d
    0x2ce28d8: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce28dd: mov    r15d,r14d
    0x2ce28e0: add    rbx,0x4
    0x2ce28e4: cmp    r12,rbx
    0x2ce28e7: jne    2ce2890
    0x2ce28e9: mov    r13d,0x1
    0x2ce28ef: jmp    2ce28f4
    0x2ce28f1: xor    r13d,r13d
    0x2ce28f4: mov    eax,r13d
    0x2ce28f7: add    rsp,0x18
    0x2ce28fb: pop    rbx
    0x2ce28fc: pop    r12
    0x2ce28fe: pop    r13
    0x2ce2900: pop    r14
    0x2ce2902: pop    r15
    0x2ce2904: pop    rbp
    0x2ce2905: ret
    */
    throw "TODO: reconstruct 0x2ce27f0";
}
// XP2 pending 0x2ce2910
int32 GameCore::Lua::IUnit::lGetFormationUnitIDs(lua_State * L) {
    /* XP2 assembly
    0x2ce2910: push   rbp
    0x2ce2911: push   r15
    0x2ce2913: push   r14
    0x2ce2915: push   r13
    0x2ce2917: push   r12
    0x2ce2919: push   rbx
    0x2ce291a: sub    rsp,0x18
    0x2ce291e: mov    r12,rdi
    0x2ce2921: mov    r15d,0x1
    0x2ce2927: mov    esi,0x1
    0x2ce292c: mov    edx,0x1
    0x2ce2931: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2936: mov    rdi,rax
    0x2ce2939: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2ce293e: mov    rbx,rax
    0x2ce2941: test   rbx,rbx
    0x2ce2944: je     2ce29f3
    0x2ce294a: mov    rdi,rbx
    0x2ce294d: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce2952: mov    rdi,rax
    0x2ce2955: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x2ce295a: xor    edx,edx
    0x2ce295c: mov    rdi,r12
    0x2ce295f: mov    esi,eax
    0x2ce2961: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2966: mov    rdi,rbx
    0x2ce2969: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce296e: mov    r14,rax
    0x2ce2971: mov    rdi,r14
    0x2ce2974: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x2ce2979: mov    rbp,rax
    0x2ce297c: mov    rdi,r14
    0x2ce297f: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x2ce2984: mov    r13,rax
    0x2ce2987: cmp    rbp,r13
    0x2ce298a: je     2ce29f6
    0x2ce298c: mov    r14d,0x1
    0x2ce2992: mov    QWORD PTR [rsp+0x8],rbx
    0x2ce2997: nop    WORD PTR [rax+rax*1+0x0]
    0x2ce29a0: mov    r15d,DWORD PTR [rbp+0x0]
    0x2ce29a4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ce29a9: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2ce29ae: lea    rbx,[rsp+0x10]
    0x2ce29b3: mov    rdi,rbx
    0x2ce29b6: mov    esi,eax
    0x2ce29b8: mov    edx,r15d
    0x2ce29bb: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce29c0: mov    rdi,r12
    0x2ce29c3: mov    rsi,rbx
    0x2ce29c6: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce29cb: lea    ebx,[r14+0x1]
    0x2ce29cf: mov    esi,0xfffffffe
    0x2ce29d4: mov    rdi,r12
    0x2ce29d7: mov    edx,r14d
    0x2ce29da: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce29df: add    rbp,0x4
    0x2ce29e3: mov    r14d,ebx
    0x2ce29e6: cmp    r13,rbp
    0x2ce29e9: jne    2ce29a0
    0x2ce29eb: mov    r15d,0x1
    0x2ce29f1: jmp    2ce29f6
    0x2ce29f3: xor    r15d,r15d
    0x2ce29f6: mov    eax,r15d
    0x2ce29f9: add    rsp,0x18
    0x2ce29fd: pop    rbx
    0x2ce29fe: pop    r12
    0x2ce2a00: pop    r13
    0x2ce2a02: pop    r14
    0x2ce2a04: pop    r15
    0x2ce2a06: pop    rbp
    0x2ce2a07: ret
    */
    throw "TODO: reconstruct 0x2ce2910";
}
// XP2 pending 0x2ce2a10
int32 GameCore::Lua::IUnit::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2ce2a10: push   rbx
    0x2ce2a11: mov    rbx,rdi
    0x2ce2a14: mov    esi,0x1
    0x2ce2a19: mov    edx,0x1
    0x2ce2a1e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2a23: mov    rdi,rax
    0x2ce2a26: call   1fa0230 <GameCore::Unit::Instance::EditReligion()@plt>
    0x2ce2a2b: mov    rdi,rbx
    0x2ce2a2e: mov    rsi,rax
    0x2ce2a31: call   1f35a70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::Push(lua_State*, GameCore::Unit::Religion*)@plt>
    0x2ce2a36: mov    eax,0x1
    0x2ce2a3b: pop    rbx
    0x2ce2a3c: ret
    */
    throw "TODO: reconstruct 0x2ce2a10";
}
// XP2 pending 0x2ce2a40
int32 GameCore::Lua::IUnit::lGetAbility(lua_State * L) {
    /* XP2 assembly
    0x2ce2a40: push   rbx
    0x2ce2a41: mov    rbx,rdi
    0x2ce2a44: mov    esi,0x1
    0x2ce2a49: mov    edx,0x1
    0x2ce2a4e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2a53: mov    rdi,rbx
    0x2ce2a56: mov    rsi,rax
    0x2ce2a59: call   1fb0df0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce2a5e: mov    eax,0x1
    0x2ce2a63: pop    rbx
    0x2ce2a64: ret
    */
    throw "TODO: reconstruct 0x2ce2a40";
}
// XP2 pending 0x2ce2aa0
int32 GameCore::Lua::IUnit::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ce2aa0: push   rbx
    0x2ce2aa1: mov    rbx,rdi
    0x2ce2aa4: mov    esi,0x1
    0x2ce2aa9: mov    edx,0x1
    0x2ce2aae: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2ab3: mov    rdi,rax
    0x2ce2ab6: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2ce2abb: mov    esi,0x2
    0x2ce2ac0: mov    rdi,rbx
    0x2ce2ac3: mov    rdx,rax
    0x2ce2ac6: pop    rbx
    0x2ce2ac7: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x2ce2aa0";
}
// XP2 pending 0x2ce2ad0
int32 GameCore::Lua::IUnit::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x2ce2ad0: push   r15
    0x2ce2ad2: push   r14
    0x2ce2ad4: push   rbx
    0x2ce2ad5: mov    r15,rdi
    0x2ce2ad8: mov    esi,0x1
    0x2ce2add: mov    edx,0x1
    0x2ce2ae2: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2ae7: mov    rdi,rax
    0x2ce2aea: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x2ce2aef: mov    r14,rax
    0x2ce2af2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ce2af7: mov    rbx,QWORD PTR [rax]
    0x2ce2afa: mov    ecx,0x1
    0x2ce2aff: mov    rdi,rax
    0x2ce2b02: mov    rsi,r15
    0x2ce2b05: mov    rdx,r14
    0x2ce2b08: call   QWORD PTR [rbx+0xa8]
    0x2ce2b0e: mov    eax,0x1
    0x2ce2b13: pop    rbx
    0x2ce2b14: pop    r14
    0x2ce2b16: pop    r15
    0x2ce2b18: ret
    */
    throw "TODO: reconstruct 0x2ce2ad0";
}
// XP2 pending 0x2ce2b20
int32 GameCore::Lua::IUnit::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ce2b20: push   r14
    0x2ce2b22: push   rbx
    0x2ce2b23: sub    rsp,0x18
    0x2ce2b27: mov    rbx,rdi
    0x2ce2b2a: mov    esi,0x1
    0x2ce2b2f: mov    edx,0x1
    0x2ce2b34: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2b39: mov    r14,rax
    0x2ce2b3c: mov    rdi,r14
    0x2ce2b3f: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x2ce2b44: lea    rcx,[rsp+0x4]
    0x2ce2b49: mov    esi,0x2
    0x2ce2b4e: mov    rdi,rbx
    0x2ce2b51: mov    rdx,rax
    0x2ce2b54: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2ce2b59: add    eax,0xfffffffd
    0x2ce2b5c: cmp    eax,0x1
    0x2ce2b5f: ja     2ce2b91
    0x2ce2b61: lea    rdi,[rsp+0x8]
    0x2ce2b66: mov    esi,0xbba42db5
    0x2ce2b6b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2ce2b70: lea    rbx,[rsp+0x10]
    0x2ce2b75: mov    rdi,rbx
    0x2ce2b78: mov    rsi,r14
    0x2ce2b7b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce2b80: mov    edx,DWORD PTR [rsp+0x4]
    0x2ce2b84: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ce2b89: mov    rsi,rbx
    0x2ce2b8c: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2ce2b91: xor    eax,eax
    0x2ce2b93: add    rsp,0x18
    0x2ce2b97: pop    rbx
    0x2ce2b98: pop    r14
    0x2ce2b9a: ret
    */
    throw "TODO: reconstruct 0x2ce2b20";
}
// XP2 pending 0x2ce2ba0
int32 GameCore::Lua::IUnit::lGetOperationType(lua_State * L) {
    /* XP2 assembly
    0x2ce2ba0: push   r14
    0x2ce2ba2: push   rbx
    0x2ce2ba3: push   rax
    0x2ce2ba4: mov    r14,rdi
    0x2ce2ba7: mov    esi,0x1
    0x2ce2bac: mov    edx,0x1
    0x2ce2bb1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2bb6: mov    rdi,rax
    0x2ce2bb9: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2ce2bbe: mov    rbx,rax
    0x2ce2bc1: mov    rdi,rbx
    0x2ce2bc4: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2ce2bc9: test   eax,eax
    0x2ce2bcb: je     2ce2be3
    0x2ce2bcd: mov    rdi,rbx
    0x2ce2bd0: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2bd5: mov    edi,DWORD PTR [rax]
    0x2ce2bd7: call   1e30480 <GameCore::Types::GetHash(GameCore::UnitOperationTypes)@plt>
    0x2ce2bdc: mov    rdi,r14
    0x2ce2bdf: mov    esi,eax
    0x2ce2be1: jmp    2ce2beb
    0x2ce2be3: mov    esi,0xffffffff
    0x2ce2be8: mov    rdi,r14
    0x2ce2beb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2bf0: mov    eax,0x1
    0x2ce2bf5: add    rsp,0x8
    0x2ce2bf9: pop    rbx
    0x2ce2bfa: pop    r14
    0x2ce2bfc: ret
    */
    throw "TODO: reconstruct 0x2ce2ba0";
}
// XP2 pending 0x2ce2c00
int32 GameCore::Lua::IUnit::lGetOperationParameter(lua_State * L) {
    /* XP2 assembly
    0x2ce2c00: push   rbp
    0x2ce2c01: push   r15
    0x2ce2c03: push   r14
    0x2ce2c05: push   r13
    0x2ce2c07: push   r12
    0x2ce2c09: push   rbx
    0x2ce2c0a: push   rax
    0x2ce2c0b: mov    rbx,rdi
    0x2ce2c0e: mov    esi,0x1
    0x2ce2c13: mov    edx,0x1
    0x2ce2c18: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2c1d: mov    r14,rax
    0x2ce2c20: mov    rdi,rbx
    0x2ce2c23: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce2c28: xor    r15d,r15d
    0x2ce2c2b: cmp    eax,0x2
    0x2ce2c2e: jl     2ce2d53
    0x2ce2c34: mov    esi,0x2
    0x2ce2c39: mov    rdi,rbx
    0x2ce2c3c: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce2c41: mov    ebp,eax
    0x2ce2c43: mov    rdi,r14
    0x2ce2c46: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2ce2c4b: mov    r13,rax
    0x2ce2c4e: mov    rdi,r13
    0x2ce2c51: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2ce2c56: test   eax,eax
    0x2ce2c58: je     2ce2d53
    0x2ce2c5e: mov    DWORD PTR [rsp+0x4],ebp
    0x2ce2c62: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2ce2c67: mov    rbp,rax
    0x2ce2c6a: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce2c6e: mov    r12,QWORD PTR [rax+0x88]
    0x2ce2c75: mov    rdi,r13
    0x2ce2c78: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2c7d: mov    esi,DWORD PTR [rax]
    0x2ce2c7f: mov    rdi,rbp
    0x2ce2c82: call   r12
    0x2ce2c85: mov    rbp,rax
    0x2ce2c88: test   rbp,rbp
    0x2ce2c8b: je     2ce2d53
    0x2ce2c91: mov    eax,DWORD PTR [rsp+0x4]
    0x2ce2c95: cmp    eax,0x2e3e9c6b
    0x2ce2c9a: jle    2ce2d09
    0x2ce2c9c: cmp    eax,0x7d835547
    0x2ce2ca1: je     2ce2d2d
    0x2ce2ca7: cmp    eax,0x513d5f37
    0x2ce2cac: je     2ce2d17
    0x2ce2cae: cmp    eax,0x2e3e9c6c
    0x2ce2cb3: jne    2ce2d53
    0x2ce2cb9: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce2cbd: mov    r12,QWORD PTR [rax+0x70]
    0x2ce2cc1: mov    rdi,r13
    0x2ce2cc4: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2cc9: mov    rdi,rbp
    0x2ce2ccc: mov    rsi,r14
    0x2ce2ccf: mov    rdx,rax
    0x2ce2cd2: call   r12
    0x2ce2cd5: mov    rbp,rax
    0x2ce2cd8: test   rbp,rbp
    0x2ce2cdb: je     2ce2d53
    0x2ce2cdd: mov    rdi,rbp
    0x2ce2ce0: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2ce2ce5: mov    rdi,rbx
    0x2ce2ce8: mov    esi,eax
    0x2ce2cea: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2cef: mov    rdi,rbp
    0x2ce2cf2: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2ce2cf7: mov    rdi,rbx
    0x2ce2cfa: mov    esi,eax
    0x2ce2cfc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2d01: mov    r15d,0x2
    0x2ce2d07: jmp    2ce2d53
    0x2ce2d09: cmp    eax,0xa783eab4
    0x2ce2d0e: je     2ce2d3a
    0x2ce2d10: cmp    eax,0xb7da8da
    0x2ce2d15: jne    2ce2d53
    0x2ce2d17: mov    rdi,r13
    0x2ce2d1a: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2d1f: mov    edi,DWORD PTR [rax]
    0x2ce2d21: call   1e30480 <GameCore::Types::GetHash(GameCore::UnitOperationTypes)@plt>
    0x2ce2d26: mov    rdi,rbx
    0x2ce2d29: mov    esi,eax
    0x2ce2d2b: jmp    2ce2d48
    0x2ce2d2d: mov    rdi,r13
    0x2ce2d30: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2d35: mov    esi,DWORD PTR [rax+0x4]
    0x2ce2d38: jmp    2ce2d45
    0x2ce2d3a: mov    rdi,r13
    0x2ce2d3d: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2d42: mov    esi,DWORD PTR [rax+0x1c]
    0x2ce2d45: mov    rdi,rbx
    0x2ce2d48: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2d4d: mov    r15d,0x1
    0x2ce2d53: mov    eax,r15d
    0x2ce2d56: add    rsp,0x8
    0x2ce2d5a: pop    rbx
    0x2ce2d5b: pop    r12
    0x2ce2d5d: pop    r13
    0x2ce2d5f: pop    r14
    0x2ce2d61: pop    r15
    0x2ce2d63: pop    rbp
    0x2ce2d64: ret
    */
    throw "TODO: reconstruct 0x2ce2c00";
}
// XP2 pending 0x2ce2d70
int32 GameCore::Lua::IUnit::lGetParentID(lua_State * L) {
    /* XP2 assembly
    0x2ce2d70: push   r15
    0x2ce2d72: push   r14
    0x2ce2d74: push   r12
    0x2ce2d76: push   rbx
    0x2ce2d77: sub    rsp,0x18
    0x2ce2d7b: mov    r14,rdi
    0x2ce2d7e: mov    esi,0x1
    0x2ce2d83: mov    edx,0x1
    0x2ce2d88: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2d8d: mov    rbx,rax
    0x2ce2d90: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2ce2d95: mov    r15,rax
    0x2ce2d98: lea    r12,[rsp+0x10]
    0x2ce2d9d: mov    rdi,r12
    0x2ce2da0: mov    rsi,rbx
    0x2ce2da3: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce2da8: mov    rdi,r15
    0x2ce2dab: mov    rsi,r12
    0x2ce2dae: call   1e96e10 <GameCore::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const@plt>
    0x2ce2db3: lea    rbx,[rsp+0x8]
    0x2ce2db8: mov    rdi,rbx
    0x2ce2dbb: mov    rsi,rax
    0x2ce2dbe: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2ce2dc3: mov    rdi,rbx
    0x2ce2dc6: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce2dcb: mov    ecx,eax
    0x2ce2dcd: xor    eax,eax
    0x2ce2dcf: test   cl,cl
    0x2ce2dd1: je     2ce2de5
    0x2ce2dd3: lea    rsi,[rsp+0x8]
    0x2ce2dd8: mov    rdi,r14
    0x2ce2ddb: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce2de0: mov    eax,0x1
    0x2ce2de5: add    rsp,0x18
    0x2ce2de9: pop    rbx
    0x2ce2dea: pop    r12
    0x2ce2dec: pop    r14
    0x2ce2dee: pop    r15
    0x2ce2df0: ret
    */
    throw "TODO: reconstruct 0x2ce2d70";
}
// XP2 pending 0x2ce2e00
int32 GameCore::Lua::IUnit::lGetChildIDs(lua_State * L) {
    /* XP2 assembly
    0x2ce2e00: push   rbp
    0x2ce2e01: push   r15
    0x2ce2e03: push   r14
    0x2ce2e05: push   r13
    0x2ce2e07: push   r12
    0x2ce2e09: push   rbx
    0x2ce2e0a: push   rax
    0x2ce2e0b: mov    r15,rdi
    0x2ce2e0e: mov    esi,0x1
    0x2ce2e13: mov    edx,0x1
    0x2ce2e18: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2e1d: mov    rbx,rax
    0x2ce2e20: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2ce2e25: mov    rbp,rax
    0x2ce2e28: mov    r14,rsp
    0x2ce2e2b: mov    rdi,r14
    0x2ce2e2e: mov    rsi,rbx
    0x2ce2e31: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce2e36: mov    rdi,rbp
    0x2ce2e39: mov    rsi,r14
    0x2ce2e3c: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2ce2e41: mov    r14,rax
    0x2ce2e44: mov    rdi,r14
    0x2ce2e47: call   1e73360 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::empty() const@plt>
    0x2ce2e4c: xor    r12d,r12d
    0x2ce2e4f: test   al,al
    0x2ce2e51: jne    2ce2ec2
    0x2ce2e53: mov    rdi,r14
    0x2ce2e56: call   1f2cbd0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::size() const@plt>
    0x2ce2e5b: xor    edx,edx
    0x2ce2e5d: mov    rdi,r15
    0x2ce2e60: mov    esi,eax
    0x2ce2e62: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2e67: mov    rdi,r14
    0x2ce2e6a: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x2ce2e6f: mov    rbx,rax
    0x2ce2e72: mov    rdi,r14
    0x2ce2e75: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2ce2e7a: mov    r12d,0x1
    0x2ce2e80: cmp    rbx,rax
    0x2ce2e83: je     2ce2ec2
    0x2ce2e85: mov    r12d,0x1
    0x2ce2e8b: mov    ebp,0x1
    0x2ce2e90: mov    rdi,r15
    0x2ce2e93: mov    rsi,rbx
    0x2ce2e96: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce2e9b: lea    r13d,[rbp+0x1]
    0x2ce2e9f: mov    esi,0xfffffffe
    0x2ce2ea4: mov    rdi,r15
    0x2ce2ea7: mov    edx,ebp
    0x2ce2ea9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce2eae: add    rbx,0x8
    0x2ce2eb2: mov    rdi,r14
    0x2ce2eb5: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2ce2eba: mov    ebp,r13d
    0x2ce2ebd: cmp    rbx,rax
    0x2ce2ec0: jne    2ce2e90
    0x2ce2ec2: mov    eax,r12d
    0x2ce2ec5: add    rsp,0x8
    0x2ce2ec9: pop    rbx
    0x2ce2eca: pop    r12
    0x2ce2ecc: pop    r13
    0x2ce2ece: pop    r14
    0x2ce2ed0: pop    r15
    0x2ce2ed2: pop    rbp
    0x2ce2ed3: ret
    */
    throw "TODO: reconstruct 0x2ce2e00";
}
#endif // XP2 scaffold
