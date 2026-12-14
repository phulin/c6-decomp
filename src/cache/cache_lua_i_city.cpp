
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICity
// XP2 pending 0x2771d30
GameCore::Cache::Lua::ICity::ICity() {
    /* XP2 assembly
    0x2771d30: mov    rax,QWORD PTR [rip+0x1395869]        # 3b075a0 <vtable for GameCore::Cache::Lua::ICity+0x51510>
    0x2771d37: add    rax,0x10
    0x2771d3b: mov    QWORD PTR [rdi],rax
    0x2771d3e: ret
    */
    throw "TODO: reconstruct 0x2771d30";
}
// XP2 pending 0x2770fd0
void GameCore::Cache::Lua::ICity::Register(lua_State * L) {
    /* XP2 assembly
    0x2770fd0: push   r14
    0x2770fd2: push   rbx
    0x2770fd3: push   rax
    0x2770fd4: mov    r14,QWORD PTR [rip+0x13998bd]        # 3b0a898 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::ms_pkInitializer-0xf80c8>
    0x2770fdb: cmp    QWORD PTR [r14],0x0
    0x2770fdf: je     2770fe9
    0x2770fe1: add    rsp,0x8
    0x2770fe5: pop    rbx
    0x2770fe6: pop    r14
    0x2770fe8: ret
    0x2770fe9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2770fee: lea    rdx,[rip+0x798d6a]        # 2f09d5f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x4f>
    0x2770ff5: mov    edi,0x8
    0x2770ffa: mov    ecx,0x28
    0x2770fff: mov    r8d,0x33
    0x2771005: xor    r9d,r9d
    0x2771008: mov    esi,eax
    0x277100a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277100f: mov    rbx,rax
    0x2771012: mov    QWORD PTR [rbx],0x0
    0x2771019: mov    rdi,rbx
    0x277101c: call   1eba9a0 <GameCore::Cache::Lua::ICity::ICity()@plt>
    0x2771021: mov    rdi,QWORD PTR [r14]
    0x2771024: mov    QWORD PTR [r14],rbx
    0x2771027: test   rdi,rdi
    0x277102a: je     2770fe1
    0x277102c: add    rsp,0x8
    0x2771030: pop    rbx
    0x2771031: pop    r14
    0x2771033: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2770fd0";
}
// XP2 pending 0x2771050
void GameCore::Cache::Lua::ICity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2771050: push   rbp
    0x2771051: push   rbx
    0x2771052: push   rax
    0x2771053: mov    ebp,edx
    0x2771055: mov    rbx,rsi
    0x2771058: mov    rsi,QWORD PTR [rip+0x1396051]        # 3b070b0 <GameCore::Cache::Lua::ICity::lGetX(lua_State*)+0x1395360>
    0x277105f: lea    rcx,[rip+0x798d4b]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2771066: xor    edx,edx
    0x2771068: xor    r8d,r8d
    0x277106b: mov    rdi,rbx
    0x277106e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771073: lea    rdx,[rip+0x798d38]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x277107a: mov    rdi,rbx
    0x277107d: mov    esi,ebp
    0x277107f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771084: mov    rsi,QWORD PTR [rip+0x139d1f5]        # 3b0e280 <GameCore::Cache::Lua::ICity::lGetY(lua_State*)+0x139c520>
    0x277108b: lea    rcx,[rip+0x798d25]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2771092: xor    edx,edx
    0x2771094: xor    r8d,r8d
    0x2771097: mov    rdi,rbx
    0x277109a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277109f: lea    rdx,[rip+0x798d12]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x27710a6: mov    rdi,rbx
    0x27710a9: mov    esi,ebp
    0x27710ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27710b0: mov    rsi,QWORD PTR [rip+0x13a5721]        # 3b167d8 <GameCore::Cache::Lua::ICity::lGetLocation(lua_State*)+0x13a5168>
    0x27710b7: lea    rcx,[rip+0x798cff]        # 2f09dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xad>
    0x27710be: xor    edx,edx
    0x27710c0: xor    r8d,r8d
    0x27710c3: mov    rdi,rbx
    0x27710c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27710cb: lea    rdx,[rip+0x798cec]        # 2f09dbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xae>
    0x27710d2: mov    rdi,rbx
    0x27710d5: mov    esi,ebp
    0x27710d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27710dc: mov    rsi,QWORD PTR [rip+0x13aafad]        # 3b1c090 <GameCore::Cache::Lua::ICity::lGetID(lua_State*)+0x13aa320>
    0x27710e3: lea    rcx,[rip+0x798ce0]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x27710ea: xor    edx,edx
    0x27710ec: xor    r8d,r8d
    0x27710ef: mov    rdi,rbx
    0x27710f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27710f7: lea    rdx,[rip+0x798ccd]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x27710fe: mov    rdi,rbx
    0x2771101: mov    esi,ebp
    0x2771103: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771108: mov    rsi,QWORD PTR [rip+0x13a5e91]        # 3b16fa0 <GameCore::Cache::Lua::ICity::lGetDistrictID(lua_State*)+0x13a5220>
    0x277110f: lea    rcx,[rip+0x798cbb]        # 2f09dd1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xc1>
    0x2771116: xor    edx,edx
    0x2771118: xor    r8d,r8d
    0x277111b: mov    rdi,rbx
    0x277111e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771123: lea    rdx,[rip+0x798ca8]        # 2f09dd2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xc2>
    0x277112a: mov    rdi,rbx
    0x277112d: mov    esi,ebp
    0x277112f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771134: mov    rsi,QWORD PTR [rip+0x13a6215]        # 3b17350 <GameCore::Cache::Lua::ICity::lGetOwner(lua_State*)+0x13a55c0>
    0x277113b: lea    rcx,[rip+0x798c9e]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x2771142: xor    edx,edx
    0x2771144: xor    r8d,r8d
    0x2771147: mov    rdi,rbx
    0x277114a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277114f: lea    rdx,[rip+0x798c8b]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2771156: mov    rdi,rbx
    0x2771159: mov    esi,ebp
    0x277115b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771160: mov    rsi,QWORD PTR [rip+0x1398a49]        # 3b09bb0 <GameCore::Cache::Lua::ICity::lGetOriginalOwner(lua_State*)+0x1397e10>
    0x2771167: lea    rcx,[rip+0x798c7c]        # 2f09dea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xda>
    0x277116e: xor    edx,edx
    0x2771170: xor    r8d,r8d
    0x2771173: mov    rdi,rbx
    0x2771176: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277117b: lea    rdx,[rip+0x798c69]        # 2f09deb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xdb>
    0x2771182: mov    rdi,rbx
    0x2771185: mov    esi,ebp
    0x2771187: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277118c: mov    rsi,QWORD PTR [rip+0x13a1585]        # 3b12718 <GameCore::Cache::Lua::ICity::lGetOwnerBeforeOccupation(lua_State*)+0x13a0968>
    0x2771193: lea    rcx,[rip+0x798c62]        # 2f09dfc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xec>
    0x277119a: xor    edx,edx
    0x277119c: xor    r8d,r8d
    0x277119f: mov    rdi,rbx
    0x27711a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27711a7: lea    rdx,[rip+0x798c4f]        # 2f09dfd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xed>
    0x27711ae: mov    rdi,rbx
    0x27711b1: mov    esi,ebp
    0x27711b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27711b8: mov    rsi,QWORD PTR [rip+0x1396611]        # 3b077d0 <GameCore::Cache::Lua::ICity::lGetPopulation(lua_State*)+0x1395a10>
    0x27711bf: lea    rcx,[rip+0x798c50]        # 2f09e16 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x106>
    0x27711c6: xor    edx,edx
    0x27711c8: xor    r8d,r8d
    0x27711cb: mov    rdi,rbx
    0x27711ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27711d3: lea    rdx,[rip+0x798c3d]        # 2f09e17 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x107>
    0x27711da: mov    rdi,rbx
    0x27711dd: mov    esi,ebp
    0x27711df: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27711e4: mov    rsi,QWORD PTR [rip+0x13a8ca5]        # 3b19e90 <GameCore::Cache::Lua::ICity::lGetName(lua_State*)+0x13a87e0>
    0x27711eb: lea    rcx,[rip+0x798c33]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x27711f2: xor    edx,edx
    0x27711f4: xor    r8d,r8d
    0x27711f7: mov    rdi,rbx
    0x27711fa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27711ff: lea    rdx,[rip+0x798c20]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x2771206: mov    rdi,rbx
    0x2771209: mov    esi,ebp
    0x277120b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771210: mov    rsi,QWORD PTR [rip+0x13969f1]        # 3b07c08 <GameCore::Cache::Lua::ICity::lGetProperty(lua_State*)+0x1396528>
    0x2771217: lea    rcx,[rip+0x798c10]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x277121e: xor    edx,edx
    0x2771220: xor    r8d,r8d
    0x2771223: mov    rdi,rbx
    0x2771226: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277122b: lea    rdx,[rip+0x798bfd]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2771232: mov    rdi,rbx
    0x2771235: mov    esi,ebp
    0x2771237: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277123c: mov    rsi,QWORD PTR [rip+0x13af22d]        # 3b20470 <GameCore::Cache::Lua::ICity::lGetProperties(lua_State*)+0x13aecd0>
    0x2771243: lea    rcx,[rip+0x798bf1]        # 2f09e3b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12b>
    0x277124a: xor    edx,edx
    0x277124c: xor    r8d,r8d
    0x277124f: mov    rdi,rbx
    0x2771252: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771257: lea    rdx,[rip+0x798bde]        # 2f09e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x12c>
    0x277125e: mov    rdi,rbx
    0x2771261: mov    esi,ebp
    0x2771263: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771268: mov    rsi,QWORD PTR [rip+0x139a001]        # 3b0b270 <GameCore::Cache::Lua::ICity::lGetBuildings(lua_State*)+0x1399a80>
    0x277126f: lea    rcx,[rip+0x798bd4]        # 2f09e4a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x13a>
    0x2771276: xor    edx,edx
    0x2771278: xor    r8d,r8d
    0x277127b: mov    rdi,rbx
    0x277127e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771283: lea    rdx,[rip+0x798bc1]        # 2f09e4b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x13b>
    0x277128a: mov    rdi,rbx
    0x277128d: mov    esi,ebp
    0x277128f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771294: mov    rsi,QWORD PTR [rip+0x13950cd]        # 3b06368 <GameCore::Cache::Lua::ICity::lGetBuildQueue(lua_State*)+0x1394b48>
    0x277129b: lea    rcx,[rip+0x798bb6]        # 2f09e58 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x148>
    0x27712a2: xor    edx,edx
    0x27712a4: xor    r8d,r8d
    0x27712a7: mov    rdi,rbx
    0x27712aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27712af: lea    rdx,[rip+0x798ba3]        # 2f09e59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x149>
    0x27712b6: mov    rdi,rbx
    0x27712b9: mov    esi,ebp
    0x27712bb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27712c0: mov    rsi,QWORD PTR [rip+0x1395551]        # 3b06818 <GameCore::Cache::Lua::ICity::lGetCitizens(lua_State*)+0x1394fc8>
    0x27712c7: lea    rcx,[rip+0x798b99]        # 2f09e67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x157>
    0x27712ce: xor    edx,edx
    0x27712d0: xor    r8d,r8d
    0x27712d3: mov    rdi,rbx
    0x27712d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27712db: lea    rdx,[rip+0x798b86]        # 2f09e68 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x158>
    0x27712e2: mov    rdi,rbx
    0x27712e5: mov    esi,ebp
    0x27712e7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27712ec: mov    rsi,QWORD PTR [rip+0x13a70bd]        # 3b183b0 <GameCore::Cache::Lua::ICity::lGetDistricts(lua_State*)+0x13a6b30>
    0x27712f3: lea    rcx,[rip+0x798b7a]        # 2f09e74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x164>
    0x27712fa: xor    edx,edx
    0x27712fc: xor    r8d,r8d
    0x27712ff: mov    rdi,rbx
    0x2771302: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771307: lea    rdx,[rip+0x798b67]        # 2f09e75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x165>
    0x277130e: mov    rdi,rbx
    0x2771311: mov    esi,ebp
    0x2771313: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771318: mov    rsi,QWORD PTR [rip+0x13ac671]        # 3b1d990 <GameCore::Cache::Lua::ICity::lGetGold(lua_State*)+0x13ac0e0>
    0x277131f: lea    rcx,[rip+0x798b5c]        # 2f09e82 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x172>
    0x2771326: xor    edx,edx
    0x2771328: xor    r8d,r8d
    0x277132b: mov    rdi,rbx
    0x277132e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771333: lea    rdx,[rip+0x798b49]        # 2f09e83 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x173>
    0x277133a: mov    rdi,rbx
    0x277133d: mov    esi,ebp
    0x277133f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771344: mov    rsi,QWORD PTR [rip+0x139ee1d]        # 3b10168 <GameCore::Cache::Lua::ICity::lGetGrowth(lua_State*)+0x139e888>
    0x277134b: lea    rcx,[rip+0x798b39]        # 2f09e8b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x17b>
    0x2771352: xor    edx,edx
    0x2771354: xor    r8d,r8d
    0x2771357: mov    rdi,rbx
    0x277135a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277135f: lea    rdx,[rip+0x798b26]        # 2f09e8c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x17c>
    0x2771366: mov    rdi,rbx
    0x2771369: mov    esi,ebp
    0x277136b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771370: mov    rsi,QWORD PTR [rip+0x1396771]        # 3b07ae8 <GameCore::Cache::Lua::ICity::lGetCulture(lua_State*)+0x13961d8>
    0x2771377: lea    rcx,[rip+0x798b18]        # 2f09e96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x186>
    0x277137e: xor    edx,edx
    0x2771380: xor    r8d,r8d
    0x2771383: mov    rdi,rbx
    0x2771386: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277138b: lea    rdx,[rip+0x798b05]        # 2f09e97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x187>
    0x2771392: mov    rdi,rbx
    0x2771395: mov    esi,ebp
    0x2771397: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277139c: mov    rsi,QWORD PTR [rip+0x139f04d]        # 3b103f0 <GameCore::Cache::Lua::ICity::lGetReligion(lua_State*)+0x139eab0>
    0x27713a3: lea    rcx,[rip+0x798af8]        # 2f09ea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x192>
    0x27713aa: xor    edx,edx
    0x27713ac: xor    r8d,r8d
    0x27713af: mov    rdi,rbx
    0x27713b2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27713b7: lea    rdx,[rip+0x798ae5]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x27713be: mov    rdi,rbx
    0x27713c1: mov    esi,ebp
    0x27713c3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27713c8: mov    rsi,QWORD PTR [rip+0x13993e9]        # 3b0a7b8 <GameCore::Cache::Lua::ICity::lGetTrade(lua_State*)+0x1398e48>
    0x27713cf: lea    rcx,[rip+0x798ad9]        # 2f09eaf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x19f>
    0x27713d6: xor    edx,edx
    0x27713d8: xor    r8d,r8d
    0x27713db: mov    rdi,rbx
    0x27713de: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27713e3: lea    rdx,[rip+0x798ac6]        # 2f09eb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1a0>
    0x27713ea: mov    rdi,rbx
    0x27713ed: mov    esi,ebp
    0x27713ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27713f4: mov    rsi,QWORD PTR [rip+0x13a8985]        # 3b19d80 <GameCore::Cache::Lua::ICity::lGetCityAI(lua_State*)+0x13a83e0>
    0x27713fb: lea    rcx,[rip+0x798ab7]        # 2f09eb9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1a9>
    0x2771402: xor    edx,edx
    0x2771404: xor    r8d,r8d
    0x2771407: mov    rdi,rbx
    0x277140a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277140f: lea    rdx,[rip+0x798aa4]        # 2f09eba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1aa>
    0x2771416: mov    rdi,rbx
    0x2771419: mov    esi,ebp
    0x277141b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771420: mov    rsi,QWORD PTR [rip+0x13ac471]        # 3b1d898 <GameCore::Cache::Lua::ICity::lIsCapital(lua_State*)+0x13abac8>
    0x2771427: lea    rcx,[rip+0x798a96]        # 2f09ec4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1b4>
    0x277142e: xor    edx,edx
    0x2771430: xor    r8d,r8d
    0x2771433: mov    rdi,rbx
    0x2771436: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277143b: lea    rdx,[rip+0x798a83]        # 2f09ec5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1b5>
    0x2771442: mov    rdi,rbx
    0x2771445: mov    esi,ebp
    0x2771447: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277144c: mov    rsi,QWORD PTR [rip+0x13a4705]        # 3b15b58 <GameCore::Cache::Lua::ICity::lIsOriginalCapital(lua_State*)+0x13a3d78>
    0x2771453: lea    rcx,[rip+0x798a75]        # 2f09ecf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1bf>
    0x277145a: xor    edx,edx
    0x277145c: xor    r8d,r8d
    0x277145f: mov    rdi,rbx
    0x2771462: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771467: lea    rdx,[rip+0x798a62]        # 2f09ed0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1c0>
    0x277146e: mov    rdi,rbx
    0x2771471: mov    esi,ebp
    0x2771473: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771478: mov    rsi,QWORD PTR [rip+0x13af909]        # 3b20d88 <GameCore::Cache::Lua::ICity::lIsOccupied(lua_State*)+0x13aef98>
    0x277147f: lea    rcx,[rip+0x798a5c]        # 2f09ee2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1d2>
    0x2771486: xor    edx,edx
    0x2771488: xor    r8d,r8d
    0x277148b: mov    rdi,rbx
    0x277148e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771493: lea    rdx,[rip+0x798a49]        # 2f09ee3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1d3>
    0x277149a: mov    rdi,rbx
    0x277149d: mov    esi,ebp
    0x277149f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27714a4: mov    rsi,QWORD PTR [rip+0x13a540d]        # 3b168b8 <GameCore::Cache::Lua::ICity::lCanRaze(lua_State*)+0x13a4ab8>
    0x27714ab: lea    rcx,[rip+0x798a3c]        # 2f09eee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1de>
    0x27714b2: xor    edx,edx
    0x27714b4: xor    r8d,r8d
    0x27714b7: mov    rdi,rbx
    0x27714ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27714bf: lea    rdx,[rip+0x798a29]        # 2f09eef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1df>
    0x27714c6: mov    rdi,rbx
    0x27714c9: mov    esi,ebp
    0x27714cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27714d0: mov    rsi,QWORD PTR [rip+0x13aadf9]        # 3b1c2d0 <GameCore::Cache::Lua::ICity::lGetLastTransferType(lua_State*)+0x13aa900>
    0x27714d7: lea    rcx,[rip+0x798a19]        # 2f09ef7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1e7>
    0x27714de: xor    edx,edx
    0x27714e0: xor    r8d,r8d
    0x27714e3: mov    rdi,rbx
    0x27714e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27714eb: lea    rdx,[rip+0x798a06]        # 2f09ef8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1e8>
    0x27714f2: mov    rdi,rbx
    0x27714f5: mov    esi,ebp
    0x27714f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27714fc: mov    rsi,QWORD PTR [rip+0x13ac57d]        # 3b1da80 <GameCore::Cache::Lua::ICity::lGetJustConqueredFrom(lua_State*)+0x13abc70>
    0x2771503: lea    rcx,[rip+0x798a02]        # 2f09f0c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1fc>
    0x277150a: xor    edx,edx
    0x277150c: xor    r8d,r8d
    0x277150f: mov    rdi,rbx
    0x2771512: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771517: lea    rdx,[rip+0x7989ef]        # 2f09f0d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1fd>
    0x277151e: mov    rdi,rbx
    0x2771521: mov    esi,ebp
    0x2771523: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771528: mov    rsi,QWORD PTR [rip+0x13ada31]        # 3b1ef60 <GameCore::Cache::Lua::ICity::lGetYield(lua_State*)+0x13ad560>
    0x277152f: lea    rcx,[rip+0x7989ec]        # 2f09f22 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x212>
    0x2771536: xor    edx,edx
    0x2771538: xor    r8d,r8d
    0x277153b: mov    rdi,rbx
    0x277153e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2771543: lea    rdx,[rip+0x7989d9]        # 2f09f23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x213>
    0x277154a: mov    rdi,rbx
    0x277154d: mov    esi,ebp
    0x277154f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771554: mov    rsi,QWORD PTR [rip+0x139637d]        # 3b078d8 <GameCore::Cache::Lua::ICity::lGetYieldToolTip(lua_State*)+0x1395e78>
    0x277155b: lea    rcx,[rip+0x7989ca]        # 2f09f2c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x21c>
    0x2771562: xor    edx,edx
    0x2771564: xor    r8d,r8d
    0x2771567: mov    rdi,rbx
    0x277156a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277156f: lea    rdx,[rip+0x7989b7]        # 2f09f2d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x21d>
    0x2771576: mov    rdi,rbx
    0x2771579: mov    esi,ebp
    0x277157b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771580: mov    rsi,QWORD PTR [rip+0x13a5951]        # 3b16ed8 <GameCore::Cache::Lua::ICity::lGetBuildingYield(lua_State*)+0x13a53f8>
    0x2771587: lea    rcx,[rip+0x7989af]        # 2f09f3d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x22d>
    0x277158e: xor    edx,edx
    0x2771590: xor    r8d,r8d
    0x2771593: mov    rdi,rbx
    0x2771596: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277159b: lea    rdx,[rip+0x79899c]        # 2f09f3e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x22e>
    0x27715a2: mov    rdi,rbx
    0x27715a5: mov    esi,ebp
    0x27715a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27715ac: mov    rsi,QWORD PTR [rip+0x13b023d]        # 3b217f0 <GameCore::Cache::Lua::ICity::lGetBuildingPotentialYield(lua_State*)+0x13afc80>
    0x27715b3: lea    rcx,[rip+0x798995]        # 2f09f4f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x23f>
    0x27715ba: xor    edx,edx
    0x27715bc: xor    r8d,r8d
    0x27715bf: mov    rdi,rbx
    0x27715c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27715c7: lea    rdx,[rip+0x798982]        # 2f09f50 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x240>
    0x27715ce: mov    rdi,rbx
    0x27715d1: mov    esi,ebp
    0x27715d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27715d8: mov    rsi,QWORD PTR [rip+0x13a7f09]        # 3b194e8 <GameCore::Cache::Lua::ICity::lGetAmenityAdvice(lua_State*)+0x13a78d8>
    0x27715df: lea    rcx,[rip+0x798984]        # 2f09f6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x25a>
    0x27715e6: xor    edx,edx
    0x27715e8: xor    r8d,r8d
    0x27715eb: mov    rdi,rbx
    0x27715ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27715f3: lea    rdx,[rip+0x798971]        # 2f09f6b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x25b>
    0x27715fa: mov    rdi,rbx
    0x27715fd: mov    esi,ebp
    0x27715ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771604: mov    rsi,QWORD PTR [rip+0x13a9c35]        # 3b1b240 <GameCore::Cache::Lua::ICity::lGetHousingAdvice(lua_State*)+0x13a95c0>
    0x277160b: lea    rcx,[rip+0x79896a]        # 2f09f7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x26c>
    0x2771612: xor    edx,edx
    0x2771614: xor    r8d,r8d
    0x2771617: mov    rdi,rbx
    0x277161a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277161f: lea    rdx,[rip+0x798957]        # 2f09f7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x26d>
    0x2771626: mov    rdi,rbx
    0x2771629: mov    esi,ebp
    0x277162b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2771630: mov    rsi,QWORD PTR [rip+0x13a1cb1]        # 3b132e8 <GameCore::Cache::Lua::ICity::lGetComponentID(lua_State*)+0x13a15f8>
    0x2771637: lea    rcx,[rip+0x798950]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x277163e: xor    edx,edx
    0x2771640: xor    r8d,r8d
    0x2771643: mov    rdi,rbx
    0x2771646: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277164b: lea    rdx,[rip+0x79893d]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2771652: mov    rdi,rbx
    0x2771655: mov    esi,ebp
    0x2771657: add    rsp,0x8
    0x277165b: pop    rbx
    0x277165c: pop    rbp
    0x277165d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2771050";
}
// XP2 pending 0x2771040
void GameCore::Cache::Lua::ICity::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2771040: jmp    1f4e810 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2771040";
}
// XP2 pending 0x2770fc0
const char * GameCore::Cache::Lua::ICity::GetTypeName() {
    /* XP2 assembly
    0x2770fc0: lea    rax,[rip+0x798cb6]        # 2f09c7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x12d>
    0x2770fc7: ret
    */
    throw "TODO: reconstruct 0x2770fc0";
}
// XP2 pending 0x2771d50
int32 GameCore::Cache::Lua::ICity::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2771d50: mov    rsi,QWORD PTR [rip+0x13aaf81]        # 3b1ccd8 <GameCore::Cache::City::Instance::GetX() const+0x13a9318>
    0x2771d57: xor    edx,edx
    0x2771d59: jmp    1f4f920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771d50";
}
// XP2 pending 0x2771d60
int32 GameCore::Cache::Lua::ICity::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2771d60: mov    rsi,QWORD PTR [rip+0x139c8f9]        # 3b0e660 <GameCore::Cache::City::Instance::GetY() const+0x139ac90>
    0x2771d67: xor    edx,edx
    0x2771d69: jmp    1f4f920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771d60";
}
// XP2 pending 0x2771670
int32 GameCore::Cache::Lua::ICity::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2771670: push   r14
    0x2771672: push   rbx
    0x2771673: push   rax
    0x2771674: mov    rbx,rdi
    0x2771677: mov    esi,0x1
    0x277167c: mov    edx,0x1
    0x2771681: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771686: mov    r14,rsp
    0x2771689: mov    rdi,r14
    0x277168c: mov    rsi,rax
    0x277168f: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x2771694: mov    rdi,rbx
    0x2771697: mov    rsi,r14
    0x277169a: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x277169f: mov    eax,0x1
    0x27716a4: add    rsp,0x8
    0x27716a8: pop    rbx
    0x27716a9: pop    r14
    0x27716ab: ret
    */
    throw "TODO: reconstruct 0x2771670";
}
// XP2 pending 0x2771d70
int32 GameCore::Cache::Lua::ICity::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2771d70: mov    rsi,QWORD PTR [rip+0x1395d29]        # 3b07aa0 <GameCore::Cache::City::Instance::GetID() const+0x1394070>
    0x2771d77: xor    edx,edx
    0x2771d79: jmp    1fb77e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771d70";
}
// XP2 pending 0x2771cf0
int32 GameCore::Cache::Lua::ICity::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2771cf0: push   r14
    0x2771cf2: push   rbx
    0x2771cf3: push   rax
    0x2771cf4: mov    rbx,rdi
    0x2771cf7: mov    esi,0x1
    0x2771cfc: mov    edx,0x1
    0x2771d01: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771d06: mov    r14,rsp
    0x2771d09: mov    rdi,r14
    0x2771d0c: mov    rsi,rax
    0x2771d0f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2771d14: mov    rdi,rbx
    0x2771d17: mov    rsi,r14
    0x2771d1a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2771d1f: mov    eax,0x1
    0x2771d24: add    rsp,0x8
    0x2771d28: pop    rbx
    0x2771d29: pop    r14
    0x2771d2b: ret
    */
    throw "TODO: reconstruct 0x2771cf0";
}
// XP2 pending 0x2771d80
int32 GameCore::Cache::Lua::ICity::lGetDistrictID(lua_State * L) {
    /* XP2 assembly
    0x2771d80: mov    rsi,QWORD PTR [rip+0x13aa919]        # 3b1c6a0 <GameCore::Cache::City::Instance::GetDistrictID() const+0x1401a50>
    0x2771d87: xor    edx,edx
    0x2771d89: jmp    1fb77e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771d80";
}
// XP2 pending 0x2771d90
int32 GameCore::Cache::Lua::ICity::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2771d90: mov    rsi,QWORD PTR [rip+0x13ab829]        # 3b1d5c0 <GameCore::Cache::City::Instance::GetOwner() const+0x140f060>
    0x2771d97: xor    edx,edx
    0x2771d99: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771d90";
}
// XP2 pending 0x2771da0
int32 GameCore::Cache::Lua::ICity::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x2771da0: mov    rsi,QWORD PTR [rip+0x1396889]        # 3b08630 <GameCore::Cache::City::Instance::GetOriginalOwner() const+0x1394b90>
    0x2771da7: xor    edx,edx
    0x2771da9: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771da0";
}
// XP2 pending 0x2771db0
int32 GameCore::Cache::Lua::ICity::lGetOwnerBeforeOccupation(lua_State * L) {
    /* XP2 assembly
    0x2771db0: mov    rsi,QWORD PTR [rip+0x139b409]        # 3b0d1c0 <GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const+0x1399710>
    0x2771db7: xor    edx,edx
    0x2771db9: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771db0";
}
// XP2 pending 0x2771dc0
int32 GameCore::Cache::Lua::ICity::lGetPopulation(lua_State * L) {
    /* XP2 assembly
    0x2771dc0: mov    rsi,QWORD PTR [rip+0x13a5891]        # 3b17658 <GameCore::Cache::City::Instance::GetPopulation() const+0x13a3b98>
    0x2771dc7: xor    edx,edx
    0x2771dc9: jmp    1f4f920 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771dc0";
}
// XP2 pending 0x2771dd0
int32 GameCore::Cache::Lua::ICity::lIsCapital(lua_State * L) {
    /* XP2 assembly
    0x2771dd0: mov    rsi,QWORD PTR [rip+0x1394d69]        # 3b06b40 <GameCore::Cache::City::Instance::IsCapital() const+0x1393020>
    0x2771dd7: xor    edx,edx
    0x2771dd9: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771dd0";
}
// XP2 pending 0x2771de0
int32 GameCore::Cache::Lua::ICity::lIsOriginalCapital(lua_State * L) {
    /* XP2 assembly
    0x2771de0: mov    rsi,QWORD PTR [rip+0x13a54a1]        # 3b17288 <GameCore::Cache::City::Instance::IsOriginalCapital() const+0x13a3758>
    0x2771de7: xor    edx,edx
    0x2771de9: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771de0";
}
// XP2 pending 0x2771df0
int32 GameCore::Cache::Lua::ICity::lIsOccupied(lua_State * L) {
    /* XP2 assembly
    0x2771df0: mov    rsi,QWORD PTR [rip+0x1398391]        # 3b0a188 <GameCore::Cache::City::Instance::IsOccupied() const+0x1396648>
    0x2771df7: xor    edx,edx
    0x2771df9: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771df0";
}
// XP2 pending 0x2771e00
int32 GameCore::Cache::Lua::ICity::lCanRaze(lua_State * L) {
    /* XP2 assembly
    0x2771e00: mov    rsi,QWORD PTR [rip+0x13a47b1]        # 3b165b8 <GameCore::Cache::City::Instance::CanRaze() const+0x13fb458>
    0x2771e07: xor    edx,edx
    0x2771e09: jmp    1e3fc80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771e00";
}
// XP2 pending 0x2771e10
int32 GameCore::Cache::Lua::ICity::lGetJustConqueredFrom(lua_State * L) {
    /* XP2 assembly
    0x2771e10: mov    rsi,QWORD PTR [rip+0x1399251]        # 3b0b068 <GameCore::Cache::City::Instance::GetJustConqueredFrom() const+0x13efe78>
    0x2771e17: xor    edx,edx
    0x2771e19: jmp    1e04f20 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2771e10";
}
// XP2 pending 0x27719d0
int32 GameCore::Cache::Lua::ICity::lGetLastTransferType(lua_State * L) {
    /* XP2 assembly
    0x27719d0: push   rbx
    0x27719d1: mov    rbx,rdi
    0x27719d4: mov    esi,0x1
    0x27719d9: mov    edx,0x1
    0x27719de: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27719e3: mov    rdi,rax
    0x27719e6: call   1eafe80 <GameCore::Cache::City::Instance::GetLastTransferType() const@plt>
    0x27719eb: mov    rdi,rbx
    0x27719ee: mov    esi,eax
    0x27719f0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27719f5: mov    eax,0x1
    0x27719fa: pop    rbx
    0x27719fb: ret
    */
    throw "TODO: reconstruct 0x27719d0";
}
// XP2 pending 0x27717f0
int32 GameCore::Cache::Lua::ICity::lGetBuildings(lua_State * L) {
    /* XP2 assembly
    0x27717f0: push   rbx
    0x27717f1: mov    rbx,rdi
    0x27717f4: mov    esi,0x1
    0x27717f9: mov    edx,0x1
    0x27717fe: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771803: mov    rdi,rax
    0x2771806: call   1fb45f0 <GameCore::Cache::City::Instance::EditBuildings()@plt>
    0x277180b: mov    rdi,rbx
    0x277180e: mov    rsi,rax
    0x2771811: call   1efd6c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::Push(lua_State*, GameCore::Cache::City::Buildings*)@plt>
    0x2771816: mov    eax,0x1
    0x277181b: pop    rbx
    0x277181c: ret
    */
    throw "TODO: reconstruct 0x27717f0";
}
// XP2 pending 0x2771820
int32 GameCore::Cache::Lua::ICity::lGetBuildQueue(lua_State * L) {
    /* XP2 assembly
    0x2771820: push   rbx
    0x2771821: mov    rbx,rdi
    0x2771824: mov    esi,0x1
    0x2771829: mov    edx,0x1
    0x277182e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771833: mov    rdi,rax
    0x2771836: call   1e02a90 <GameCore::Cache::City::Instance::EditBuildQueue()@plt>
    0x277183b: mov    rdi,rbx
    0x277183e: mov    rsi,rax
    0x2771841: call   1f80450 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::Push(lua_State*, GameCore::Cache::City::BuildQueue*)@plt>
    0x2771846: mov    eax,0x1
    0x277184b: pop    rbx
    0x277184c: ret
    */
    throw "TODO: reconstruct 0x2771820";
}
// XP2 pending 0x2771850
int32 GameCore::Cache::Lua::ICity::lGetCitizens(lua_State * L) {
    /* XP2 assembly
    0x2771850: push   rbx
    0x2771851: mov    rbx,rdi
    0x2771854: mov    esi,0x1
    0x2771859: mov    edx,0x1
    0x277185e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771863: mov    rdi,rax
    0x2771866: call   1fa50b0 <GameCore::Cache::City::Instance::EditCitizens()@plt>
    0x277186b: mov    rdi,rbx
    0x277186e: mov    rsi,rax
    0x2771871: call   1e5d880 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>::Push(lua_State*, GameCore::Cache::City::Citizens*)@plt>
    0x2771876: mov    eax,0x1
    0x277187b: pop    rbx
    0x277187c: ret
    */
    throw "TODO: reconstruct 0x2771850";
}
// XP2 pending 0x2771880
int32 GameCore::Cache::Lua::ICity::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x2771880: push   rbx
    0x2771881: mov    rbx,rdi
    0x2771884: mov    esi,0x1
    0x2771889: mov    edx,0x1
    0x277188e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771893: mov    rdi,rax
    0x2771896: call   1fa7590 <GameCore::Cache::City::Instance::EditDistricts()@plt>
    0x277189b: mov    rdi,rbx
    0x277189e: mov    rsi,rax
    0x27718a1: call   1e996c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::Push(lua_State*, GameCore::Cache::City::Districts*)@plt>
    0x27718a6: mov    eax,0x1
    0x27718ab: pop    rbx
    0x27718ac: ret
    */
    throw "TODO: reconstruct 0x2771880";
}
// XP2 pending 0x27718b0
int32 GameCore::Cache::Lua::ICity::lGetGold(lua_State * L) {
    /* XP2 assembly
    0x27718b0: push   rbx
    0x27718b1: mov    rbx,rdi
    0x27718b4: mov    esi,0x1
    0x27718b9: mov    edx,0x1
    0x27718be: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27718c3: mov    rdi,rax
    0x27718c6: call   1f47500 <GameCore::Cache::City::Instance::EditGold()@plt>
    0x27718cb: mov    rdi,rbx
    0x27718ce: mov    rsi,rax
    0x27718d1: call   1fa5200 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>::Push(lua_State*, GameCore::Cache::City::Gold*)@plt>
    0x27718d6: mov    eax,0x1
    0x27718db: pop    rbx
    0x27718dc: ret
    */
    throw "TODO: reconstruct 0x27718b0";
}
// XP2 pending 0x27718e0
int32 GameCore::Cache::Lua::ICity::lGetGrowth(lua_State * L) {
    /* XP2 assembly
    0x27718e0: push   rbx
    0x27718e1: mov    rbx,rdi
    0x27718e4: mov    esi,0x1
    0x27718e9: mov    edx,0x1
    0x27718ee: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27718f3: mov    rdi,rax
    0x27718f6: call   1f3c580 <GameCore::Cache::City::Instance::EditGrowth()@plt>
    0x27718fb: mov    rdi,rbx
    0x27718fe: mov    rsi,rax
    0x2771901: call   1e02460 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::Push(lua_State*, GameCore::Cache::City::Growth*)@plt>
    0x2771906: mov    eax,0x1
    0x277190b: pop    rbx
    0x277190c: ret
    */
    throw "TODO: reconstruct 0x27718e0";
}
// XP2 pending 0x2771910
int32 GameCore::Cache::Lua::ICity::lGetCulture(lua_State * L) {
    /* XP2 assembly
    0x2771910: push   rbx
    0x2771911: mov    rbx,rdi
    0x2771914: mov    esi,0x1
    0x2771919: mov    edx,0x1
    0x277191e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771923: mov    rdi,rax
    0x2771926: call   1edc4d0 <GameCore::Cache::City::Instance::EditCulture()@plt>
    0x277192b: mov    rdi,rbx
    0x277192e: mov    rsi,rax
    0x2771931: call   1f2c5f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::Push(lua_State*, GameCore::Cache::City::Culture*)@plt>
    0x2771936: mov    eax,0x1
    0x277193b: pop    rbx
    0x277193c: ret
    */
    throw "TODO: reconstruct 0x2771910";
}
// XP2 pending 0x2771940
int32 GameCore::Cache::Lua::ICity::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2771940: push   rbx
    0x2771941: mov    rbx,rdi
    0x2771944: mov    esi,0x1
    0x2771949: mov    edx,0x1
    0x277194e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771953: mov    rdi,rax
    0x2771956: call   1eb3020 <GameCore::Cache::City::Instance::EditReligion()@plt>
    0x277195b: mov    rdi,rbx
    0x277195e: mov    rsi,rax
    0x2771961: call   1e296f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::Push(lua_State*, GameCore::Cache::City::Religion*)@plt>
    0x2771966: mov    eax,0x1
    0x277196b: pop    rbx
    0x277196c: ret
    */
    throw "TODO: reconstruct 0x2771940";
}
// XP2 pending 0x2771970
int32 GameCore::Cache::Lua::ICity::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x2771970: push   rbx
    0x2771971: mov    rbx,rdi
    0x2771974: mov    esi,0x1
    0x2771979: mov    edx,0x1
    0x277197e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771983: mov    rdi,rax
    0x2771986: call   1f11c70 <GameCore::Cache::City::Instance::EditTrade()@plt>
    0x277198b: mov    rdi,rbx
    0x277198e: mov    rsi,rax
    0x2771991: call   1ef1030 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>::Push(lua_State*, GameCore::Cache::City::Trade*)@plt>
    0x2771996: mov    eax,0x1
    0x277199b: pop    rbx
    0x277199c: ret
    */
    throw "TODO: reconstruct 0x2771970";
}
// XP2 pending 0x27719a0
int32 GameCore::Cache::Lua::ICity::lGetCityAI(lua_State * L) {
    /* XP2 assembly
    0x27719a0: push   rbx
    0x27719a1: mov    rbx,rdi
    0x27719a4: mov    esi,0x1
    0x27719a9: mov    edx,0x1
    0x27719ae: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27719b3: mov    rdi,rax
    0x27719b6: call   1f00e90 <GameCore::Cache::City::Instance::EditCityAi()@plt>
    0x27719bb: mov    rdi,rbx
    0x27719be: mov    rsi,rax
    0x27719c1: call   1e1d920 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::Push(lua_State*, GameCore::Cache::AI::CityBuild*)@plt>
    0x27719c6: mov    eax,0x1
    0x27719cb: pop    rbx
    0x27719cc: ret
    */
    throw "TODO: reconstruct 0x27719a0";
}
// XP2 pending 0x27716b0
int32 GameCore::Cache::Lua::ICity::lGetName(lua_State * L) {
    /* XP2 assembly
    0x27716b0: push   rbx
    0x27716b1: mov    rbx,rdi
    0x27716b4: mov    esi,0x1
    0x27716b9: mov    edx,0x1
    0x27716be: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27716c3: mov    rdi,rax
    0x27716c6: call   1ec8550 <GameCore::Cache::City::Instance::GetName() const@plt>
    0x27716cb: mov    rdi,rbx
    0x27716ce: mov    rsi,rax
    0x27716d1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27716d6: mov    eax,0x1
    0x27716db: pop    rbx
    0x27716dc: ret
    */
    throw "TODO: reconstruct 0x27716b0";
}
// XP2 pending 0x27716e0
int32 GameCore::Cache::Lua::ICity::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x27716e0: push   r15
    0x27716e2: push   r14
    0x27716e4: push   r12
    0x27716e6: push   rbx
    0x27716e7: push   rax
    0x27716e8: mov    r12,rdi
    0x27716eb: mov    esi,0x1
    0x27716f0: mov    edx,0x1
    0x27716f5: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27716fa: mov    rdi,rax
    0x27716fd: call   1f7b3b0 <GameCore::Cache::City::Instance::GetProperties() const@plt>
    0x2771702: mov    r14,rax
    0x2771705: mov    esi,0x2
    0x277170a: mov    rdi,r12
    0x277170d: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2771712: mov    esi,0x2
    0x2771717: mov    rdi,r12
    0x277171a: test   eax,eax
    0x277171c: je     2771754
    0x277171e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2771723: mov    esi,eax
    0x2771725: mov    rax,QWORD PTR [r14]
    0x2771728: mov    rdi,r14
    0x277172b: call   QWORD PTR [rax+0x60]
    0x277172e: mov    rbx,rax
    0x2771731: test   rbx,rbx
    0x2771734: je     277178a
    0x2771736: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x277173b: mov    rcx,QWORD PTR [rax]
    0x277173e: mov    rdi,rax
    0x2771741: mov    rsi,r12
    0x2771744: mov    rdx,rbx
    0x2771747: call   QWORD PTR [rcx+0xa0]
    0x277174d: mov    eax,0x1
    0x2771752: jmp    277178c
    0x2771754: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2771759: test   eax,eax
    0x277175b: je     2771798
    0x277175d: mov    esi,0x2
    0x2771762: mov    rdi,r12
    0x2771765: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x277176a: mov    r15,rax
    0x277176d: cmp    BYTE PTR [r15],0x0
    0x2771771: je     277178a
    0x2771773: mov    rax,QWORD PTR [r14]
    0x2771776: mov    rdi,r14
    0x2771779: call   QWORD PTR [rax+0x28]
    0x277177c: mov    rcx,QWORD PTR [rax]
    0x277177f: mov    rdi,rax
    0x2771782: mov    rsi,r15
    0x2771785: call   QWORD PTR [rcx+0x10]
    0x2771788: jmp    2771723
    0x277178a: xor    eax,eax
    0x277178c: add    rsp,0x8
    0x2771790: pop    rbx
    0x2771791: pop    r12
    0x2771793: pop    r14
    0x2771795: pop    r15
    0x2771797: ret
    0x2771798: xor    esi,esi
    0x277179a: jmp    2771725
    */
    throw "TODO: reconstruct 0x27716e0";
}
// XP2 pending 0x27717a0
int32 GameCore::Cache::Lua::ICity::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x27717a0: push   r15
    0x27717a2: push   r14
    0x27717a4: push   rbx
    0x27717a5: mov    r15,rdi
    0x27717a8: mov    esi,0x1
    0x27717ad: mov    edx,0x1
    0x27717b2: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27717b7: mov    rdi,rax
    0x27717ba: call   1f7b3b0 <GameCore::Cache::City::Instance::GetProperties() const@plt>
    0x27717bf: mov    r14,rax
    0x27717c2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27717c7: mov    rbx,QWORD PTR [rax]
    0x27717ca: mov    ecx,0x1
    0x27717cf: mov    rdi,rax
    0x27717d2: mov    rsi,r15
    0x27717d5: mov    rdx,r14
    0x27717d8: call   QWORD PTR [rbx+0xa8]
    0x27717de: mov    eax,0x1
    0x27717e3: pop    rbx
    0x27717e4: pop    r14
    0x27717e6: pop    r15
    0x27717e8: ret
    */
    throw "TODO: reconstruct 0x27717a0";
}
// XP2 pending 0x2771a00
int32 GameCore::Cache::Lua::ICity::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2771a00: push   r15
    0x2771a02: push   r14
    0x2771a04: push   rbx
    0x2771a05: sub    rsp,0x10
    0x2771a09: mov    rbx,rdi
    0x2771a0c: mov    esi,0x1
    0x2771a11: mov    edx,0x1
    0x2771a16: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771a1b: mov    r14,rax
    0x2771a1e: mov    esi,0x2
    0x2771a23: mov    rdi,rbx
    0x2771a26: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771a2b: lea    r15,[rsp+0x8]
    0x2771a30: mov    rdi,r15
    0x2771a33: mov    rsi,r14
    0x2771a36: mov    edx,eax
    0x2771a38: call   1e951a0 <GameCore::Cache::City::Instance::GetYield(unsigned int) const@plt>
    0x2771a3d: mov    rdi,r15
    0x2771a40: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2771a45: cvtss2sd xmm0,xmm0
    0x2771a49: mov    rdi,rbx
    0x2771a4c: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2771a51: mov    eax,0x1
    0x2771a56: add    rsp,0x10
    0x2771a5a: pop    rbx
    0x2771a5b: pop    r14
    0x2771a5d: pop    r15
    0x2771a5f: ret
    */
    throw "TODO: reconstruct 0x2771a00";
}
// XP2 pending 0x2771a60
int32 GameCore::Cache::Lua::ICity::lGetYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x2771a60: push   r14
    0x2771a62: push   rbx
    0x2771a63: sub    rsp,0x18
    0x2771a67: mov    r14,rdi
    0x2771a6a: mov    esi,0x1
    0x2771a6f: mov    edx,0x1
    0x2771a74: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771a79: mov    rbx,rax
    0x2771a7c: test   rbx,rbx
    0x2771a7f: je     2771ac1
    0x2771a81: mov    esi,0x2
    0x2771a86: mov    rdi,r14
    0x2771a89: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771a8e: mov    rdi,rsp
    0x2771a91: mov    rsi,rbx
    0x2771a94: mov    edx,eax
    0x2771a96: call   1fb73f0 <GameCore::Cache::City::Instance::GetYieldToolTip(unsigned int) const@plt>
    0x2771a9b: test   BYTE PTR [rsp],0x1
    0x2771a9f: lea    rsi,[rsp+0x1]
    0x2771aa4: cmovne rsi,QWORD PTR [rsp+0x10]
    0x2771aaa: mov    rdi,r14
    0x2771aad: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771ab2: mov    rdi,rsp
    0x2771ab5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771aba: mov    eax,0x1
    0x2771abf: jmp    2771ac3
    0x2771ac1: xor    eax,eax
    0x2771ac3: add    rsp,0x18
    0x2771ac7: pop    rbx
    0x2771ac8: pop    r14
    0x2771aca: ret
    0x2771acb: mov    rbx,rax
    0x2771ace: mov    rdi,rsp
    0x2771ad1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771ad6: mov    rdi,rbx
    0x2771ad9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2771a60";
}
// XP2 pending 0x2771ae0
int32 GameCore::Cache::Lua::ICity::lGetBuildingYield(lua_State * L) {
    /* XP2 assembly
    0x2771ae0: push   rbp
    0x2771ae1: push   r15
    0x2771ae3: push   r14
    0x2771ae5: push   r12
    0x2771ae7: push   rbx
    0x2771ae8: sub    rsp,0x10
    0x2771aec: mov    rbx,rdi
    0x2771aef: mov    r14d,0x1
    0x2771af5: mov    esi,0x1
    0x2771afa: mov    edx,0x1
    0x2771aff: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771b04: mov    rbp,rax
    0x2771b07: test   rbp,rbp
    0x2771b0a: je     2771b54
    0x2771b0c: mov    esi,0x2
    0x2771b11: mov    rdi,rbx
    0x2771b14: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771b19: mov    r15d,eax
    0x2771b1c: mov    esi,0x3
    0x2771b21: mov    rdi,rbx
    0x2771b24: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771b29: lea    r12,[rsp+0x8]
    0x2771b2e: mov    rdi,r12
    0x2771b31: mov    rsi,rbp
    0x2771b34: mov    edx,r15d
    0x2771b37: mov    ecx,eax
    0x2771b39: call   1e17e20 <GameCore::Cache::City::Instance::GetBuildingYield(unsigned int, unsigned int) const@plt>
    0x2771b3e: mov    rdi,r12
    0x2771b41: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2771b46: cvtss2sd xmm0,xmm0
    0x2771b4a: mov    rdi,rbx
    0x2771b4d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2771b52: jmp    2771b57
    0x2771b54: xor    r14d,r14d
    0x2771b57: mov    eax,r14d
    0x2771b5a: add    rsp,0x10
    0x2771b5e: pop    rbx
    0x2771b5f: pop    r12
    0x2771b61: pop    r14
    0x2771b63: pop    r15
    0x2771b65: pop    rbp
    0x2771b66: ret
    */
    throw "TODO: reconstruct 0x2771ae0";
}
// XP2 pending 0x2771b70
int32 GameCore::Cache::Lua::ICity::lGetBuildingPotentialYield(lua_State * L) {
    /* XP2 assembly
    0x2771b70: push   rbp
    0x2771b71: push   r15
    0x2771b73: push   r14
    0x2771b75: push   r13
    0x2771b77: push   r12
    0x2771b79: push   rbx
    0x2771b7a: push   rax
    0x2771b7b: mov    rbx,rdi
    0x2771b7e: mov    r14d,0x1
    0x2771b84: mov    esi,0x1
    0x2771b89: mov    edx,0x1
    0x2771b8e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771b93: mov    rbp,rax
    0x2771b96: test   rbp,rbp
    0x2771b99: je     2771bf6
    0x2771b9b: mov    esi,0x2
    0x2771ba0: mov    rdi,rbx
    0x2771ba3: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771ba8: mov    r15d,eax
    0x2771bab: mov    esi,0x3
    0x2771bb0: mov    rdi,rbx
    0x2771bb3: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2771bb8: mov    r12d,eax
    0x2771bbb: mov    esi,0x4
    0x2771bc0: mov    rdi,rbx
    0x2771bc3: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2771bc8: movzx  r8d,al
    0x2771bcc: mov    r13,rsp
    0x2771bcf: mov    rdi,r13
    0x2771bd2: mov    rsi,rbp
    0x2771bd5: mov    edx,r15d
    0x2771bd8: mov    ecx,r12d
    0x2771bdb: call   1e28a20 <GameCore::Cache::City::Instance::GetBuildingPotentialYield(unsigned int, unsigned int, bool) const@plt>
    0x2771be0: mov    rdi,r13
    0x2771be3: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2771be8: cvtss2sd xmm0,xmm0
    0x2771bec: mov    rdi,rbx
    0x2771bef: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2771bf4: jmp    2771bf9
    0x2771bf6: xor    r14d,r14d
    0x2771bf9: mov    eax,r14d
    0x2771bfc: add    rsp,0x8
    0x2771c00: pop    rbx
    0x2771c01: pop    r12
    0x2771c03: pop    r13
    0x2771c05: pop    r14
    0x2771c07: pop    r15
    0x2771c09: pop    rbp
    0x2771c0a: ret
    */
    throw "TODO: reconstruct 0x2771b70";
}
// XP2 pending 0x2771c10
int32 GameCore::Cache::Lua::ICity::lGetAmenityAdvice(lua_State * L) {
    /* XP2 assembly
    0x2771c10: push   rbx
    0x2771c11: sub    rsp,0x20
    0x2771c15: mov    rbx,rdi
    0x2771c18: mov    esi,0x1
    0x2771c1d: mov    edx,0x1
    0x2771c22: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771c27: lea    rdi,[rsp+0x8]
    0x2771c2c: mov    rsi,rax
    0x2771c2f: call   1f949c0 <GameCore::Cache::City::Instance::GetAmenityAdvice() const@plt>
    0x2771c34: test   BYTE PTR [rsp+0x8],0x1
    0x2771c39: lea    rsi,[rsp+0x9]
    0x2771c3e: cmovne rsi,QWORD PTR [rsp+0x18]
    0x2771c44: mov    rdi,rbx
    0x2771c47: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771c4c: lea    rdi,[rsp+0x8]
    0x2771c51: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771c56: mov    eax,0x1
    0x2771c5b: add    rsp,0x20
    0x2771c5f: pop    rbx
    0x2771c60: ret
    0x2771c61: mov    rbx,rax
    0x2771c64: lea    rdi,[rsp+0x8]
    0x2771c69: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771c6e: mov    rdi,rbx
    0x2771c71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2771c10";
}
// XP2 pending 0x2771c80
int32 GameCore::Cache::Lua::ICity::lGetHousingAdvice(lua_State * L) {
    /* XP2 assembly
    0x2771c80: push   rbx
    0x2771c81: sub    rsp,0x20
    0x2771c85: mov    rbx,rdi
    0x2771c88: mov    esi,0x1
    0x2771c8d: mov    edx,0x1
    0x2771c92: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2771c97: lea    rdi,[rsp+0x8]
    0x2771c9c: mov    rsi,rax
    0x2771c9f: call   1f61e70 <GameCore::Cache::City::Instance::GetHousingAdvice() const@plt>
    0x2771ca4: test   BYTE PTR [rsp+0x8],0x1
    0x2771ca9: lea    rsi,[rsp+0x9]
    0x2771cae: cmovne rsi,QWORD PTR [rsp+0x18]
    0x2771cb4: mov    rdi,rbx
    0x2771cb7: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2771cbc: lea    rdi,[rsp+0x8]
    0x2771cc1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771cc6: mov    eax,0x1
    0x2771ccb: add    rsp,0x20
    0x2771ccf: pop    rbx
    0x2771cd0: ret
    0x2771cd1: mov    rbx,rax
    0x2771cd4: lea    rdi,[rsp+0x8]
    0x2771cd9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2771cde: mov    rdi,rbx
    0x2771ce1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2771c80";
}
#endif // XP2 scaffold
