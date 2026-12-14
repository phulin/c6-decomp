
#if 0 // XP2 scaffold
// GameCore::Lua::IMapRiverManager
// XP2 pending 0x2ce9c50
const char * GameCore::Lua::IMapRiverManager::GetInstanceName() {
    /* XP2 assembly
    0x2ce9c50: lea    rax,[rip+0x2993cb]        # 2f83022 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x722>
    0x2ce9c57: ret
    */
    throw "TODO: reconstruct 0x2ce9c50";
}
// XP2 pending 0x2ccaeb0
void GameCore::Lua::IMapRiverManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ccaeb0: push   rbx
    0x2ccaeb1: mov    rbx,rdi
    0x2ccaeb4: mov    rsi,QWORD PTR [rip+0xe3b5fd]        # 3b064b8 <GameCore::Lua::IMapRiverManager::lGetNumRivers(lua_State*)+0xe3b478>
    0x2ccaebb: lea    rdx,[rip+0x2b6206]        # 2f810c8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x908>
    0x2ccaec2: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaec7: mov    rsi,QWORD PTR [rip+0xe422ca]        # 3b0d198 <GameCore::Lua::IMapRiverManager::lGetRiverTypeAtIndex(lua_State*)+0xe42128>
    0x2ccaece: lea    rdx,[rip+0x2b6200]        # 2f810d5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x915>
    0x2ccaed5: mov    rdi,rbx
    0x2ccaed8: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaedd: mov    rsi,QWORD PTR [rip+0xe4d60c]        # 3b184f0 <GameCore::Lua::IMapRiverManager::lGetRiverIDAtIndex(lua_State*)+0xe4d440>
    0x2ccaee4: lea    rdx,[rip+0x2b61fe]        # 2f810e9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x929>
    0x2ccaeeb: mov    rdi,rbx
    0x2ccaeee: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaef3: mov    rsi,QWORD PTR [rip+0xe4f38e]        # 3b1a288 <GameCore::Lua::IMapRiverManager::lGetRiverIndexByID(lua_State*)+0xe4f198>
    0x2ccaefa: lea    rdx,[rip+0x2b61fa]        # 2f810fb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x93b>
    0x2ccaf01: mov    rdi,rbx
    0x2ccaf04: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf09: mov    rsi,QWORD PTR [rip+0xe3ef50]        # 3b09e60 <GameCore::Lua::IMapRiverManager::lIsFlooded(lua_State*)+0xe3ed30>
    0x2ccaf10: lea    rdx,[rip+0x2b61f6]        # 2f8110d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x94d>
    0x2ccaf17: mov    rdi,rbx
    0x2ccaf1a: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf1f: mov    rsi,QWORD PTR [rip+0xe49caa]        # 3b14bd0 <GameCore::Lua::IMapRiverManager::lGetRiverType(lua_State*)+0xe499f0>
    0x2ccaf26: lea    rdx,[rip+0x2b61ea]        # 2f81117 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x957>
    0x2ccaf2d: mov    rdi,rbx
    0x2ccaf30: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf35: mov    rsi,QWORD PTR [rip+0xe49554]        # 3b14490 <GameCore::Lua::IMapRiverManager::lGetRiverTypes(lua_State*)+0xe49200>
    0x2ccaf3c: lea    rdx,[rip+0x2b61e1]        # 2f81124 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x964>
    0x2ccaf43: mov    rdi,rbx
    0x2ccaf46: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf4b: mov    rsi,QWORD PTR [rip+0xe4894e]        # 3b138a0 <GameCore::Lua::IMapRiverManager::lGetRiverName(lua_State*)+0xe48510>
    0x2ccaf52: lea    rdx,[rip+0x2b61d9]        # 2f81132 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x972>
    0x2ccaf59: mov    rdi,rbx
    0x2ccaf5c: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf61: mov    rsi,QWORD PTR [rip+0xe4f2e0]        # 3b1a248 <GameCore::Lua::IMapRiverManager::lGetRiverNameByType(lua_State*)+0xe4ee08>
    0x2ccaf68: lea    rdx,[rip+0x2b61d0]        # 2f8113f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x97f>
    0x2ccaf6f: mov    rdi,rbx
    0x2ccaf72: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf77: mov    rsi,QWORD PTR [rip+0xe56832]        # 3b217b0 <GameCore::Lua::IMapRiverManager::lGetFloodplainLocation(lua_State*)+0xe562e0>
    0x2ccaf7e: lea    rdx,[rip+0x2b61cd]        # 2f81152 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x992>
    0x2ccaf85: mov    rdi,rbx
    0x2ccaf88: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaf8d: mov    rsi,QWORD PTR [rip+0xe3c544]        # 3b074d8 <GameCore::Lua::IMapRiverManager::lGetFloodplainPlots(lua_State*)+0xe3bf98>
    0x2ccaf94: lea    rdx,[rip+0x2b61cd]        # 2f81168 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x9a8>
    0x2ccaf9b: mov    rdi,rbx
    0x2ccaf9e: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccafa3: mov    rsi,QWORD PTR [rip+0xe4814e]        # 3b130f8 <GameCore::Lua::IMapRiverManager::lGetNumFloodableRivers(lua_State*)+0xe47ad8>
    0x2ccafaa: lea    rdx,[rip+0x2b61ca]        # 2f8117b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x9bb>
    0x2ccafb1: mov    rdi,rbx
    0x2ccafb4: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccafb9: mov    rsi,QWORD PTR [rip+0xe41370]        # 3b0c330 <GameCore::Lua::IMapRiverManager::lGetNumFloods(lua_State*)+0xe40ce0>
    0x2ccafc0: lea    rdx,[rip+0x2b61ca]        # 2f81191 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x9d1>
    0x2ccafc7: mov    rdi,rbx
    0x2ccafca: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccafcf: mov    rsi,QWORD PTR [rip+0xe4e6aa]        # 3b19680 <GameCore::Lua::IMapRiverManager::lGetRiverForFloodplain(lua_State*)+0xe4e000>
    0x2ccafd6: lea    rdx,[rip+0x2b61c1]        # 2f8119e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x9de>
    0x2ccafdd: mov    rdi,rbx
    0x2ccafe0: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccafe5: mov    rsi,QWORD PTR [rip+0xe3eefc]        # 3b09ee8 <GameCore::Lua::IMapRiverManager::lCanBeFlooded(lua_State*)+0xe3e808>
    0x2ccafec: lea    rdx,[rip+0x2b61c1]        # 2f811b4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x9f4>
    0x2ccaff3: mov    rdi,rbx
    0x2ccaff6: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccaffb: mov    rsi,QWORD PTR [rip+0xe4efee]        # 3b19ff0 <GameCore::Lua::IMapRiverManager::lEnumerateRivers(lua_State*)+0xe4e8b0>
    0x2ccb002: lea    rdx,[rip+0x2b61b8]        # 2f811c1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa01>
    0x2ccb009: mov    rdi,rbx
    0x2ccb00c: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccb011: mov    rsi,QWORD PTR [rip+0xe3e140]        # 3b09158 <GameCore::Lua::IMapRiverManager::lGetRiverByIndex(lua_State*)+0xe3d818>
    0x2ccb018: lea    rdx,[rip+0x2b61b2]        # 2f811d1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa11>
    0x2ccb01f: mov    rdi,rbx
    0x2ccb022: call   1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccb027: mov    rsi,QWORD PTR [rip+0xe45e72]        # 3b10ea0 <GameCore::Lua::IMapRiverManager::lGetRiverByID(lua_State*)+0xe45530>
    0x2ccb02e: lea    rdx,[rip+0x2b61ac]        # 2f811e1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa21>
    0x2ccb035: mov    rdi,rbx
    0x2ccb038: pop    rbx
    0x2ccb039: jmp    1f1daf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ccaeb0";
}
// XP2 pending 0x2ccb040
int32 GameCore::Lua::IMapRiverManager::lGetNumRivers(lua_State * L) {
    /* XP2 assembly
    0x2ccb040: push   rbx
    0x2ccb041: mov    rbx,rdi
    0x2ccb044: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb049: mov    rcx,QWORD PTR [rax]
    0x2ccb04c: mov    rdi,rax
    0x2ccb04f: call   QWORD PTR [rcx+0x10]
    0x2ccb052: mov    rdi,rbx
    0x2ccb055: mov    esi,eax
    0x2ccb057: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb05c: mov    eax,0x1
    0x2ccb061: pop    rbx
    0x2ccb062: ret
    */
    throw "TODO: reconstruct 0x2ccb040";
}
// XP2 pending 0x2ccb070
int32 GameCore::Lua::IMapRiverManager::lGetRiverTypeAtIndex(lua_State * L) {
    /* XP2 assembly
    0x2ccb070: push   rbp
    0x2ccb071: push   rbx
    0x2ccb072: push   rax
    0x2ccb073: mov    rbx,rdi
    0x2ccb076: mov    esi,0x1
    0x2ccb07b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb080: mov    ebp,eax
    0x2ccb082: mov    rdi,rbx
    0x2ccb085: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb08a: mov    rcx,QWORD PTR [rax]
    0x2ccb08d: mov    rdi,rax
    0x2ccb090: mov    esi,ebp
    0x2ccb092: call   QWORD PTR [rcx+0x18]
    0x2ccb095: mov    rdi,rbx
    0x2ccb098: mov    esi,eax
    0x2ccb09a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb09f: mov    eax,0x1
    0x2ccb0a4: add    rsp,0x8
    0x2ccb0a8: pop    rbx
    0x2ccb0a9: pop    rbp
    0x2ccb0aa: ret
    */
    throw "TODO: reconstruct 0x2ccb070";
}
// XP2 pending 0x2ccb0b0
int32 GameCore::Lua::IMapRiverManager::lGetRiverIDAtIndex(lua_State * L) {
    /* XP2 assembly
    0x2ccb0b0: push   rbp
    0x2ccb0b1: push   rbx
    0x2ccb0b2: push   rax
    0x2ccb0b3: mov    rbx,rdi
    0x2ccb0b6: mov    esi,0x1
    0x2ccb0bb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb0c0: mov    ebp,eax
    0x2ccb0c2: mov    rdi,rbx
    0x2ccb0c5: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb0ca: mov    rcx,QWORD PTR [rax]
    0x2ccb0cd: mov    rdi,rax
    0x2ccb0d0: mov    esi,ebp
    0x2ccb0d2: call   QWORD PTR [rcx+0x20]
    0x2ccb0d5: mov    rdi,rbx
    0x2ccb0d8: mov    esi,eax
    0x2ccb0da: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb0df: mov    eax,0x1
    0x2ccb0e4: add    rsp,0x8
    0x2ccb0e8: pop    rbx
    0x2ccb0e9: pop    rbp
    0x2ccb0ea: ret
    */
    throw "TODO: reconstruct 0x2ccb0b0";
}
// XP2 pending 0x2ccb0f0
int32 GameCore::Lua::IMapRiverManager::lGetRiverIndexByID(lua_State * L) {
    /* XP2 assembly
    0x2ccb0f0: push   rbp
    0x2ccb0f1: push   rbx
    0x2ccb0f2: push   rax
    0x2ccb0f3: mov    rbx,rdi
    0x2ccb0f6: mov    esi,0x1
    0x2ccb0fb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb100: mov    ebp,eax
    0x2ccb102: mov    rdi,rbx
    0x2ccb105: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb10a: mov    rcx,QWORD PTR [rax]
    0x2ccb10d: mov    rdi,rax
    0x2ccb110: mov    esi,ebp
    0x2ccb112: call   QWORD PTR [rcx+0x28]
    0x2ccb115: mov    rdi,rbx
    0x2ccb118: mov    esi,eax
    0x2ccb11a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb11f: mov    eax,0x1
    0x2ccb124: add    rsp,0x8
    0x2ccb128: pop    rbx
    0x2ccb129: pop    rbp
    0x2ccb12a: ret
    */
    throw "TODO: reconstruct 0x2ccb0f0";
}
// XP2 pending 0x2ccb130
int32 GameCore::Lua::IMapRiverManager::lIsFlooded(lua_State * L) {
    /* XP2 assembly
    0x2ccb130: push   rbp
    0x2ccb131: push   rbx
    0x2ccb132: sub    rsp,0x18
    0x2ccb136: mov    rbx,rdi
    0x2ccb139: lea    rsi,[rsp+0x4]
    0x2ccb13e: mov    ebp,0x1
    0x2ccb143: mov    edx,0x1
    0x2ccb148: xor    ecx,ecx
    0x2ccb14a: xor    r8d,r8d
    0x2ccb14d: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb152: test   al,al
    0x2ccb154: je     2ccb1c0
    0x2ccb156: mov    rdi,rbx
    0x2ccb159: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb15e: mov    rcx,QWORD PTR [rax]
    0x2ccb161: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccb165: lea    rdx,[rsp+0x8]
    0x2ccb16a: mov    rdi,rax
    0x2ccb16d: call   QWORD PTR [rcx+0xa8]
    0x2ccb173: test   al,al
    0x2ccb175: je     2ccb1c0
    0x2ccb177: mov    esi,0x1
    0x2ccb17c: mov    rdi,rbx
    0x2ccb17f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccb184: mov    esi,DWORD PTR [rsp+0x10]
    0x2ccb188: mov    rdi,rbx
    0x2ccb18b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb190: mov    ebp,DWORD PTR [rsp+0xc]
    0x2ccb194: add    ebp,DWORD PTR [rsp+0x8]
    0x2ccb198: mov    rdi,rbx
    0x2ccb19b: call   2ccba00 <GameCore::Lua::GetCurrentGameTurn(lua_State*)>
    0x2ccb1a0: sub    ebp,eax
    0x2ccb1a2: mov    rdi,rbx
    0x2ccb1a5: mov    esi,ebp
    0x2ccb1a7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb1ac: movzx  esi,BYTE PTR [rsp+0x14]
    0x2ccb1b1: mov    rdi,rbx
    0x2ccb1b4: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccb1b9: mov    ebp,0x3
    0x2ccb1be: jmp    2ccb1ca
    0x2ccb1c0: xor    esi,esi
    0x2ccb1c2: mov    rdi,rbx
    0x2ccb1c5: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccb1ca: mov    eax,ebp
    0x2ccb1cc: add    rsp,0x18
    0x2ccb1d0: pop    rbx
    0x2ccb1d1: pop    rbp
    0x2ccb1d2: ret
    */
    throw "TODO: reconstruct 0x2ccb130";
}
// XP2 pending 0x2ccb390
int32 GameCore::Lua::IMapRiverManager::lGetRiverName(lua_State * L) {
    /* XP2 assembly
    0x2ccb390: push   r15
    0x2ccb392: push   r14
    0x2ccb394: push   rbx
    0x2ccb395: sub    rsp,0x90
    0x2ccb39c: mov    rbx,rdi
    0x2ccb39f: xor    r14d,r14d
    0x2ccb3a2: lea    rsi,[rsp+0xc]
    0x2ccb3a7: mov    edx,0x1
    0x2ccb3ac: xor    ecx,ecx
    0x2ccb3ae: xor    r8d,r8d
    0x2ccb3b1: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb3b6: test   al,al
    0x2ccb3b8: je     2ccb414
    0x2ccb3ba: mov    rdi,rbx
    0x2ccb3bd: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb3c2: mov    rcx,QWORD PTR [rax]
    0x2ccb3c5: mov    edx,DWORD PTR [rsp+0xc]
    0x2ccb3c9: lea    r15,[rsp+0x10]
    0x2ccb3ce: mov    rdi,r15
    0x2ccb3d1: mov    rsi,rax
    0x2ccb3d4: call   QWORD PTR [rcx+0x48]
    0x2ccb3d7: mov    rdi,r15
    0x2ccb3da: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2ccb3df: test   al,al
    0x2ccb3e1: je     2ccb3ef
    0x2ccb3e3: lea    rdi,[rsp+0x10]
    0x2ccb3e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccb3ed: jmp    2ccb414
    0x2ccb3ef: lea    rdi,[rsp+0x10]
    0x2ccb3f4: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccb3f9: mov    rdi,rbx
    0x2ccb3fc: mov    rsi,rax
    0x2ccb3ff: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccb404: lea    rdi,[rsp+0x10]
    0x2ccb409: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccb40e: mov    r14d,0x1
    0x2ccb414: mov    eax,r14d
    0x2ccb417: add    rsp,0x90
    0x2ccb41e: pop    rbx
    0x2ccb41f: pop    r14
    0x2ccb421: pop    r15
    0x2ccb423: ret
    0x2ccb424: mov    rbx,rax
    0x2ccb427: lea    rdi,[rsp+0x10]
    0x2ccb42c: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccb431: mov    rdi,rbx
    0x2ccb434: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccb390";
}
// XP2 pending 0x2ccb1e0
int32 GameCore::Lua::IMapRiverManager::lGetRiverType(lua_State * L) {
    /* XP2 assembly
    0x2ccb1e0: push   r14
    0x2ccb1e2: push   rbx
    0x2ccb1e3: sub    rsp,0x28
    0x2ccb1e7: mov    rbx,rdi
    0x2ccb1ea: lea    rsi,[rsp+0x4]
    0x2ccb1ef: mov    edx,0x1
    0x2ccb1f4: xor    ecx,ecx
    0x2ccb1f6: xor    r8d,r8d
    0x2ccb1f9: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb1fe: test   al,al
    0x2ccb200: je     2ccb235
    0x2ccb202: mov    rdi,rbx
    0x2ccb205: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb20a: mov    rcx,QWORD PTR [rax]
    0x2ccb20d: mov    edx,DWORD PTR [rsp+0x4]
    0x2ccb211: lea    r14,[rsp+0x8]
    0x2ccb216: mov    rdi,r14
    0x2ccb219: mov    rsi,rax
    0x2ccb21c: call   QWORD PTR [rcx+0x30]
    0x2ccb21f: mov    rdi,r14
    0x2ccb222: call   1f14720 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::empty() const@plt>
    0x2ccb227: lea    rdi,[rsp+0x8]
    0x2ccb22c: test   al,al
    0x2ccb22e: je     2ccb244
    0x2ccb230: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb235: mov    esi,0xffffffff
    0x2ccb23a: mov    rdi,rbx
    0x2ccb23d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb242: jmp    2ccb25f
    0x2ccb244: xor    esi,esi
    0x2ccb246: call   1e016f0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x2ccb24b: mov    esi,DWORD PTR [rax]
    0x2ccb24d: mov    rdi,rbx
    0x2ccb250: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb255: lea    rdi,[rsp+0x8]
    0x2ccb25a: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb25f: mov    eax,0x1
    0x2ccb264: add    rsp,0x28
    0x2ccb268: pop    rbx
    0x2ccb269: pop    r14
    0x2ccb26b: ret
    0x2ccb26c: mov    rbx,rax
    0x2ccb26f: lea    rdi,[rsp+0x8]
    0x2ccb274: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb279: mov    rdi,rbx
    0x2ccb27c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccb1e0";
}
// XP2 pending 0x2ccb290
int32 GameCore::Lua::IMapRiverManager::lGetRiverTypes(lua_State * L) {
    /* XP2 assembly
    0x2ccb290: push   rbp
    0x2ccb291: push   r15
    0x2ccb293: push   r14
    0x2ccb295: push   rbx
    0x2ccb296: sub    rsp,0x28
    0x2ccb29a: mov    r15,rdi
    0x2ccb29d: xor    r14d,r14d
    0x2ccb2a0: lea    rsi,[rsp+0x4]
    0x2ccb2a5: mov    edx,0x1
    0x2ccb2aa: xor    ecx,ecx
    0x2ccb2ac: xor    r8d,r8d
    0x2ccb2af: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb2b4: test   al,al
    0x2ccb2b6: je     2ccb365
    0x2ccb2bc: mov    rdi,r15
    0x2ccb2bf: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb2c4: mov    rcx,QWORD PTR [rax]
    0x2ccb2c7: mov    edx,DWORD PTR [rsp+0x4]
    0x2ccb2cb: lea    rbx,[rsp+0x8]
    0x2ccb2d0: mov    rdi,rbx
    0x2ccb2d3: mov    rsi,rax
    0x2ccb2d6: call   QWORD PTR [rcx+0x30]
    0x2ccb2d9: mov    rdi,rbx
    0x2ccb2dc: call   1f14720 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::empty() const@plt>
    0x2ccb2e1: lea    rdi,[rsp+0x8]
    0x2ccb2e6: test   al,al
    0x2ccb2e8: je     2ccb2f1
    0x2ccb2ea: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb2ef: jmp    2ccb365
    0x2ccb2f1: call   1f16c90 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::size() const@plt>
    0x2ccb2f6: xor    edx,edx
    0x2ccb2f8: mov    rdi,r15
    0x2ccb2fb: mov    esi,eax
    0x2ccb2fd: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccb302: lea    rbp,[rsp+0x8]
    0x2ccb307: mov    rdi,rbp
    0x2ccb30a: call   1f7abf0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::begin()@plt>
    0x2ccb30f: mov    rbx,rax
    0x2ccb312: mov    rdi,rbp
    0x2ccb315: call   1f6c440 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::end()@plt>
    0x2ccb31a: mov    r14,rax
    0x2ccb31d: cmp    rbx,r14
    0x2ccb320: je     2ccb355
    0x2ccb322: mov    ebp,0x1
    0x2ccb327: nop    WORD PTR [rax+rax*1+0x0]
    0x2ccb330: mov    esi,DWORD PTR [rbx]
    0x2ccb332: mov    rdi,r15
    0x2ccb335: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb33a: mov    esi,0xfffffffe
    0x2ccb33f: mov    rdi,r15
    0x2ccb342: mov    edx,ebp
    0x2ccb344: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ccb349: add    ebp,0x1
    0x2ccb34c: add    rbx,0x4
    0x2ccb350: cmp    r14,rbx
    0x2ccb353: jne    2ccb330
    0x2ccb355: lea    rdi,[rsp+0x8]
    0x2ccb35a: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb35f: mov    r14d,0x1
    0x2ccb365: mov    eax,r14d
    0x2ccb368: add    rsp,0x28
    0x2ccb36c: pop    rbx
    0x2ccb36d: pop    r14
    0x2ccb36f: pop    r15
    0x2ccb371: pop    rbp
    0x2ccb372: ret
    0x2ccb373: jmp    2ccb375
    0x2ccb375: mov    rbx,rax
    0x2ccb378: lea    rdi,[rsp+0x8]
    0x2ccb37d: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb382: mov    rdi,rbx
    0x2ccb385: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccb290";
}
// XP2 pending 0x2ccb440
int32 GameCore::Lua::IMapRiverManager::lGetRiverNameByType(lua_State * L) {
    /* XP2 assembly
    0x2ccb440: push   rbp
    0x2ccb441: push   r14
    0x2ccb443: push   rbx
    0x2ccb444: sub    rsp,0x80
    0x2ccb44b: mov    rbx,rdi
    0x2ccb44e: mov    esi,0x1
    0x2ccb453: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb458: mov    ebp,eax
    0x2ccb45a: mov    rdi,rbx
    0x2ccb45d: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb462: mov    rcx,QWORD PTR [rax]
    0x2ccb465: mov    r14,rsp
    0x2ccb468: mov    rdi,r14
    0x2ccb46b: mov    rsi,rax
    0x2ccb46e: mov    edx,ebp
    0x2ccb470: call   QWORD PTR [rcx+0x50]
    0x2ccb473: mov    rdi,r14
    0x2ccb476: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2ccb47b: xor    ebp,ebp
    0x2ccb47d: test   al,al
    0x2ccb47f: jne    2ccb499
    0x2ccb481: mov    rdi,rsp
    0x2ccb484: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccb489: mov    ebp,0x1
    0x2ccb48e: mov    rdi,rbx
    0x2ccb491: mov    rsi,rax
    0x2ccb494: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccb499: mov    rdi,rsp
    0x2ccb49c: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccb4a1: mov    eax,ebp
    0x2ccb4a3: add    rsp,0x80
    0x2ccb4aa: pop    rbx
    0x2ccb4ab: pop    r14
    0x2ccb4ad: pop    rbp
    0x2ccb4ae: ret
    0x2ccb4af: mov    rbx,rax
    0x2ccb4b2: mov    rdi,rsp
    0x2ccb4b5: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccb4ba: mov    rdi,rbx
    0x2ccb4bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccb440";
}
// XP2 pending 0x2ccb4d0
int32 GameCore::Lua::IMapRiverManager::lGetFloodplainLocation(lua_State * L) {
    /* XP2 assembly
    0x2ccb4d0: push   rbp
    0x2ccb4d1: push   r14
    0x2ccb4d3: push   rbx
    0x2ccb4d4: sub    rsp,0x10
    0x2ccb4d8: mov    rbx,rdi
    0x2ccb4db: mov    esi,0x1
    0x2ccb4e0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb4e5: mov    ebp,eax
    0x2ccb4e7: mov    rdi,rbx
    0x2ccb4ea: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb4ef: mov    rcx,QWORD PTR [rax]
    0x2ccb4f2: lea    r14,[rsp+0x8]
    0x2ccb4f7: mov    rdi,r14
    0x2ccb4fa: mov    rsi,rax
    0x2ccb4fd: mov    edx,ebp
    0x2ccb4ff: call   QWORD PTR [rcx+0x70]
    0x2ccb502: mov    rdi,r14
    0x2ccb505: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2ccb50a: mov    ecx,eax
    0x2ccb50c: xor    eax,eax
    0x2ccb50e: test   cl,cl
    0x2ccb510: je     2ccb52f
    0x2ccb512: mov    esi,DWORD PTR [rsp+0x8]
    0x2ccb516: mov    rdi,rbx
    0x2ccb519: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb51e: mov    esi,DWORD PTR [rsp+0xc]
    0x2ccb522: mov    rdi,rbx
    0x2ccb525: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb52a: mov    eax,0x2
    0x2ccb52f: add    rsp,0x10
    0x2ccb533: pop    rbx
    0x2ccb534: pop    r14
    0x2ccb536: pop    rbp
    0x2ccb537: ret
    */
    throw "TODO: reconstruct 0x2ccb4d0";
}
// XP2 pending 0x2ccb540
int32 GameCore::Lua::IMapRiverManager::lGetFloodplainPlots(lua_State * L) {
    /* XP2 assembly
    0x2ccb540: push   rbp
    0x2ccb541: push   r15
    0x2ccb543: push   r14
    0x2ccb545: push   rbx
    0x2ccb546: sub    rsp,0x18
    0x2ccb54a: mov    rbx,rdi
    0x2ccb54d: mov    esi,0x1
    0x2ccb552: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb557: mov    ebp,eax
    0x2ccb559: mov    rdi,rbx
    0x2ccb55c: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb561: mov    rcx,QWORD PTR [rax]
    0x2ccb564: mov    rdi,rax
    0x2ccb567: mov    esi,ebp
    0x2ccb569: call   QWORD PTR [rcx+0x78]
    0x2ccb56c: mov    r14,rax
    0x2ccb56f: test   r14,r14
    0x2ccb572: je     2ccb5ee
    0x2ccb574: mov    rdi,r14
    0x2ccb577: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ccb57c: test   eax,eax
    0x2ccb57e: je     2ccb5ee
    0x2ccb580: mov    rdi,r14
    0x2ccb583: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2ccb588: lea    rdi,[rsp+0x8]
    0x2ccb58d: xor    ecx,ecx
    0x2ccb58f: mov    rsi,rbx
    0x2ccb592: mov    edx,eax
    0x2ccb594: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccb599: mov    rdi,r14
    0x2ccb59c: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x2ccb5a1: mov    rbx,rax
    0x2ccb5a4: mov    rdi,r14
    0x2ccb5a7: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2ccb5ac: mov    r14,rax
    0x2ccb5af: cmp    rbx,r14
    0x2ccb5b2: je     2ccb5d8
    0x2ccb5b4: mov    ebp,0x1
    0x2ccb5b9: lea    r15,[rsp+0x8]
    0x2ccb5be: xchg   ax,ax
    0x2ccb5c0: mov    edx,DWORD PTR [rbx]
    0x2ccb5c2: mov    rdi,r15
    0x2ccb5c5: mov    esi,ebp
    0x2ccb5c7: call   1f0bcc0 <void Lua::Table::SetField<int>(int, int)@plt>
    0x2ccb5cc: add    ebp,0x1
    0x2ccb5cf: add    rbx,0x4
    0x2ccb5d3: cmp    r14,rbx
    0x2ccb5d6: jne    2ccb5c0
    0x2ccb5d8: lea    rdi,[rsp+0x8]
    0x2ccb5dd: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2ccb5e2: lea    rdi,[rsp+0x8]
    0x2ccb5e7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb5ec: jmp    2ccb5f6
    0x2ccb5ee: mov    rdi,rbx
    0x2ccb5f1: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2ccb5f6: mov    eax,0x1
    0x2ccb5fb: add    rsp,0x18
    0x2ccb5ff: pop    rbx
    0x2ccb600: pop    r14
    0x2ccb602: pop    r15
    0x2ccb604: pop    rbp
    0x2ccb605: ret
    0x2ccb606: jmp    2ccb608
    0x2ccb608: mov    rbx,rax
    0x2ccb60b: lea    rdi,[rsp+0x8]
    0x2ccb610: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb615: mov    rdi,rbx
    0x2ccb618: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccb540";
}
// XP2 pending 0x2ccb620
int32 GameCore::Lua::IMapRiverManager::lGetNumFloodableRivers(lua_State * L) {
    /* XP2 assembly
    0x2ccb620: push   rbx
    0x2ccb621: mov    rbx,rdi
    0x2ccb624: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb629: mov    rcx,QWORD PTR [rax]
    0x2ccb62c: mov    rdi,rax
    0x2ccb62f: call   QWORD PTR [rcx+0x88]
    0x2ccb635: mov    rdi,rbx
    0x2ccb638: mov    esi,eax
    0x2ccb63a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb63f: mov    eax,0x1
    0x2ccb644: pop    rbx
    0x2ccb645: ret
    */
    throw "TODO: reconstruct 0x2ccb620";
}
// XP2 pending 0x2ccb650
int32 GameCore::Lua::IMapRiverManager::lGetNumFloods(lua_State * L) {
    /* XP2 assembly
    0x2ccb650: push   rbx
    0x2ccb651: mov    rbx,rdi
    0x2ccb654: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb659: mov    rcx,QWORD PTR [rax]
    0x2ccb65c: mov    rdi,rax
    0x2ccb65f: call   QWORD PTR [rcx+0x90]
    0x2ccb665: mov    rdi,rbx
    0x2ccb668: mov    esi,eax
    0x2ccb66a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb66f: mov    eax,0x1
    0x2ccb674: pop    rbx
    0x2ccb675: ret
    */
    throw "TODO: reconstruct 0x2ccb650";
}
// XP2 pending 0x2ccb680
int32 GameCore::Lua::IMapRiverManager::lGetRiverForFloodplain(lua_State * L) {
    /* XP2 assembly
    0x2ccb680: push   r14
    0x2ccb682: push   rbx
    0x2ccb683: push   rax
    0x2ccb684: mov    r14,rdi
    0x2ccb687: xor    ebx,ebx
    0x2ccb689: lea    rsi,[rsp+0x4]
    0x2ccb68e: mov    edx,0x1
    0x2ccb693: xor    ecx,ecx
    0x2ccb695: xor    r8d,r8d
    0x2ccb698: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb69d: test   al,al
    0x2ccb69f: je     2ccb6c8
    0x2ccb6a1: mov    rdi,r14
    0x2ccb6a4: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb6a9: mov    rcx,QWORD PTR [rax]
    0x2ccb6ac: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccb6b0: mov    rdi,rax
    0x2ccb6b3: call   QWORD PTR [rcx+0x98]
    0x2ccb6b9: mov    rdi,r14
    0x2ccb6bc: mov    esi,eax
    0x2ccb6be: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccb6c3: mov    ebx,0x1
    0x2ccb6c8: mov    eax,ebx
    0x2ccb6ca: add    rsp,0x8
    0x2ccb6ce: pop    rbx
    0x2ccb6cf: pop    r14
    0x2ccb6d1: ret
    */
    throw "TODO: reconstruct 0x2ccb680";
}
// XP2 pending 0x2ccb6e0
int32 GameCore::Lua::IMapRiverManager::lCanBeFlooded(lua_State * L) {
    /* XP2 assembly
    0x2ccb6e0: push   r14
    0x2ccb6e2: push   rbx
    0x2ccb6e3: push   rax
    0x2ccb6e4: mov    rbx,rdi
    0x2ccb6e7: xor    r14d,r14d
    0x2ccb6ea: lea    rsi,[rsp+0x4]
    0x2ccb6ef: mov    edx,0x1
    0x2ccb6f4: xor    ecx,ecx
    0x2ccb6f6: xor    r8d,r8d
    0x2ccb6f9: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb6fe: test   al,al
    0x2ccb700: je     2ccb71e
    0x2ccb702: mov    rdi,rbx
    0x2ccb705: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb70a: mov    rcx,QWORD PTR [rax]
    0x2ccb70d: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccb711: mov    rdi,rax
    0x2ccb714: call   QWORD PTR [rcx+0xa0]
    0x2ccb71a: movzx  r14d,al
    0x2ccb71e: mov    rdi,rbx
    0x2ccb721: mov    esi,r14d
    0x2ccb724: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccb729: mov    eax,0x1
    0x2ccb72e: add    rsp,0x8
    0x2ccb732: pop    rbx
    0x2ccb733: pop    r14
    0x2ccb735: ret
    */
    throw "TODO: reconstruct 0x2ccb6e0";
}
// XP2 pending 0x2ccb740
int32 GameCore::Lua::IMapRiverManager::lEnumerateRivers(lua_State * L) {
    /* XP2 assembly
    0x2ccb740: push   rbp
    0x2ccb741: push   r15
    0x2ccb743: push   r14
    0x2ccb745: push   rbx
    0x2ccb746: sub    rsp,0x78
    0x2ccb74a: mov    QWORD PTR [rsp+0x8],rdi
    0x2ccb74f: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb754: mov    rbx,rax
    0x2ccb757: lea    rbp,[rsp+0x18]
    0x2ccb75c: mov    rdi,rbp
    0x2ccb75f: call   1fafb90 <Lua::Table::Table()@plt>
    0x2ccb764: mov    QWORD PTR [rsp+0x58],rbx
    0x2ccb769: lea    rax,[rsp+0x8]
    0x2ccb76e: mov    QWORD PTR [rsp+0x60],rax
    0x2ccb773: mov    DWORD PTR [rsp+0x14],0x1
    0x2ccb77b: mov    QWORD PTR [rsp+0x68],rbp
    0x2ccb780: lea    rax,[rsp+0x14]
    0x2ccb785: mov    QWORD PTR [rsp+0x70],rax
    0x2ccb78a: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x2ccb792: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ccb797: lea    rsi,[rsp+0x10]
    0x2ccb79c: mov    edx,0x1
    0x2ccb7a1: xor    ecx,ecx
    0x2ccb7a3: xor    r8d,r8d
    0x2ccb7a6: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccb7ab: test   al,al
    0x2ccb7ad: je     2ccb847
    0x2ccb7b3: mov    rax,QWORD PTR [rbx]
    0x2ccb7b6: mov    edx,DWORD PTR [rsp+0x10]
    0x2ccb7ba: lea    rdi,[rsp+0x28]
    0x2ccb7bf: mov    rsi,rbx
    0x2ccb7c2: call   QWORD PTR [rax+0x30]
    0x2ccb7c5: lea    rdi,[rsp+0x28]
    0x2ccb7ca: call   1f16c90 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::size() const@plt>
    0x2ccb7cf: test   eax,eax
    0x2ccb7d1: je     2ccb8b9
    0x2ccb7d7: lea    rdi,[rsp+0x28]
    0x2ccb7dc: call   1f16c90 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::size() const@plt>
    0x2ccb7e1: mov    ebx,eax
    0x2ccb7e3: mov    rsi,QWORD PTR [rsp+0x8]
    0x2ccb7e8: lea    rdi,[rsp+0x48]
    0x2ccb7ed: xor    ecx,ecx
    0x2ccb7ef: mov    edx,ebx
    0x2ccb7f1: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccb7f6: lea    rdi,[rsp+0x18]
    0x2ccb7fb: lea    rsi,[rsp+0x48]
    0x2ccb800: call   1ed6dc0 <Lua::Table::operator=(Lua::Table const&)@plt>
    0x2ccb805: lea    rdi,[rsp+0x48]
    0x2ccb80a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb80f: test   ebx,ebx
    0x2ccb811: je     2ccb83b
    0x2ccb813: xor    ebp,ebp
    0x2ccb815: lea    r14,[rsp+0x28]
    0x2ccb81a: lea    r15,[rsp+0x58]
    0x2ccb81f: nop
    0x2ccb820: mov    rdi,r14
    0x2ccb823: mov    esi,ebp
    0x2ccb825: call   1e016f0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x2ccb82a: mov    esi,DWORD PTR [rax]
    0x2ccb82c: mov    rdi,r15
    0x2ccb82f: call   2ccba40 <GameCore::Lua::IMapRiverManager::lEnumerateRivers(lua_State*)::$_0::operator()(GameCore::NamedRiverTypes) const>
    0x2ccb834: add    ebp,0x1
    0x2ccb837: cmp    ebp,ebx
    0x2ccb839: jb     2ccb820
    0x2ccb83b: lea    rdi,[rsp+0x28]
    0x2ccb840: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb845: jmp    2ccb8ad
    0x2ccb847: mov    rax,QWORD PTR [rbx]
    0x2ccb84a: mov    rdi,rbx
    0x2ccb84d: call   QWORD PTR [rax+0x10]
    0x2ccb850: mov    r14d,eax
    0x2ccb853: mov    rsi,QWORD PTR [rsp+0x8]
    0x2ccb858: lea    rdi,[rsp+0x28]
    0x2ccb85d: xor    ecx,ecx
    0x2ccb85f: mov    edx,r14d
    0x2ccb862: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ccb867: lea    rdi,[rsp+0x18]
    0x2ccb86c: lea    rsi,[rsp+0x28]
    0x2ccb871: call   1ed6dc0 <Lua::Table::operator=(Lua::Table const&)@plt>
    0x2ccb876: lea    rdi,[rsp+0x28]
    0x2ccb87b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb880: test   r14d,r14d
    0x2ccb883: je     2ccb8ad
    0x2ccb885: xor    ebp,ebp
    0x2ccb887: lea    r15,[rsp+0x58]
    0x2ccb88c: nop    DWORD PTR [rax+0x0]
    0x2ccb890: mov    rax,QWORD PTR [rbx]
    0x2ccb893: mov    rdi,rbx
    0x2ccb896: mov    esi,ebp
    0x2ccb898: call   QWORD PTR [rax+0x18]
    0x2ccb89b: mov    rdi,r15
    0x2ccb89e: mov    esi,eax
    0x2ccb8a0: call   2ccba40 <GameCore::Lua::IMapRiverManager::lEnumerateRivers(lua_State*)::$_0::operator()(GameCore::NamedRiverTypes) const>
    0x2ccb8a5: add    ebp,0x1
    0x2ccb8a8: cmp    ebp,r14d
    0x2ccb8ab: jb     2ccb890
    0x2ccb8ad: lea    rdi,[rsp+0x18]
    0x2ccb8b2: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2ccb8b7: jmp    2ccb8cd
    0x2ccb8b9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ccb8be: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2ccb8c3: lea    rdi,[rsp+0x28]
    0x2ccb8c8: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb8cd: lea    rdi,[rsp+0x18]
    0x2ccb8d2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb8d7: mov    eax,0x1
    0x2ccb8dc: add    rsp,0x78
    0x2ccb8e0: pop    rbx
    0x2ccb8e1: pop    r14
    0x2ccb8e3: pop    r15
    0x2ccb8e5: pop    rbp
    0x2ccb8e6: ret
    0x2ccb8e7: jmp    2ccb911
    0x2ccb8e9: mov    rbx,rax
    0x2ccb8ec: lea    rdi,[rsp+0x48]
    0x2ccb8f1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb8f6: jmp    2ccb914
    0x2ccb8f8: jmp    2ccb911
    0x2ccb8fa: mov    rbx,rax
    0x2ccb8fd: lea    rdi,[rsp+0x28]
    0x2ccb902: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb907: jmp    2ccb923
    0x2ccb909: jmp    2ccb920
    0x2ccb90b: jmp    2ccb920
    0x2ccb90d: jmp    2ccb920
    0x2ccb90f: jmp    2ccb920
    0x2ccb911: mov    rbx,rax
    0x2ccb914: lea    rdi,[rsp+0x28]
    0x2ccb919: call   1e25cb0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::~vector()@plt>
    0x2ccb91e: jmp    2ccb923
    0x2ccb920: mov    rbx,rax
    0x2ccb923: lea    rdi,[rsp+0x18]
    0x2ccb928: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ccb92d: mov    rdi,rbx
    0x2ccb930: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccb740";
}
// XP2 pending 0x2ccb940
int32 GameCore::Lua::IMapRiverManager::lGetRiverByIndex(lua_State * L) {
    /* XP2 assembly
    0x2ccb940: push   rbx
    0x2ccb941: mov    rbx,rdi
    0x2ccb944: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb949: mov    esi,0x1
    0x2ccb94e: mov    rdi,rbx
    0x2ccb951: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb956: mov    rdi,rbx
    0x2ccb959: mov    esi,eax
    0x2ccb95b: pop    rbx
    0x2ccb95c: jmp    2ccbd40 <GameCore::Lua::PushRiverInfo(lua_State*, unsigned int)>
    */
    throw "TODO: reconstruct 0x2ccb940";
}
// XP2 pending 0x2ccb970
int32 GameCore::Lua::IMapRiverManager::lGetRiverByID(lua_State * L) {
    /* XP2 assembly
    0x2ccb970: push   rbp
    0x2ccb971: push   r14
    0x2ccb973: push   rbx
    0x2ccb974: mov    r14,rdi
    0x2ccb977: call   2ccb9c0 <GameCore::Lua::GetSharedData(lua_State*)>
    0x2ccb97c: mov    rbx,rax
    0x2ccb97f: mov    rax,QWORD PTR [rbx]
    0x2ccb982: mov    rdi,rbx
    0x2ccb985: call   QWORD PTR [rax+0x10]
    0x2ccb988: mov    ebp,eax
    0x2ccb98a: mov    esi,0x1
    0x2ccb98f: mov    rdi,r14
    0x2ccb992: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccb997: mov    rcx,QWORD PTR [rbx]
    0x2ccb99a: mov    rdi,rbx
    0x2ccb99d: mov    esi,eax
    0x2ccb99f: call   QWORD PTR [rcx+0x28]
    0x2ccb9a2: cmp    eax,ebp
    0x2ccb9a4: jge    2ccb9b4
    0x2ccb9a6: mov    rdi,r14
    0x2ccb9a9: mov    esi,eax
    0x2ccb9ab: pop    rbx
    0x2ccb9ac: pop    r14
    0x2ccb9ae: pop    rbp
    0x2ccb9af: jmp    2ccbd40 <GameCore::Lua::PushRiverInfo(lua_State*, unsigned int)>
    0x2ccb9b4: xor    eax,eax
    0x2ccb9b6: pop    rbx
    0x2ccb9b7: pop    r14
    0x2ccb9b9: pop    rbp
    0x2ccb9ba: ret
    */
    throw "TODO: reconstruct 0x2ccb970";
}
#endif // XP2 scaffold
