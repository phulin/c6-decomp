
#if 0 // XP2 scaffold
// GameCore::Lua::ICity
// XP2 pending 0x2ca2130
GameCore::Lua::ICity::ICity() {
    /* XP2 assembly
    0x2ca2130: mov    rax,QWORD PTR [rip+0xe66711]        # 3b08848 <vtable for GameCore::Lua::ICity+0x15b08>
    0x2ca2137: add    rax,0x10
    0x2ca213b: mov    QWORD PTR [rdi],rax
    0x2ca213e: ret
    */
    throw "TODO: reconstruct 0x2ca2130";
}
// XP2 pending 0x2ca13f0
void GameCore::Lua::ICity::Register(lua_State * L) {
    /* XP2 assembly
    0x2ca13f0: push   r14
    0x2ca13f2: push   rbx
    0x2ca13f3: push   rax
    0x2ca13f4: mov    r14,QWORD PTR [rip+0xe80b65]        # 3b21f60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::ms_pkInitializer-0xe5178>
    0x2ca13fb: cmp    QWORD PTR [r14],0x0
    0x2ca13ff: je     2ca1409
    0x2ca1401: add    rsp,0x8
    0x2ca1405: pop    rbx
    0x2ca1406: pop    r14
    0x2ca1408: ret
    0x2ca1409: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ca140e: lea    rdx,[rip+0x2d9cb8]        # 2f7b0cd <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x2fd>
    0x2ca1415: mov    edi,0x8
    0x2ca141a: mov    ecx,0x2f
    0x2ca141f: mov    r8d,0x33
    0x2ca1425: xor    r9d,r9d
    0x2ca1428: mov    esi,eax
    0x2ca142a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ca142f: mov    rbx,rax
    0x2ca1432: mov    QWORD PTR [rbx],0x0
    0x2ca1439: mov    rdi,rbx
    0x2ca143c: call   1e59170 <GameCore::Lua::ICity::ICity()@plt>
    0x2ca1441: mov    rdi,QWORD PTR [r14]
    0x2ca1444: mov    QWORD PTR [r14],rbx
    0x2ca1447: test   rdi,rdi
    0x2ca144a: je     2ca1401
    0x2ca144c: add    rsp,0x8
    0x2ca1450: pop    rbx
    0x2ca1451: pop    r14
    0x2ca1453: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2ca13f0";
}
// XP2 pending 0x2ca1470
void GameCore::Lua::ICity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ca1470: push   rbp
    0x2ca1471: push   rbx
    0x2ca1472: push   rax
    0x2ca1473: mov    ebp,edx
    0x2ca1475: mov    rbx,rsi
    0x2ca1478: mov    rsi,QWORD PTR [rip+0xe70ec9]        # 3b12348 <GameCore::Lua::ICity::lGetID(lua_State*)+0xe70a18>
    0x2ca147f: lea    rcx,[rip+0x268944]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2ca1486: xor    edx,edx
    0x2ca1488: xor    r8d,r8d
    0x2ca148b: mov    rdi,rbx
    0x2ca148e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1493: lea    rdx,[rip+0x268931]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2ca149a: mov    rdi,rbx
    0x2ca149d: mov    esi,ebp
    0x2ca149f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca14a4: mov    rsi,QWORD PTR [rip+0xe7ca45]        # 3b1def0 <GameCore::Lua::ICity::lGetX(lua_State*)+0xe7c580>
    0x2ca14ab: lea    rcx,[rip+0x2688ff]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2ca14b2: xor    edx,edx
    0x2ca14b4: xor    r8d,r8d
    0x2ca14b7: mov    rdi,rbx
    0x2ca14ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca14bf: lea    rdx,[rip+0x2688ec]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x2ca14c6: mov    rdi,rbx
    0x2ca14c9: mov    esi,ebp
    0x2ca14cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca14d0: mov    rsi,QWORD PTR [rip+0xe742c9]        # 3b157a0 <GameCore::Lua::ICity::lGetY(lua_State*)+0xe73df0>
    0x2ca14d7: lea    rcx,[rip+0x2688d9]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2ca14de: xor    edx,edx
    0x2ca14e0: xor    r8d,r8d
    0x2ca14e3: mov    rdi,rbx
    0x2ca14e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca14eb: lea    rdx,[rip+0x2688c6]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x2ca14f2: mov    rdi,rbx
    0x2ca14f5: mov    esi,ebp
    0x2ca14f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca14fc: mov    rsi,QWORD PTR [rip+0xe79aad]        # 3b1afb0 <GameCore::Lua::ICity::lGetLocation(lua_State*)+0xe795c0>
    0x2ca1503: lea    rcx,[rip+0x2688b3]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x2ca150a: xor    edx,edx
    0x2ca150c: xor    r8d,r8d
    0x2ca150f: mov    rdi,rbx
    0x2ca1512: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1517: lea    rdx,[rip+0x2688a0]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x2ca151e: mov    rdi,rbx
    0x2ca1521: mov    esi,ebp
    0x2ca1523: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1528: mov    rsi,QWORD PTR [rip+0xe6a031]        # 3b0b560 <GameCore::Lua::ICity::lGetPlot(lua_State*)+0xe69b40>
    0x2ca152f: lea    rcx,[rip+0x2d9be1]        # 2f7b117 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x347>
    0x2ca1536: xor    edx,edx
    0x2ca1538: xor    r8d,r8d
    0x2ca153b: mov    rdi,rbx
    0x2ca153e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1543: lea    rdx,[rip+0x2d9bce]        # 2f7b118 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x348>
    0x2ca154a: mov    rdi,rbx
    0x2ca154d: mov    esi,ebp
    0x2ca154f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1554: mov    rsi,QWORD PTR [rip+0xe73f35]        # 3b15490 <GameCore::Lua::ICity::lGetOwner(lua_State*)+0xe73a30>
    0x2ca155b: lea    rcx,[rip+0x26887e]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x2ca1562: xor    edx,edx
    0x2ca1564: xor    r8d,r8d
    0x2ca1567: mov    rdi,rbx
    0x2ca156a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca156f: lea    rdx,[rip+0x26886b]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2ca1576: mov    rdi,rbx
    0x2ca1579: mov    esi,ebp
    0x2ca157b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1580: mov    rsi,QWORD PTR [rip+0xe71619]        # 3b12ba0 <GameCore::Lua::ICity::lGetOriginalOwner(lua_State*)+0xe71100>
    0x2ca1587: lea    rcx,[rip+0x26885c]        # 2f09dea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xda>
    0x2ca158e: xor    edx,edx
    0x2ca1590: xor    r8d,r8d
    0x2ca1593: mov    rdi,rbx
    0x2ca1596: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca159b: lea    rdx,[rip+0x268849]        # 2f09deb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xdb>
    0x2ca15a2: mov    rdi,rbx
    0x2ca15a5: mov    esi,ebp
    0x2ca15a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca15ac: mov    rsi,QWORD PTR [rip+0xe7bc45]        # 3b1d1f8 <GameCore::Lua::ICity::lGetPopulation(lua_State*)+0xe7b0a8>
    0x2ca15b3: lea    rcx,[rip+0x26885c]        # 2f09e16 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x106>
    0x2ca15ba: xor    edx,edx
    0x2ca15bc: xor    r8d,r8d
    0x2ca15bf: mov    rdi,rbx
    0x2ca15c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca15c7: lea    rdx,[rip+0x268849]        # 2f09e17 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x107>
    0x2ca15ce: mov    rdi,rbx
    0x2ca15d1: mov    esi,ebp
    0x2ca15d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca15d8: mov    rsi,QWORD PTR [rip+0xe68861]        # 3b09e40 <GameCore::Lua::ICity::lChangePopulation(lua_State*)+0xe67ce0>
    0x2ca15df: lea    rcx,[rip+0x2d9b3a]        # 2f7b120 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x350>
    0x2ca15e6: xor    edx,edx
    0x2ca15e8: xor    r8d,r8d
    0x2ca15eb: mov    rdi,rbx
    0x2ca15ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca15f3: lea    rdx,[rip+0x2d9b27]        # 2f7b121 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x351>
    0x2ca15fa: mov    rdi,rbx
    0x2ca15fd: mov    esi,ebp
    0x2ca15ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1604: mov    rsi,QWORD PTR [rip+0xe80965]        # 3b21f70 <GameCore::Lua::ICity::lGetName(lua_State*)+0xe80490>
    0x2ca160b: lea    rcx,[rip+0x268813]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x2ca1612: xor    edx,edx
    0x2ca1614: xor    r8d,r8d
    0x2ca1617: mov    rdi,rbx
    0x2ca161a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca161f: lea    rdx,[rip+0x268800]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x2ca1626: mov    rdi,rbx
    0x2ca1629: mov    esi,ebp
    0x2ca162b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1630: mov    rsi,QWORD PTR [rip+0xe663d1]        # 3b07a08 <GameCore::Lua::ICity::lSetName(lua_State*)+0xe65898>
    0x2ca1637: lea    rcx,[rip+0x2d9af4]        # 2f7b132 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x362>
    0x2ca163e: xor    edx,edx
    0x2ca1640: xor    r8d,r8d
    0x2ca1643: mov    rdi,rbx
    0x2ca1646: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca164b: lea    rdx,[rip+0x2dedac]        # 2f803fe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x5e>
    0x2ca1652: mov    rdi,rbx
    0x2ca1655: mov    esi,ebp
    0x2ca1657: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca165c: mov    rsi,QWORD PTR [rip+0xe65fed]        # 3b07650 <GameCore::Lua::ICity::lGetBuildings(lua_State*)+0xe65b20>
    0x2ca1663: lea    rcx,[rip+0x2687e0]        # 2f09e4a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x13a>
    0x2ca166a: xor    edx,edx
    0x2ca166c: xor    r8d,r8d
    0x2ca166f: mov    rdi,rbx
    0x2ca1672: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1677: lea    rdx,[rip+0x2687cd]        # 2f09e4b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x13b>
    0x2ca167e: mov    rdi,rbx
    0x2ca1681: mov    esi,ebp
    0x2ca1683: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1688: mov    rsi,QWORD PTR [rip+0xe6d969]        # 3b0eff8 <GameCore::Lua::ICity::lGetCitizens(lua_State*)+0xe6d498>
    0x2ca168f: lea    rcx,[rip+0x2687d1]        # 2f09e67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x157>
    0x2ca1696: xor    edx,edx
    0x2ca1698: xor    r8d,r8d
    0x2ca169b: mov    rdi,rbx
    0x2ca169e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca16a3: lea    rdx,[rip+0x2687be]        # 2f09e68 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x158>
    0x2ca16aa: mov    rdi,rbx
    0x2ca16ad: mov    esi,ebp
    0x2ca16af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca16b4: mov    rsi,QWORD PTR [rip+0xe6784d]        # 3b08f08 <GameCore::Lua::ICity::lGetGrowth(lua_State*)+0xe67378>
    0x2ca16bb: lea    rcx,[rip+0x2687c9]        # 2f09e8b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x17b>
    0x2ca16c2: xor    edx,edx
    0x2ca16c4: xor    r8d,r8d
    0x2ca16c7: mov    rdi,rbx
    0x2ca16ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca16cf: lea    rdx,[rip+0x2687b6]        # 2f09e8c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x17c>
    0x2ca16d6: mov    rdi,rbx
    0x2ca16d9: mov    esi,ebp
    0x2ca16db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca16e0: mov    rsi,QWORD PTR [rip+0xe80831]        # 3b21f18 <GameCore::Lua::ICity::lGetBuildQueue(lua_State*)+0xe80358>
    0x2ca16e7: lea    rcx,[rip+0x26876a]        # 2f09e58 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x148>
    0x2ca16ee: xor    edx,edx
    0x2ca16f0: xor    r8d,r8d
    0x2ca16f3: mov    rdi,rbx
    0x2ca16f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca16fb: lea    rdx,[rip+0x268757]        # 2f09e59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x149>
    0x2ca1702: mov    rdi,rbx
    0x2ca1705: mov    esi,ebp
    0x2ca1707: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca170c: mov    rsi,QWORD PTR [rip+0xe6b68d]        # 3b0cda0 <GameCore::Lua::ICity::lGetDistricts(lua_State*)+0xe6b1b0>
    0x2ca1713: lea    rcx,[rip+0x26875a]        # 2f09e74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x164>
    0x2ca171a: xor    edx,edx
    0x2ca171c: xor    r8d,r8d
    0x2ca171f: mov    rdi,rbx
    0x2ca1722: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1727: lea    rdx,[rip+0x268747]        # 2f09e75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x165>
    0x2ca172e: mov    rdi,rbx
    0x2ca1731: mov    esi,ebp
    0x2ca1733: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1738: mov    rsi,QWORD PTR [rip+0xe659a9]        # 3b070e8 <GameCore::Lua::ICity::lGetReligion(lua_State*)+0xe654c8>
    0x2ca173f: lea    rcx,[rip+0x26875c]        # 2f09ea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x192>
    0x2ca1746: xor    edx,edx
    0x2ca1748: xor    r8d,r8d
    0x2ca174b: mov    rdi,rbx
    0x2ca174e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1753: lea    rdx,[rip+0x268749]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x2ca175a: mov    rdi,rbx
    0x2ca175d: mov    esi,ebp
    0x2ca175f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1764: mov    rsi,QWORD PTR [rip+0xe6f665]        # 3b10dd0 <GameCore::Lua::ICity::lGetOwnedPlots(lua_State*)+0xe6f180>
    0x2ca176b: lea    rcx,[rip+0x2d99c9]        # 2f7b13b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x36b>
    0x2ca1772: xor    edx,edx
    0x2ca1774: xor    r8d,r8d
    0x2ca1777: mov    rdi,rbx
    0x2ca177a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca177f: lea    rdx,[rip+0x2d99b6]        # 2f7b13c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x36c>
    0x2ca1786: mov    rdi,rbx
    0x2ca1789: mov    esi,ebp
    0x2ca178b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1790: mov    rsi,QWORD PTR [rip+0xe748d1]        # 3b16068 <GameCore::Lua::ICity::lGetBuildingFaithPurchaseEnabled(lua_State*)+0xe74338>
    0x2ca1797: lea    rcx,[rip+0x2d99ac]        # 2f7b14a <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x37a>
    0x2ca179e: xor    edx,edx
    0x2ca17a0: xor    r8d,r8d
    0x2ca17a3: mov    rdi,rbx
    0x2ca17a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca17ab: lea    rdx,[rip+0x2d9999]        # 2f7b14b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x37b>
    0x2ca17b2: mov    rdi,rbx
    0x2ca17b5: mov    esi,ebp
    0x2ca17b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca17bc: mov    rsi,QWORD PTR [rip+0xe75f5d]        # 3b17720 <GameCore::Lua::ICity::lSetBuildingFaithPurchaseEnabled(lua_State*)+0xe759a0>
    0x2ca17c3: lea    rcx,[rip+0x2d99a1]        # 2f7b16b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x39b>
    0x2ca17ca: xor    edx,edx
    0x2ca17cc: xor    r8d,r8d
    0x2ca17cf: mov    rdi,rbx
    0x2ca17d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca17d7: lea    rdx,[rip+0x2d998e]        # 2f7b16c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x39c>
    0x2ca17de: mov    rdi,rbx
    0x2ca17e1: mov    esi,ebp
    0x2ca17e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca17e8: mov    rsi,QWORD PTR [rip+0xe76919]        # 3b18108 <GameCore::Lua::ICity::lGetUnitFaithPurchaseEnabled(lua_State*)+0xe76328>
    0x2ca17ef: lea    rcx,[rip+0x2d9996]        # 2f7b18c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3bc>
    0x2ca17f6: xor    edx,edx
    0x2ca17f8: xor    r8d,r8d
    0x2ca17fb: mov    rdi,rbx
    0x2ca17fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1803: lea    rdx,[rip+0x2d9983]        # 2f7b18d <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3bd>
    0x2ca180a: mov    rdi,rbx
    0x2ca180d: mov    esi,ebp
    0x2ca180f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1814: mov    rsi,QWORD PTR [rip+0xe64efd]        # 3b06718 <GameCore::Lua::ICity::lSetUnitFaithPurchaseEnabled(lua_State*)+0xe648e8>
    0x2ca181b: lea    rcx,[rip+0x2d9987]        # 2f7b1a9 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3d9>
    0x2ca1822: xor    edx,edx
    0x2ca1824: xor    r8d,r8d
    0x2ca1827: mov    rdi,rbx
    0x2ca182a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca182f: lea    rdx,[rip+0x2d9974]        # 2f7b1aa <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3da>
    0x2ca1836: mov    rdi,rbx
    0x2ca1839: mov    esi,ebp
    0x2ca183b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1840: mov    rsi,QWORD PTR [rip+0xe7edc9]        # 3b20610 <GameCore::Lua::ICity::lGetYield(lua_State*)+0xe7e780>
    0x2ca1847: lea    rcx,[rip+0x2686d4]        # 2f09f22 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x212>
    0x2ca184e: xor    edx,edx
    0x2ca1850: xor    r8d,r8d
    0x2ca1853: mov    rdi,rbx
    0x2ca1856: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca185b: lea    rdx,[rip+0x2686c1]        # 2f09f23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x213>
    0x2ca1862: mov    rdi,rbx
    0x2ca1865: mov    esi,ebp
    0x2ca1867: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca186c: mov    rsi,QWORD PTR [rip+0xe76445]        # 3b17cb8 <GameCore::Lua::ICity::lGetProperty(lua_State*)+0xe75dc8>
    0x2ca1873: lea    rcx,[rip+0x2685b4]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x2ca187a: xor    edx,edx
    0x2ca187c: xor    r8d,r8d
    0x2ca187f: mov    rdi,rbx
    0x2ca1882: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca1887: lea    rdx,[rip+0x2685a1]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2ca188e: mov    rdi,rbx
    0x2ca1891: mov    esi,ebp
    0x2ca1893: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca1898: mov    rsi,QWORD PTR [rip+0xe7ecb9]        # 3b20558 <GameCore::Lua::ICity::lSetProperty(lua_State*)+0xe7e638>
    0x2ca189f: lea    rcx,[rip+0x2d9920]        # 2f7b1c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f6>
    0x2ca18a6: xor    edx,edx
    0x2ca18a8: xor    r8d,r8d
    0x2ca18ab: mov    rdi,rbx
    0x2ca18ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca18b3: lea    rdx,[rip+0x2d990d]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2ca18ba: mov    rdi,rbx
    0x2ca18bd: mov    esi,ebp
    0x2ca18bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca18c4: mov    rsi,QWORD PTR [rip+0xe6daa5]        # 3b0f370 <GameCore::Lua::ICity::lGetProperties(lua_State*)+0xe6d3d0>
    0x2ca18cb: lea    rcx,[rip+0x268569]        # 2f09e3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12b>
    0x2ca18d2: xor    edx,edx
    0x2ca18d4: xor    r8d,r8d
    0x2ca18d7: mov    rdi,rbx
    0x2ca18da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca18df: lea    rdx,[rip+0x268556]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x2ca18e6: mov    rdi,rbx
    0x2ca18e9: mov    esi,ebp
    0x2ca18eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ca18f0: mov    rsi,QWORD PTR [rip+0xe752b1]        # 3b16ba8 <GameCore::Lua::ICity::lAttachModifierByID(lua_State*)+0xe74bb8>
    0x2ca18f7: lea    rcx,[rip+0x2d98d5]        # 2f7b1d3 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x403>
    0x2ca18fe: xor    edx,edx
    0x2ca1900: xor    r8d,r8d
    0x2ca1903: mov    rdi,rbx
    0x2ca1906: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca190b: lea    rdx,[rip+0x2d98c2]        # 2f7b1d4 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x404>
    0x2ca1912: mov    rdi,rbx
    0x2ca1915: mov    esi,ebp
    0x2ca1917: add    rsp,0x8
    0x2ca191b: pop    rbx
    0x2ca191c: pop    rbp
    0x2ca191d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ca1470";
}
// XP2 pending 0x2ca1460
void GameCore::Lua::ICity::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ca1460: jmp    1e7a630 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ca1460";
}
// XP2 pending 0x2ca12e0
const char * GameCore::Lua::ICity::GetTypeName() {
    /* XP2 assembly
    0x2ca12e0: lea    rax,[rip+0x2b1b9a]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x2ca12e7: ret
    */
    throw "TODO: reconstruct 0x2ca12e0";
}
// XP2 pending 0x2ca1970
int32 GameCore::Lua::ICity::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2ca1970: push   rbp
    0x2ca1971: push   rbx
    0x2ca1972: push   rax
    0x2ca1973: mov    rbx,rdi
    0x2ca1976: mov    ebp,0x1
    0x2ca197b: mov    esi,0x1
    0x2ca1980: mov    edx,0x1
    0x2ca1985: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca198a: test   rax,rax
    0x2ca198d: je     2ca19a3
    0x2ca198f: mov    rdi,rax
    0x2ca1992: call   1eab1c0 <GameCore::City::IInstance::GetX() const@plt>
    0x2ca1997: mov    rdi,rbx
    0x2ca199a: mov    esi,eax
    0x2ca199c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca19a1: jmp    2ca19a5
    0x2ca19a3: xor    ebp,ebp
    0x2ca19a5: mov    eax,ebp
    0x2ca19a7: add    rsp,0x8
    0x2ca19ab: pop    rbx
    0x2ca19ac: pop    rbp
    0x2ca19ad: ret
    */
    throw "TODO: reconstruct 0x2ca1970";
}
// XP2 pending 0x2ca19b0
int32 GameCore::Lua::ICity::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2ca19b0: push   rbp
    0x2ca19b1: push   rbx
    0x2ca19b2: push   rax
    0x2ca19b3: mov    rbx,rdi
    0x2ca19b6: mov    ebp,0x1
    0x2ca19bb: mov    esi,0x1
    0x2ca19c0: mov    edx,0x1
    0x2ca19c5: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca19ca: test   rax,rax
    0x2ca19cd: je     2ca19e3
    0x2ca19cf: mov    rdi,rax
    0x2ca19d2: call   1f2fb50 <GameCore::City::IInstance::GetY() const@plt>
    0x2ca19d7: mov    rdi,rbx
    0x2ca19da: mov    esi,eax
    0x2ca19dc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca19e1: jmp    2ca19e5
    0x2ca19e3: xor    ebp,ebp
    0x2ca19e5: mov    eax,ebp
    0x2ca19e7: add    rsp,0x8
    0x2ca19eb: pop    rbx
    0x2ca19ec: pop    rbp
    0x2ca19ed: ret
    */
    throw "TODO: reconstruct 0x2ca19b0";
}
// XP2 pending 0x2ca19f0
int32 GameCore::Lua::ICity::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2ca19f0: push   rbx
    0x2ca19f1: mov    rbx,rdi
    0x2ca19f4: mov    esi,0x1
    0x2ca19f9: mov    edx,0x1
    0x2ca19fe: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1a03: mov    rdi,rax
    0x2ca1a06: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2ca1a0b: mov    rdi,rbx
    0x2ca1a0e: mov    rsi,rax
    0x2ca1a11: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2ca1a16: mov    eax,0x1
    0x2ca1a1b: pop    rbx
    0x2ca1a1c: ret
    */
    throw "TODO: reconstruct 0x2ca19f0";
}
// XP2 pending 0x2ca1a20
int32 GameCore::Lua::ICity::lGetPlot(lua_State * L) {
    /* XP2 assembly
    0x2ca1a20: push   rbp
    0x2ca1a21: push   rbx
    0x2ca1a22: push   rax
    0x2ca1a23: mov    rbx,rdi
    0x2ca1a26: mov    ebp,0x1
    0x2ca1a2b: mov    esi,0x1
    0x2ca1a30: mov    edx,0x1
    0x2ca1a35: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1a3a: mov    rdi,rax
    0x2ca1a3d: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2ca1a42: test   rax,rax
    0x2ca1a45: je     2ca1a54
    0x2ca1a47: mov    rdi,rbx
    0x2ca1a4a: mov    rsi,rax
    0x2ca1a4d: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ca1a52: jmp    2ca1a56
    0x2ca1a54: xor    ebp,ebp
    0x2ca1a56: mov    eax,ebp
    0x2ca1a58: add    rsp,0x8
    0x2ca1a5c: pop    rbx
    0x2ca1a5d: pop    rbp
    0x2ca1a5e: ret
    */
    throw "TODO: reconstruct 0x2ca1a20";
}
// XP2 pending 0x2ca1930
int32 GameCore::Lua::ICity::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ca1930: push   rbp
    0x2ca1931: push   rbx
    0x2ca1932: push   rax
    0x2ca1933: mov    rbx,rdi
    0x2ca1936: mov    ebp,0x1
    0x2ca193b: mov    esi,0x1
    0x2ca1940: mov    edx,0x1
    0x2ca1945: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca194a: test   rax,rax
    0x2ca194d: je     2ca1963
    0x2ca194f: mov    rdi,rax
    0x2ca1952: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2ca1957: mov    rdi,rbx
    0x2ca195a: mov    esi,eax
    0x2ca195c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca1961: jmp    2ca1965
    0x2ca1963: xor    ebp,ebp
    0x2ca1965: mov    eax,ebp
    0x2ca1967: add    rsp,0x8
    0x2ca196b: pop    rbx
    0x2ca196c: pop    rbp
    0x2ca196d: ret
    */
    throw "TODO: reconstruct 0x2ca1930";
}
// XP2 pending 0x2ca1a60
int32 GameCore::Lua::ICity::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2ca1a60: push   rbp
    0x2ca1a61: push   rbx
    0x2ca1a62: push   rax
    0x2ca1a63: mov    rbx,rdi
    0x2ca1a66: mov    ebp,0x1
    0x2ca1a6b: mov    esi,0x1
    0x2ca1a70: mov    edx,0x1
    0x2ca1a75: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1a7a: test   rax,rax
    0x2ca1a7d: je     2ca1a93
    0x2ca1a7f: mov    rdi,rax
    0x2ca1a82: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2ca1a87: mov    rdi,rbx
    0x2ca1a8a: mov    esi,eax
    0x2ca1a8c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca1a91: jmp    2ca1a95
    0x2ca1a93: xor    ebp,ebp
    0x2ca1a95: mov    eax,ebp
    0x2ca1a97: add    rsp,0x8
    0x2ca1a9b: pop    rbx
    0x2ca1a9c: pop    rbp
    0x2ca1a9d: ret
    */
    throw "TODO: reconstruct 0x2ca1a60";
}
// XP2 pending 0x2ca1aa0
int32 GameCore::Lua::ICity::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x2ca1aa0: push   rbp
    0x2ca1aa1: push   rbx
    0x2ca1aa2: push   rax
    0x2ca1aa3: mov    rbx,rdi
    0x2ca1aa6: mov    ebp,0x1
    0x2ca1aab: mov    esi,0x1
    0x2ca1ab0: mov    edx,0x1
    0x2ca1ab5: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1aba: test   rax,rax
    0x2ca1abd: je     2ca1ad3
    0x2ca1abf: mov    rdi,rax
    0x2ca1ac2: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2ca1ac7: mov    rdi,rbx
    0x2ca1aca: mov    esi,eax
    0x2ca1acc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca1ad1: jmp    2ca1ad5
    0x2ca1ad3: xor    ebp,ebp
    0x2ca1ad5: mov    eax,ebp
    0x2ca1ad7: add    rsp,0x8
    0x2ca1adb: pop    rbx
    0x2ca1adc: pop    rbp
    0x2ca1add: ret
    */
    throw "TODO: reconstruct 0x2ca1aa0";
}
// XP2 pending 0x2ca2150
int32 GameCore::Lua::ICity::lGetPopulation(lua_State * L) {
    /* XP2 assembly
    0x2ca2150: mov    rsi,QWORD PTR [rip+0xe7b381]        # 3b1d4d8 <GameCore::City::Instance::GetPopulation() const+0x1b38918>
    0x2ca2157: xor    edx,edx
    0x2ca2159: jmp    1f02420 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ca2150";
}
// XP2 pending 0x2ca2160
int32 GameCore::Lua::ICity::lChangePopulation(lua_State * L) {
    /* XP2 assembly
    0x2ca2160: mov    rsi,QWORD PTR [rip+0xe67599]        # 3b09700 <GameCore::City::Instance::ChangePopulation(int)+0x1274a10>
    0x2ca2167: xor    edx,edx
    0x2ca2169: jmp    1ed02c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::City::Instance::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2ca2160";
}
// XP2 pending 0x2ca1ae0
int32 GameCore::Lua::ICity::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2ca1ae0: push   rbp
    0x2ca1ae1: push   rbx
    0x2ca1ae2: push   rax
    0x2ca1ae3: mov    rbx,rdi
    0x2ca1ae6: mov    esi,0x1
    0x2ca1aeb: mov    edx,0x1
    0x2ca1af0: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1af5: xor    ebp,ebp
    0x2ca1af7: test   rax,rax
    0x2ca1afa: je     2ca1b1a
    0x2ca1afc: mov    rcx,QWORD PTR [rax]
    0x2ca1aff: mov    rdi,rax
    0x2ca1b02: call   QWORD PTR [rcx+0x30]
    0x2ca1b05: test   rax,rax
    0x2ca1b08: je     2ca1b1a
    0x2ca1b0a: mov    rdi,rbx
    0x2ca1b0d: mov    rsi,rax
    0x2ca1b10: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ca1b15: mov    ebp,0x1
    0x2ca1b1a: mov    eax,ebp
    0x2ca1b1c: add    rsp,0x8
    0x2ca1b20: pop    rbx
    0x2ca1b21: pop    rbp
    0x2ca1b22: ret
    */
    throw "TODO: reconstruct 0x2ca1ae0";
}
// XP2 pending 0x2ca2170
int32 GameCore::Lua::ICity::lSetName(lua_State * L) {
    /* XP2 assembly
    0x2ca2170: mov    rsi,QWORD PTR [rip+0xe788e9]        # 3b1aa60 <GameCore::City::Instance::SetName(char const*)+0x1285f10>
    0x2ca2177: xor    edx,edx
    0x2ca2179: jmp    1f133a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>::BasicLuaMethod<char const*>(lua_State*, void (GameCore::City::Instance::*)(char const*))@plt>
    */
    throw "TODO: reconstruct 0x2ca2170";
}
// XP2 pending 0x2ca1b30
int32 GameCore::Lua::ICity::lGetBuildings(lua_State * L) {
    /* XP2 assembly
    0x2ca1b30: push   rbx
    0x2ca1b31: mov    rbx,rdi
    0x2ca1b34: mov    esi,0x1
    0x2ca1b39: mov    edx,0x1
    0x2ca1b3e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1b43: mov    rdi,rax
    0x2ca1b46: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2ca1b4b: mov    rdi,rbx
    0x2ca1b4e: mov    rsi,rax
    0x2ca1b51: call   1f607d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>::Push(lua_State*, GameCore::City::Buildings*)@plt>
    0x2ca1b56: mov    eax,0x1
    0x2ca1b5b: pop    rbx
    0x2ca1b5c: ret
    */
    throw "TODO: reconstruct 0x2ca1b30";
}
// XP2 pending 0x2ca1b60
int32 GameCore::Lua::ICity::lGetCitizens(lua_State * L) {
    /* XP2 assembly
    0x2ca1b60: push   rbx
    0x2ca1b61: mov    rbx,rdi
    0x2ca1b64: mov    esi,0x1
    0x2ca1b69: mov    edx,0x1
    0x2ca1b6e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1b73: mov    rdi,rax
    0x2ca1b76: call   1e05240 <GameCore::City::Instance::EditCitizens()@plt>
    0x2ca1b7b: mov    rdi,rbx
    0x2ca1b7e: mov    rsi,rax
    0x2ca1b81: call   1eb4390 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>::Push(lua_State*, GameCore::City::Citizens*)@plt>
    0x2ca1b86: mov    eax,0x1
    0x2ca1b8b: pop    rbx
    0x2ca1b8c: ret
    */
    throw "TODO: reconstruct 0x2ca1b60";
}
// XP2 pending 0x2ca1b90
int32 GameCore::Lua::ICity::lGetGrowth(lua_State * L) {
    /* XP2 assembly
    0x2ca1b90: push   rbx
    0x2ca1b91: mov    rbx,rdi
    0x2ca1b94: mov    esi,0x1
    0x2ca1b99: mov    edx,0x1
    0x2ca1b9e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1ba3: mov    rdi,rax
    0x2ca1ba6: call   1faab00 <GameCore::City::Instance::EditGrowth()@plt>
    0x2ca1bab: mov    rdi,rbx
    0x2ca1bae: mov    rsi,rax
    0x2ca1bb1: call   1e48330 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::Push(lua_State*, GameCore::City::Growth*)@plt>
    0x2ca1bb6: mov    eax,0x1
    0x2ca1bbb: pop    rbx
    0x2ca1bbc: ret
    */
    throw "TODO: reconstruct 0x2ca1b90";
}
// XP2 pending 0x2ca1bc0
int32 GameCore::Lua::ICity::lGetBuildQueue(lua_State * L) {
    /* XP2 assembly
    0x2ca1bc0: push   rbx
    0x2ca1bc1: mov    rbx,rdi
    0x2ca1bc4: mov    esi,0x1
    0x2ca1bc9: mov    edx,0x1
    0x2ca1bce: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1bd3: mov    rdi,rax
    0x2ca1bd6: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2ca1bdb: mov    rdi,rbx
    0x2ca1bde: mov    rsi,rax
    0x2ca1be1: call   1f87f10 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>::Push(lua_State*, GameCore::City::BuildQueue*)@plt>
    0x2ca1be6: mov    eax,0x1
    0x2ca1beb: pop    rbx
    0x2ca1bec: ret
    */
    throw "TODO: reconstruct 0x2ca1bc0";
}
// XP2 pending 0x2ca1bf0
int32 GameCore::Lua::ICity::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x2ca1bf0: push   rbx
    0x2ca1bf1: mov    rbx,rdi
    0x2ca1bf4: mov    esi,0x1
    0x2ca1bf9: mov    edx,0x1
    0x2ca1bfe: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1c03: mov    rdi,rax
    0x2ca1c06: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2ca1c0b: mov    rdi,rbx
    0x2ca1c0e: mov    rsi,rax
    0x2ca1c11: call   1eb5bf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityDistricts, GameCore::City::Districts>::Push(lua_State*, GameCore::City::Districts*)@plt>
    0x2ca1c16: mov    eax,0x1
    0x2ca1c1b: pop    rbx
    0x2ca1c1c: ret
    */
    throw "TODO: reconstruct 0x2ca1bf0";
}
// XP2 pending 0x2ca1c20
int32 GameCore::Lua::ICity::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca1c20: push   rbx
    0x2ca1c21: mov    rbx,rdi
    0x2ca1c24: mov    esi,0x1
    0x2ca1c29: mov    edx,0x1
    0x2ca1c2e: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1c33: mov    rdi,rax
    0x2ca1c36: call   1e59c80 <GameCore::City::Instance::EditReligion()@plt>
    0x2ca1c3b: mov    rdi,rbx
    0x2ca1c3e: mov    rsi,rax
    0x2ca1c41: call   1f32540 <GameCore::Lua::ScopedInstance<GameCore::Lua::ICityReligion, GameCore::City::Religion>::Push(lua_State*, GameCore::City::Religion*)@plt>
    0x2ca1c46: mov    eax,0x1
    0x2ca1c4b: pop    rbx
    0x2ca1c4c: ret
    */
    throw "TODO: reconstruct 0x2ca1c20";
}
// XP2 pending 0x2ca1c50
int32 GameCore::Lua::ICity::lGetOwnedPlots(lua_State * L) {
    /* XP2 assembly
    0x2ca1c50: push   rbp
    0x2ca1c51: push   r15
    0x2ca1c53: push   r14
    0x2ca1c55: push   r13
    0x2ca1c57: push   r12
    0x2ca1c59: push   rbx
    0x2ca1c5a: sub    rsp,0x18
    0x2ca1c5e: mov    rbx,rdi
    0x2ca1c61: mov    esi,0x1
    0x2ca1c66: mov    edx,0x1
    0x2ca1c6b: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1c70: mov    r14,rax
    0x2ca1c73: xor    ebp,ebp
    0x2ca1c75: xor    esi,esi
    0x2ca1c77: xor    edx,edx
    0x2ca1c79: mov    rdi,rbx
    0x2ca1c7c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca1c81: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x2ca1c86: mov    DWORD PTR [rsp+0x4],eax
    0x2ca1c8a: test   eax,eax
    0x2ca1c8c: jle    2ca1d0d
    0x2ca1c8e: xchg   ax,ax
    0x2ca1c90: mov    esi,ebp
    0x2ca1c92: lea    ebp,[rsi+0x1]
    0x2ca1c95: mov    rdi,r14
    0x2ca1c98: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x2ca1c9d: mov    r12,rax
    0x2ca1ca0: test   r12,r12
    0x2ca1ca3: je     2ca1cf0
    0x2ca1ca5: mov    rax,QWORD PTR [r12]
    0x2ca1ca9: mov    rdi,r12
    0x2ca1cac: call   QWORD PTR [rax+0x38]
    0x2ca1caf: lea    r13,[rsp+0x10]
    0x2ca1cb4: mov    rdi,r13
    0x2ca1cb7: mov    rsi,rax
    0x2ca1cba: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2ca1cbf: lea    r15,[rsp+0x8]
    0x2ca1cc4: mov    rdi,r15
    0x2ca1cc7: mov    rsi,r14
    0x2ca1cca: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2ca1ccf: mov    rdi,r13
    0x2ca1cd2: mov    rsi,r15
    0x2ca1cd5: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2ca1cda: test   al,al
    0x2ca1cdc: je     2ca1cf0
    0x2ca1cde: mov    rdi,rbx
    0x2ca1ce1: mov    rsi,r12
    0x2ca1ce4: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ca1ce9: jmp    2ca1cf8
    0x2ca1ceb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ca1cf0: mov    rdi,rbx
    0x2ca1cf3: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2ca1cf8: mov    esi,0xfffffffe
    0x2ca1cfd: mov    rdi,rbx
    0x2ca1d00: mov    edx,ebp
    0x2ca1d02: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ca1d07: cmp    DWORD PTR [rsp+0x4],ebp
    0x2ca1d0b: jne    2ca1c90
    0x2ca1d0d: mov    eax,0x1
    0x2ca1d12: add    rsp,0x18
    0x2ca1d16: pop    rbx
    0x2ca1d17: pop    r12
    0x2ca1d19: pop    r13
    0x2ca1d1b: pop    r14
    0x2ca1d1d: pop    r15
    0x2ca1d1f: pop    rbp
    0x2ca1d20: ret
    */
    throw "TODO: reconstruct 0x2ca1c50";
}
// XP2 pending 0x2ca1d30
int32 GameCore::Lua::ICity::lGetBuildingFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1d30: push   rbp
    0x2ca1d31: push   r14
    0x2ca1d33: push   rbx
    0x2ca1d34: mov    rbx,rdi
    0x2ca1d37: mov    esi,0x1
    0x2ca1d3c: mov    edx,0x1
    0x2ca1d41: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1d46: mov    r14,rax
    0x2ca1d49: mov    esi,0x2
    0x2ca1d4e: mov    rdi,rbx
    0x2ca1d51: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1d56: mov    ebp,eax
    0x2ca1d58: mov    rdi,r14
    0x2ca1d5b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2ca1d60: mov    rdi,rax
    0x2ca1d63: mov    esi,ebp
    0x2ca1d65: call   1f5ba10 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes) const@plt>
    0x2ca1d6a: movzx  esi,al
    0x2ca1d6d: mov    rdi,rbx
    0x2ca1d70: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca1d75: mov    eax,0x1
    0x2ca1d7a: pop    rbx
    0x2ca1d7b: pop    r14
    0x2ca1d7d: pop    rbp
    0x2ca1d7e: ret
    */
    throw "TODO: reconstruct 0x2ca1d30";
}
// XP2 pending 0x2ca1d80
int32 GameCore::Lua::ICity::lSetBuildingFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1d80: push   rbp
    0x2ca1d81: push   r14
    0x2ca1d83: push   rbx
    0x2ca1d84: mov    rbx,rdi
    0x2ca1d87: mov    esi,0x1
    0x2ca1d8c: mov    edx,0x1
    0x2ca1d91: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1d96: mov    r14,rax
    0x2ca1d99: mov    esi,0x2
    0x2ca1d9e: mov    rdi,rbx
    0x2ca1da1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1da6: mov    ebp,eax
    0x2ca1da8: mov    esi,0x3
    0x2ca1dad: mov    rdi,rbx
    0x2ca1db0: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca1db5: mov    ebx,eax
    0x2ca1db7: mov    rdi,r14
    0x2ca1dba: call   1e30f90 <GameCore::City::Instance::EditGold()@plt>
    0x2ca1dbf: movzx  edx,bl
    0x2ca1dc2: mov    rdi,rax
    0x2ca1dc5: mov    esi,ebp
    0x2ca1dc7: call   1f29210 <GameCore::City::Gold::SetBuildingFaithPurchaseEnabled(GameCore::BuildingTypes, bool)@plt>
    0x2ca1dcc: xor    eax,eax
    0x2ca1dce: pop    rbx
    0x2ca1dcf: pop    r14
    0x2ca1dd1: pop    rbp
    0x2ca1dd2: ret
    */
    throw "TODO: reconstruct 0x2ca1d80";
}
// XP2 pending 0x2ca1de0
int32 GameCore::Lua::ICity::lGetUnitFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1de0: push   rbp
    0x2ca1de1: push   r14
    0x2ca1de3: push   rbx
    0x2ca1de4: mov    rbx,rdi
    0x2ca1de7: mov    esi,0x1
    0x2ca1dec: mov    edx,0x1
    0x2ca1df1: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1df6: mov    r14,rax
    0x2ca1df9: mov    esi,0x2
    0x2ca1dfe: mov    rdi,rbx
    0x2ca1e01: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1e06: mov    ebp,eax
    0x2ca1e08: mov    rdi,r14
    0x2ca1e0b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2ca1e10: mov    rdi,rax
    0x2ca1e13: mov    esi,ebp
    0x2ca1e15: call   1e18dc0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes) const@plt>
    0x2ca1e1a: movzx  esi,al
    0x2ca1e1d: mov    rdi,rbx
    0x2ca1e20: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ca1e25: mov    eax,0x1
    0x2ca1e2a: pop    rbx
    0x2ca1e2b: pop    r14
    0x2ca1e2d: pop    rbp
    0x2ca1e2e: ret
    */
    throw "TODO: reconstruct 0x2ca1de0";
}
// XP2 pending 0x2ca1e30
int32 GameCore::Lua::ICity::lSetUnitFaithPurchaseEnabled(lua_State * L) {
    /* XP2 assembly
    0x2ca1e30: push   rbp
    0x2ca1e31: push   r14
    0x2ca1e33: push   rbx
    0x2ca1e34: mov    rbx,rdi
    0x2ca1e37: mov    esi,0x1
    0x2ca1e3c: mov    edx,0x1
    0x2ca1e41: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1e46: mov    r14,rax
    0x2ca1e49: mov    esi,0x2
    0x2ca1e4e: mov    rdi,rbx
    0x2ca1e51: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ca1e56: mov    ebp,eax
    0x2ca1e58: mov    esi,0x3
    0x2ca1e5d: mov    rdi,rbx
    0x2ca1e60: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ca1e65: mov    ebx,eax
    0x2ca1e67: mov    rdi,r14
    0x2ca1e6a: call   1e30f90 <GameCore::City::Instance::EditGold()@plt>
    0x2ca1e6f: movzx  edx,bl
    0x2ca1e72: mov    rdi,rax
    0x2ca1e75: mov    esi,ebp
    0x2ca1e77: call   1e035d0 <GameCore::City::Gold::SetUnitFaithPurchaseEnabled(GameCore::UnitTypes, bool)@plt>
    0x2ca1e7c: xor    eax,eax
    0x2ca1e7e: pop    rbx
    0x2ca1e7f: pop    r14
    0x2ca1e81: pop    rbp
    0x2ca1e82: ret
    */
    throw "TODO: reconstruct 0x2ca1e30";
}
// XP2 pending 0x2ca1e90
int32 GameCore::Lua::ICity::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2ca1e90: push   r15
    0x2ca1e92: push   r14
    0x2ca1e94: push   rbx
    0x2ca1e95: sub    rsp,0x10
    0x2ca1e99: mov    rbx,rdi
    0x2ca1e9c: mov    esi,0x1
    0x2ca1ea1: mov    edx,0x1
    0x2ca1ea6: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1eab: mov    r14,rax
    0x2ca1eae: mov    esi,0x2
    0x2ca1eb3: mov    rdi,rbx
    0x2ca1eb6: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ca1ebb: lea    r15,[rsp+0x8]
    0x2ca1ec0: mov    rdi,r15
    0x2ca1ec3: mov    rsi,r14
    0x2ca1ec6: mov    edx,eax
    0x2ca1ec8: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2ca1ecd: mov    rdi,r15
    0x2ca1ed0: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ca1ed5: cvtss2sd xmm0,xmm0
    0x2ca1ed9: mov    rdi,rbx
    0x2ca1edc: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ca1ee1: mov    eax,0x1
    0x2ca1ee6: add    rsp,0x10
    0x2ca1eea: pop    rbx
    0x2ca1eeb: pop    r14
    0x2ca1eed: pop    r15
    0x2ca1eef: ret
    */
    throw "TODO: reconstruct 0x2ca1e90";
}
// XP2 pending 0x2ca1ef0
int32 GameCore::Lua::ICity::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ca1ef0: push   rbx
    0x2ca1ef1: mov    rbx,rdi
    0x2ca1ef4: mov    esi,0x1
    0x2ca1ef9: mov    edx,0x1
    0x2ca1efe: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1f03: mov    rdi,rax
    0x2ca1f06: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x2ca1f0b: mov    esi,0x2
    0x2ca1f10: mov    rdi,rbx
    0x2ca1f13: mov    rdx,rax
    0x2ca1f16: pop    rbx
    0x2ca1f17: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x2ca1ef0";
}
// XP2 pending 0x2ca1f20
int32 GameCore::Lua::ICity::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ca1f20: push   r14
    0x2ca1f22: push   rbx
    0x2ca1f23: sub    rsp,0x18
    0x2ca1f27: mov    rbx,rdi
    0x2ca1f2a: mov    esi,0x1
    0x2ca1f2f: mov    edx,0x1
    0x2ca1f34: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1f39: mov    r14,rax
    0x2ca1f3c: mov    rdi,r14
    0x2ca1f3f: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x2ca1f44: lea    rcx,[rsp+0x4]
    0x2ca1f49: mov    esi,0x2
    0x2ca1f4e: mov    rdi,rbx
    0x2ca1f51: mov    rdx,rax
    0x2ca1f54: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2ca1f59: add    eax,0xfffffffd
    0x2ca1f5c: cmp    eax,0x1
    0x2ca1f5f: ja     2ca1f91
    0x2ca1f61: lea    rdi,[rsp+0x8]
    0x2ca1f66: mov    esi,0x30fbf8d2
    0x2ca1f6b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2ca1f70: lea    rbx,[rsp+0x10]
    0x2ca1f75: mov    rdi,rbx
    0x2ca1f78: mov    rsi,r14
    0x2ca1f7b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2ca1f80: mov    edx,DWORD PTR [rsp+0x4]
    0x2ca1f84: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ca1f89: mov    rsi,rbx
    0x2ca1f8c: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2ca1f91: xor    eax,eax
    0x2ca1f93: add    rsp,0x18
    0x2ca1f97: pop    rbx
    0x2ca1f98: pop    r14
    0x2ca1f9a: ret
    */
    throw "TODO: reconstruct 0x2ca1f20";
}
// XP2 pending 0x2ca1fa0
int32 GameCore::Lua::ICity::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x2ca1fa0: push   r15
    0x2ca1fa2: push   r14
    0x2ca1fa4: push   rbx
    0x2ca1fa5: mov    r15,rdi
    0x2ca1fa8: mov    esi,0x1
    0x2ca1fad: mov    edx,0x1
    0x2ca1fb2: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca1fb7: mov    rdi,rax
    0x2ca1fba: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x2ca1fbf: mov    r14,rax
    0x2ca1fc2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ca1fc7: mov    rbx,QWORD PTR [rax]
    0x2ca1fca: mov    ecx,0x1
    0x2ca1fcf: mov    rdi,rax
    0x2ca1fd2: mov    rsi,r15
    0x2ca1fd5: mov    rdx,r14
    0x2ca1fd8: call   QWORD PTR [rbx+0xa8]
    0x2ca1fde: mov    eax,0x1
    0x2ca1fe3: pop    rbx
    0x2ca1fe4: pop    r14
    0x2ca1fe6: pop    r15
    0x2ca1fe8: ret
    */
    throw "TODO: reconstruct 0x2ca1fa0";
}
// XP2 pending 0x2ca1ff0
int32 GameCore::Lua::ICity::lAttachModifierByID(lua_State * L) {
    /* XP2 assembly
    0x2ca1ff0: push   r15
    0x2ca1ff2: push   r14
    0x2ca1ff4: push   rbx
    0x2ca1ff5: sub    rsp,0x40
    0x2ca1ff9: mov    r15,rdi
    0x2ca1ffc: mov    esi,0x1
    0x2ca2001: mov    edx,0x1
    0x2ca2006: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ca200b: mov    r14,rax
    0x2ca200e: mov    esi,0x2
    0x2ca2013: mov    rdi,r15
    0x2ca2016: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ca201b: mov    rbx,rax
    0x2ca201e: xorps  xmm0,xmm0
    0x2ca2021: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2ca2026: mov    QWORD PTR [rsp+0x20],0x0
    0x2ca202f: mov    rdi,rbx
    0x2ca2032: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2ca2037: lea    rdi,[rsp+0x10]
    0x2ca203c: mov    rsi,rbx
    0x2ca203f: mov    rdx,rax
    0x2ca2042: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2ca2047: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2ca204c: mov    rdi,rax
    0x2ca204f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2ca2054: mov    rbx,rax
    0x2ca2057: test   rbx,rbx
    0x2ca205a: je     2ca20a3
    0x2ca205c: mov    rdi,rsp
    0x2ca205f: mov    rsi,r14
    0x2ca2062: call   1e19f20 <GameEffects::MakeObject(GameCore::City::Instance const*)@plt>
    0x2ca2067: mov    rdi,rbx
    0x2ca206a: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2ca206f: lea    rdi,[rsp+0x28]
    0x2ca2074: mov    rdx,rsp
    0x2ca2077: lea    rcx,[rsp+0x10]
    0x2ca207c: mov    r8d,0x1
    0x2ca2082: mov    rsi,rax
    0x2ca2085: call   1e18610 <GameEffects::ModifierSystem::AttachModifier(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, bool)@plt>
    0x2ca208a: cmp    DWORD PTR [rsp+0x28],0x0
    0x2ca208f: je     2ca20b2
    0x2ca2091: lea    rdi,[rsp+0x28]
    0x2ca2096: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2ca209b: mov    rdi,rsp
    0x2ca209e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2ca20a3: mov    esi,0xffffffff
    0x2ca20a8: mov    rdi,r15
    0x2ca20ab: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca20b0: jmp    2ca20d9
    0x2ca20b2: mov    rdi,QWORD PTR [rsp+0x30]
    0x2ca20b7: mov    rax,QWORD PTR [rdi]
    0x2ca20ba: call   QWORD PTR [rax+0x10]
    0x2ca20bd: mov    rdi,r15
    0x2ca20c0: mov    esi,eax
    0x2ca20c2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ca20c7: lea    rdi,[rsp+0x28]
    0x2ca20cc: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2ca20d1: mov    rdi,rsp
    0x2ca20d4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2ca20d9: lea    rdi,[rsp+0x10]
    0x2ca20de: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2ca20e3: mov    eax,0x1
    0x2ca20e8: add    rsp,0x40
    0x2ca20ec: pop    rbx
    0x2ca20ed: pop    r14
    0x2ca20ef: pop    r15
    0x2ca20f1: ret
    0x2ca20f2: mov    rbx,rax
    0x2ca20f5: lea    rdi,[rsp+0x28]
    0x2ca20fa: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2ca20ff: jmp    2ca2106
    0x2ca2101: jmp    2ca2110
    0x2ca2103: mov    rbx,rax
    0x2ca2106: mov    rdi,rsp
    0x2ca2109: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2ca210e: jmp    2ca2113
    0x2ca2110: mov    rbx,rax
    0x2ca2113: lea    rdi,[rsp+0x10]
    0x2ca2118: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2ca211d: mov    rdi,rbx
    0x2ca2120: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ca1ff0";
}
#endif // XP2 scaffold
