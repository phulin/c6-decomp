
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayer
// XP2 pending 0x2cd32b0
GameCore::Lua::IPlayer::IPlayer() {
    /* XP2 assembly
    0x2cd32b0: mov    rax,QWORD PTR [rip+0xe4e6d1]        # 3b21988 <vtable for GameCore::Lua::IPlayer+0x2e6b8>
    0x2cd32b7: add    rax,0x10
    0x2cd32bb: mov    QWORD PTR [rdi],rax
    0x2cd32be: ret
    */
    throw "TODO: reconstruct 0x2cd32b0";
}
// XP2 pending 0x2cd1aa0
void GameCore::Lua::IPlayer::Register(lua_State * L) {
    /* XP2 assembly
    0x2cd1aa0: push   r15
    0x2cd1aa2: push   r14
    0x2cd1aa4: push   rbx
    0x2cd1aa5: mov    r14,rdi
    0x2cd1aa8: mov    r15,QWORD PTR [rip+0xe4c171]        # 3b1dc20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xe9548>
    0x2cd1aaf: cmp    QWORD PTR [r15],0x0
    0x2cd1ab3: jne    2cd1afd
    0x2cd1ab5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cd1aba: lea    rdx,[rip+0x2afc92]        # 2f81753 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xf93>
    0x2cd1ac1: mov    edi,0x8
    0x2cd1ac6: mov    ecx,0x4f
    0x2cd1acb: mov    r8d,0x33
    0x2cd1ad1: xor    r9d,r9d
    0x2cd1ad4: mov    esi,eax
    0x2cd1ad6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cd1adb: mov    rbx,rax
    0x2cd1ade: mov    QWORD PTR [rbx],0x0
    0x2cd1ae5: mov    rdi,rbx
    0x2cd1ae8: call   1f852a0 <GameCore::Lua::IPlayer::IPlayer()@plt>
    0x2cd1aed: mov    rdi,QWORD PTR [r15]
    0x2cd1af0: mov    QWORD PTR [r15],rbx
    0x2cd1af3: test   rdi,rdi
    0x2cd1af6: je     2cd1afd
    0x2cd1af8: call   1e79f60 <operator delete(void*)@plt>
    0x2cd1afd: mov    rsi,QWORD PTR [rip+0xe42d14]        # 3b14818 <GameCore::Lua::IPlayer::pRegister(lua_State*)+0xe42cf8>
    0x2cd1b04: xor    edx,edx
    0x2cd1b06: mov    rdi,r14
    0x2cd1b09: pop    rbx
    0x2cd1b0a: pop    r14
    0x2cd1b0c: pop    r15
    0x2cd1b0e: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cd1aa0";
}
// XP2 pending 0x2cd1d00
void GameCore::Lua::IPlayer::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd1d00: push   rbp
    0x2cd1d01: push   rbx
    0x2cd1d02: push   rax
    0x2cd1d03: mov    ebp,edx
    0x2cd1d05: mov    rbx,rsi
    0x2cd1d08: mov    rsi,QWORD PTR [rip+0xe3ad71]        # 3b0ca80 <GameCore::Lua::IPlayer::lGetID(lua_State*)+0xe3a550>
    0x2cd1d0f: lea    rcx,[rip+0x2380b4]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2cd1d16: xor    edx,edx
    0x2cd1d18: xor    r8d,r8d
    0x2cd1d1b: mov    rdi,rbx
    0x2cd1d1e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1d23: lea    rdx,[rip+0x2380a1]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2cd1d2a: mov    rdi,rbx
    0x2cd1d2d: mov    esi,ebp
    0x2cd1d2f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1d34: mov    rsi,QWORD PTR [rip+0xe449c5]        # 3b16700 <GameCore::Lua::IPlayer::lGetComponentID(lua_State*)+0xe441a0>
    0x2cd1d3b: lea    rcx,[rip+0x23824c]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x2cd1d42: xor    edx,edx
    0x2cd1d44: xor    r8d,r8d
    0x2cd1d47: mov    rdi,rbx
    0x2cd1d4a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1d4f: lea    rdx,[rip+0x238239]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2cd1d56: mov    rdi,rbx
    0x2cd1d59: mov    esi,ebp
    0x2cd1d5b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1d60: mov    rsi,QWORD PTR [rip+0xe35f81]        # 3b07ce8 <GameCore::Lua::IPlayer::lGetTeam(lua_State*)+0xe35748>
    0x2cd1d67: lea    rcx,[rip+0x23e307]        # 2f10075 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xb5>
    0x2cd1d6e: xor    edx,edx
    0x2cd1d70: xor    r8d,r8d
    0x2cd1d73: mov    rdi,rbx
    0x2cd1d76: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1d7b: lea    rdx,[rip+0x23e2f4]        # 2f10076 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xb6>
    0x2cd1d82: mov    rdi,rbx
    0x2cd1d85: mov    esi,ebp
    0x2cd1d87: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1d8c: mov    rsi,QWORD PTR [rip+0xe36ced]        # 3b08a80 <GameCore::Lua::IPlayer::lGetCities(lua_State*)+0xe364b0>
    0x2cd1d93: lea    rcx,[rip+0x23e3da]        # 2f10174 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1b4>
    0x2cd1d9a: xor    edx,edx
    0x2cd1d9c: xor    r8d,r8d
    0x2cd1d9f: mov    rdi,rbx
    0x2cd1da2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1da7: lea    rdx,[rip+0x23e3c7]        # 2f10175 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1b5>
    0x2cd1dae: mov    rdi,rbx
    0x2cd1db1: mov    esi,ebp
    0x2cd1db3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1db8: mov    rsi,QWORD PTR [rip+0xe3b4d1]        # 3b0d290 <GameCore::Lua::IPlayer::lGetDistricts(lua_State*)+0xe3ac90>
    0x2cd1dbf: lea    rcx,[rip+0x2380ae]        # 2f09e74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x164>
    0x2cd1dc6: xor    edx,edx
    0x2cd1dc8: xor    r8d,r8d
    0x2cd1dcb: mov    rdi,rbx
    0x2cd1dce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1dd3: lea    rdx,[rip+0x23809b]        # 2f09e75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x165>
    0x2cd1dda: mov    rdi,rbx
    0x2cd1ddd: mov    esi,ebp
    0x2cd1ddf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1de4: mov    rsi,QWORD PTR [rip+0xe4caad]        # 3b1e898 <GameCore::Lua::IPlayer::lGetUnits(lua_State*)+0xe4c268>
    0x2cd1deb: lea    rcx,[rip+0x23e3c2]        # 2f101b4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1f4>
    0x2cd1df2: xor    edx,edx
    0x2cd1df4: xor    r8d,r8d
    0x2cd1df7: mov    rdi,rbx
    0x2cd1dfa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1dff: lea    rdx,[rip+0x23e3af]        # 2f101b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1f5>
    0x2cd1e06: mov    rdi,rbx
    0x2cd1e09: mov    esi,ebp
    0x2cd1e0b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1e10: mov    rsi,QWORD PTR [rip+0xe4a6a9]        # 3b1c4c0 <GameCore::Lua::IPlayer::lGetTechs(lua_State*)+0xe49e60>
    0x2cd1e17: lea    rcx,[rip+0x23e2fd]        # 2f1011b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x15b>
    0x2cd1e1e: xor    edx,edx
    0x2cd1e20: xor    r8d,r8d
    0x2cd1e23: mov    rdi,rbx
    0x2cd1e26: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1e2b: lea    rdx,[rip+0x23e2ea]        # 2f1011c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x15c>
    0x2cd1e32: mov    rdi,rbx
    0x2cd1e35: mov    esi,ebp
    0x2cd1e37: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1e3c: mov    rsi,QWORD PTR [rip+0xe494fd]        # 3b1b340 <GameCore::Lua::IPlayer::lGetTrade(lua_State*)+0xe48cb0>
    0x2cd1e43: lea    rcx,[rip+0x238065]        # 2f09eaf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x19f>
    0x2cd1e4a: xor    edx,edx
    0x2cd1e4c: xor    r8d,r8d
    0x2cd1e4f: mov    rdi,rbx
    0x2cd1e52: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1e57: lea    rdx,[rip+0x238052]        # 2f09eb0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x1a0>
    0x2cd1e5e: mov    rdi,rbx
    0x2cd1e61: mov    esi,ebp
    0x2cd1e63: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1e68: mov    rsi,QWORD PTR [rip+0xe4db69]        # 3b1f9d8 <GameCore::Lua::IPlayer::lGetStats(lua_State*)+0xe4d318>
    0x2cd1e6f: lea    rcx,[rip+0x23e362]        # 2f101d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x218>
    0x2cd1e76: xor    edx,edx
    0x2cd1e78: xor    r8d,r8d
    0x2cd1e7b: mov    rdi,rbx
    0x2cd1e7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1e83: lea    rdx,[rip+0x23e34f]        # 2f101d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x219>
    0x2cd1e8a: mov    rdi,rbx
    0x2cd1e8d: mov    esi,ebp
    0x2cd1e8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1e94: mov    rsi,QWORD PTR [rip+0xe37a0d]        # 3b098a8 <GameCore::Lua::IPlayer::lGetTreasury(lua_State*)+0xe371b8>
    0x2cd1e9b: lea    rcx,[rip+0x23e2c5]        # 2f10167 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1a7>
    0x2cd1ea2: xor    edx,edx
    0x2cd1ea4: xor    r8d,r8d
    0x2cd1ea7: mov    rdi,rbx
    0x2cd1eaa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1eaf: lea    rdx,[rip+0x23e2b2]        # 2f10168 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1a8>
    0x2cd1eb6: mov    rdi,rbx
    0x2cd1eb9: mov    esi,ebp
    0x2cd1ebb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1ec0: mov    rsi,QWORD PTR [rip+0xe4e289]        # 3b20150 <GameCore::Lua::IPlayer::lGetCulture(lua_State*)+0xe4da30>
    0x2cd1ec7: lea    rcx,[rip+0x237fc8]        # 2f09e96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x186>
    0x2cd1ece: xor    edx,edx
    0x2cd1ed0: xor    r8d,r8d
    0x2cd1ed3: mov    rdi,rbx
    0x2cd1ed6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1edb: lea    rdx,[rip+0x237fb5]        # 2f09e97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x187>
    0x2cd1ee2: mov    rdi,rbx
    0x2cd1ee5: mov    esi,ebp
    0x2cd1ee7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1eec: mov    rsi,QWORD PTR [rip+0xe424a5]        # 3b14398 <GameCore::Lua::IPlayer::lGetDiplomacy(lua_State*)+0xe41c48>
    0x2cd1ef3: lea    rcx,[rip+0x23e239]        # 2f10133 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x173>
    0x2cd1efa: xor    edx,edx
    0x2cd1efc: xor    r8d,r8d
    0x2cd1eff: mov    rdi,rbx
    0x2cd1f02: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1f07: lea    rdx,[rip+0x23e226]        # 2f10134 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x174>
    0x2cd1f0e: mov    rdi,rbx
    0x2cd1f11: mov    esi,ebp
    0x2cd1f13: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1f18: mov    rsi,QWORD PTR [rip+0xe47d51]        # 3b19c70 <GameCore::Lua::IPlayer::lGetReligion(lua_State*)+0xe474f0>
    0x2cd1f1f: lea    rcx,[rip+0x237f7c]        # 2f09ea2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x192>
    0x2cd1f26: xor    edx,edx
    0x2cd1f28: xor    r8d,r8d
    0x2cd1f2b: mov    rdi,rbx
    0x2cd1f2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1f33: lea    rdx,[rip+0x237f69]        # 2f09ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x193>
    0x2cd1f3a: mov    rdi,rbx
    0x2cd1f3d: mov    esi,ebp
    0x2cd1f3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1f44: mov    rsi,QWORD PTR [rip+0xe369cd]        # 3b08918 <GameCore::Lua::IPlayer::lGetResources(lua_State*)+0xe36168>
    0x2cd1f4b: lea    rcx,[rip+0x23e1d3]        # 2f10125 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x165>
    0x2cd1f52: xor    edx,edx
    0x2cd1f54: xor    r8d,r8d
    0x2cd1f57: mov    rdi,rbx
    0x2cd1f5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1f5f: lea    rdx,[rip+0x23e1c0]        # 2f10126 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x166>
    0x2cd1f66: mov    rdi,rbx
    0x2cd1f69: mov    esi,ebp
    0x2cd1f6b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1f70: mov    rsi,QWORD PTR [rip+0xe46411]        # 3b18388 <GameCore::Lua::IPlayer::lGetGreatPeoplePoints(lua_State*)+0xe45ba8>
    0x2cd1f77: lea    rcx,[rip+0x23e201]        # 2f1017f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1bf>
    0x2cd1f7e: xor    edx,edx
    0x2cd1f80: xor    r8d,r8d
    0x2cd1f83: mov    rdi,rbx
    0x2cd1f86: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1f8b: lea    rdx,[rip+0x23e1ee]        # 2f10180 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1c0>
    0x2cd1f92: mov    rdi,rbx
    0x2cd1f95: mov    esi,ebp
    0x2cd1f97: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1f9c: mov    rsi,QWORD PTR [rip+0xe4ac4d]        # 3b1cbf0 <GameCore::Lua::IPlayer::lGetInfluence(lua_State*)+0xe4a3e0>
    0x2cd1fa3: lea    rcx,[rip+0x23e1eb]        # 2f10195 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1d5>
    0x2cd1faa: xor    edx,edx
    0x2cd1fac: xor    r8d,r8d
    0x2cd1faf: mov    rdi,rbx
    0x2cd1fb2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1fb7: lea    rdx,[rip+0x23e1d8]        # 2f10196 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1d6>
    0x2cd1fbe: mov    rdi,rbx
    0x2cd1fc1: mov    esi,ebp
    0x2cd1fc3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1fc8: mov    rsi,QWORD PTR [rip+0xe3f509]        # 3b114d8 <GameCore::Lua::IPlayer::lGetEras(lua_State*)+0xe3ec98>
    0x2cd1fcf: lea    rcx,[rip+0x2af7c9]        # 2f8179f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfdf>
    0x2cd1fd6: xor    edx,edx
    0x2cd1fd8: xor    r8d,r8d
    0x2cd1fdb: mov    rdi,rbx
    0x2cd1fde: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd1fe3: lea    rdx,[rip+0x2af7b6]        # 2f817a0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfe0>
    0x2cd1fea: mov    rdi,rbx
    0x2cd1fed: mov    esi,ebp
    0x2cd1fef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd1ff4: mov    rsi,QWORD PTR [rip+0xe3fec5]        # 3b11ec0 <GameCore::Lua::IPlayer::lGetAi_Diplomacy(lua_State*)+0xe3f650>
    0x2cd1ffb: lea    rcx,[rip+0x2af7a6]        # 2f817a8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfe8>
    0x2cd2002: xor    edx,edx
    0x2cd2004: xor    r8d,r8d
    0x2cd2007: mov    rdi,rbx
    0x2cd200a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd200f: lea    rdx,[rip+0x2af793]        # 2f817a9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfe9>
    0x2cd2016: mov    rdi,rbx
    0x2cd2019: mov    esi,ebp
    0x2cd201b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2020: mov    rsi,QWORD PTR [rip+0xe34b41]        # 3b06b68 <GameCore::Lua::IPlayer::lGetAi_Military(lua_State*)+0xe342c8>
    0x2cd2027: lea    rcx,[rip+0x2af78b]        # 2f817b9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xff9>
    0x2cd202e: xor    edx,edx
    0x2cd2030: xor    r8d,r8d
    0x2cd2033: mov    rdi,rbx
    0x2cd2036: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd203b: lea    rdx,[rip+0x2af778]        # 2f817ba <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xffa>
    0x2cd2042: mov    rdi,rbx
    0x2cd2045: mov    esi,ebp
    0x2cd2047: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd204c: mov    rsi,QWORD PTR [rip+0xe397bd]        # 3b0b810 <GameCore::Lua::IPlayer::lGetAi_Religion(lua_State*)+0xe38f40>
    0x2cd2053: lea    rcx,[rip+0x2af76f]        # 2f817c9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1009>
    0x2cd205a: xor    edx,edx
    0x2cd205c: xor    r8d,r8d
    0x2cd205f: mov    rdi,rbx
    0x2cd2062: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2067: lea    rdx,[rip+0x2af75c]        # 2f817ca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x100a>
    0x2cd206e: mov    rdi,rbx
    0x2cd2071: mov    esi,ebp
    0x2cd2073: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2078: mov    rsi,QWORD PTR [rip+0xe36719]        # 3b08798 <GameCore::Lua::IPlayer::lGetStartingPlot(lua_State*)+0xe35e98>
    0x2cd207f: lea    rcx,[rip+0x2af753]        # 2f817d9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1019>
    0x2cd2086: xor    edx,edx
    0x2cd2088: xor    r8d,r8d
    0x2cd208b: mov    rdi,rbx
    0x2cd208e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2093: lea    rdx,[rip+0x2af740]        # 2f817da <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x101a>
    0x2cd209a: mov    rdi,rbx
    0x2cd209d: mov    esi,ebp
    0x2cd209f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd20a4: mov    rsi,QWORD PTR [rip+0xe3506d]        # 3b07118 <GameCore::Lua::IPlayer::lSetStartingPlot(lua_State*)+0xe347b8>
    0x2cd20ab: lea    rcx,[rip+0x2af738]        # 2f817ea <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x102a>
    0x2cd20b2: xor    edx,edx
    0x2cd20b4: xor    r8d,r8d
    0x2cd20b7: mov    rdi,rbx
    0x2cd20ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd20bf: lea    rdx,[rip+0x2af725]        # 2f817eb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x102b>
    0x2cd20c6: mov    rdi,rbx
    0x2cd20c9: mov    esi,ebp
    0x2cd20cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd20d0: mov    rsi,QWORD PTR [rip+0xe49391]        # 3b1b468 <GameCore::Lua::IPlayer::lIsInitialized(lua_State*)+0xe48a98>
    0x2cd20d7: lea    rcx,[rip+0x2af71d]        # 2f817fb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x103b>
    0x2cd20de: xor    edx,edx
    0x2cd20e0: xor    r8d,r8d
    0x2cd20e3: mov    rdi,rbx
    0x2cd20e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd20eb: lea    rdx,[rip+0x2af70a]        # 2f817fc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x103c>
    0x2cd20f2: mov    rdi,rbx
    0x2cd20f5: mov    esi,ebp
    0x2cd20f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd20fc: mov    rsi,QWORD PTR [rip+0xe35b9d]        # 3b07ca0 <GameCore::Lua::IPlayer::lIsHuman(lua_State*)+0xe352a0>
    0x2cd2103: lea    rcx,[rip+0x23df98]        # 2f100a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe2>
    0x2cd210a: xor    edx,edx
    0x2cd210c: xor    r8d,r8d
    0x2cd210f: mov    rdi,rbx
    0x2cd2112: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2117: lea    rdx,[rip+0x23df85]        # 2f100a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xe3>
    0x2cd211e: mov    rdi,rbx
    0x2cd2121: mov    esi,ebp
    0x2cd2123: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2128: mov    rsi,QWORD PTR [rip+0xe4eff1]        # 3b21120 <GameCore::Lua::IPlayer::lIsBarbarian(lua_State*)+0xe4e6f0>
    0x2cd212f: lea    rcx,[rip+0x23df96]        # 2f100cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x10c>
    0x2cd2136: xor    edx,edx
    0x2cd2138: xor    r8d,r8d
    0x2cd213b: mov    rdi,rbx
    0x2cd213e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2143: lea    rdx,[rip+0x23df83]        # 2f100cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x10d>
    0x2cd214a: mov    rdi,rbx
    0x2cd214d: mov    esi,ebp
    0x2cd214f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2154: mov    rsi,QWORD PTR [rip+0xe4b8b5]        # 3b1da10 <GameCore::Lua::IPlayer::lIsTurnActive(lua_State*)+0xe4afb0>
    0x2cd215b: lea    rcx,[rip+0x23df85]        # 2f100e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x127>
    0x2cd2162: xor    edx,edx
    0x2cd2164: xor    r8d,r8d
    0x2cd2167: mov    rdi,rbx
    0x2cd216a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd216f: lea    rdx,[rip+0x29067a]        # 2f627f0 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x210>
    0x2cd2176: mov    rdi,rbx
    0x2cd2179: mov    esi,ebp
    0x2cd217b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2180: mov    rsi,QWORD PTR [rip+0xe4efd1]        # 3b21158 <GameCore::Lua::IPlayer::lIsTurnActiveComplete(lua_State*)+0xe4e6c8>
    0x2cd2187: lea    rcx,[rip+0x23df67]        # 2f100f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x135>
    0x2cd218e: xor    edx,edx
    0x2cd2190: xor    r8d,r8d
    0x2cd2193: mov    rdi,rbx
    0x2cd2196: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd219b: lea    rdx,[rip+0x23df54]        # 2f100f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x136>
    0x2cd21a2: mov    rdi,rbx
    0x2cd21a5: mov    esi,ebp
    0x2cd21a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd21ac: mov    rsi,QWORD PTR [rip+0xe40745]        # 3b128f8 <GameCore::Lua::IPlayer::lIsAlive(lua_State*)+0xe3fe38>
    0x2cd21b3: lea    rcx,[rip+0x23def7]        # 2f100b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xf1>
    0x2cd21ba: xor    edx,edx
    0x2cd21bc: xor    r8d,r8d
    0x2cd21bf: mov    rdi,rbx
    0x2cd21c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd21c7: lea    rdx,[rip+0x290607]        # 2f627d5 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x1f5>
    0x2cd21ce: mov    rdi,rbx
    0x2cd21d1: mov    esi,ebp
    0x2cd21d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd21d8: mov    rsi,QWORD PTR [rip+0xe438f1]        # 3b15ad0 <GameCore::Lua::IPlayer::lWasEverAlive(lua_State*)+0xe42fe0>
    0x2cd21df: lea    rcx,[rip+0x23def3]        # 2f100d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x119>
    0x2cd21e6: xor    edx,edx
    0x2cd21e8: xor    r8d,r8d
    0x2cd21eb: mov    rdi,rbx
    0x2cd21ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd21f3: lea    rdx,[rip+0x2905e6]        # 2f627e0 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x200>
    0x2cd21fa: mov    rdi,rbx
    0x2cd21fd: mov    esi,ebp
    0x2cd21ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2204: mov    rsi,QWORD PTR [rip+0xe48e15]        # 3b1b020 <GameCore::Lua::IPlayer::lIsMajor(lua_State*)+0xe48500>
    0x2cd220b: lea    rcx,[rip+0x23dea8]        # 2f100ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xfa>
    0x2cd2212: xor    edx,edx
    0x2cd2214: xor    r8d,r8d
    0x2cd2217: mov    rdi,rbx
    0x2cd221a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd221f: lea    rdx,[rip+0x23de95]        # 2f100bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xfb>
    0x2cd2226: mov    rdi,rbx
    0x2cd2229: mov    esi,ebp
    0x2cd222b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2230: mov    rsi,QWORD PTR [rip+0xe488b9]        # 3b1aaf0 <GameCore::Lua::IPlayer::lGetScore(lua_State*)+0xe47fa0>
    0x2cd2237: lea    rcx,[rip+0x23de40]        # 2f1007e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xbe>
    0x2cd223e: xor    edx,edx
    0x2cd2240: xor    r8d,r8d
    0x2cd2243: mov    rdi,rbx
    0x2cd2246: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd224b: lea    rdx,[rip+0x23de2d]        # 2f1007f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xbf>
    0x2cd2252: mov    rdi,rbx
    0x2cd2255: mov    esi,ebp
    0x2cd2257: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd225c: mov    rsi,QWORD PTR [rip+0xe39d1d]        # 3b0bf80 <GameCore::Lua::IPlayer::lGetEra(lua_State*)+0xe39400>
    0x2cd2263: lea    rcx,[rip+0x23de30]        # 2f1009a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xda>
    0x2cd226a: xor    edx,edx
    0x2cd226c: xor    r8d,r8d
    0x2cd226f: mov    rdi,rbx
    0x2cd2272: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2277: lea    rdx,[rip+0x23de1d]        # 2f1009b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xdb>
    0x2cd227e: mov    rdi,rbx
    0x2cd2281: mov    esi,ebp
    0x2cd2283: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2288: mov    rsi,QWORD PTR [rip+0xe3b231]        # 3b0d4c0 <GameCore::Lua::IPlayer::lGrantYield(lua_State*)+0xe3a910>
    0x2cd228f: lea    rcx,[rip+0x2af574]        # 2f8180a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x104a>
    0x2cd2296: xor    edx,edx
    0x2cd2298: xor    r8d,r8d
    0x2cd229b: mov    rdi,rbx
    0x2cd229e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd22a3: lea    rdx,[rip+0x2af561]        # 2f8180b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x104b>
    0x2cd22aa: mov    rdi,rbx
    0x2cd22ad: mov    esi,ebp
    0x2cd22af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd22b4: mov    rsi,QWORD PTR [rip+0xe37b25]        # 3b09de0 <GameCore::Lua::IPlayer::lGrantWMDs(lua_State*)+0xe371d0>
    0x2cd22bb: lea    rcx,[rip+0x2af554]        # 2f81816 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1056>
    0x2cd22c2: xor    edx,edx
    0x2cd22c4: xor    r8d,r8d
    0x2cd22c7: mov    rdi,rbx
    0x2cd22ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd22cf: lea    rdx,[rip+0x2af541]        # 2f81817 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1057>
    0x2cd22d6: mov    rdi,rbx
    0x2cd22d9: mov    esi,ebp
    0x2cd22db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd22e0: mov    rsi,QWORD PTR [rip+0xe45b29]        # 3b17e10 <GameCore::Lua::IPlayer::lGetWMDs(lua_State*)+0xe451b0>
    0x2cd22e7: lea    rcx,[rip+0x23ded0]        # 2f101be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1fe>
    0x2cd22ee: xor    edx,edx
    0x2cd22f0: xor    r8d,r8d
    0x2cd22f3: mov    rdi,rbx
    0x2cd22f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd22fb: lea    rdx,[rip+0x23debd]        # 2f101bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x1ff>
    0x2cd2302: mov    rdi,rbx
    0x2cd2305: mov    esi,ebp
    0x2cd2307: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd230c: mov    rsi,QWORD PTR [rip+0xe3d51d]        # 3b0f830 <GameCore::Lua::IPlayer::lGetScoringScenario1(lua_State*)+0xe3cba0>
    0x2cd2313: lea    rcx,[rip+0x2af507]        # 2f81821 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1061>
    0x2cd231a: xor    edx,edx
    0x2cd231c: xor    r8d,r8d
    0x2cd231f: mov    rdi,rbx
    0x2cd2322: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2327: lea    rdx,[rip+0x2af4f4]        # 2f81822 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1062>
    0x2cd232e: mov    rdi,rbx
    0x2cd2331: mov    esi,ebp
    0x2cd2333: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2338: mov    rsi,QWORD PTR [rip+0xe40da1]        # 3b130e0 <GameCore::Lua::IPlayer::lGetScoringScenario2(lua_State*)+0xe40420>
    0x2cd233f: lea    rcx,[rip+0x2af4f0]        # 2f81836 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1076>
    0x2cd2346: xor    edx,edx
    0x2cd2348: xor    r8d,r8d
    0x2cd234b: mov    rdi,rbx
    0x2cd234e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2353: lea    rdx,[rip+0x2af4dd]        # 2f81837 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1077>
    0x2cd235a: mov    rdi,rbx
    0x2cd235d: mov    esi,ebp
    0x2cd235f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2364: mov    rsi,QWORD PTR [rip+0xe4b5e5]        # 3b1d950 <GameCore::Lua::IPlayer::lGetScoringScenario3(lua_State*)+0xe4ac60>
    0x2cd236b: lea    rcx,[rip+0x2af4d9]        # 2f8184b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x108b>
    0x2cd2372: xor    edx,edx
    0x2cd2374: xor    r8d,r8d
    0x2cd2377: mov    rdi,rbx
    0x2cd237a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd237f: lea    rdx,[rip+0x2af4c6]        # 2f8184c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x108c>
    0x2cd2386: mov    rdi,rbx
    0x2cd2389: mov    esi,ebp
    0x2cd238b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2390: mov    rsi,QWORD PTR [rip+0xe36171]        # 3b08508 <GameCore::Lua::IPlayer::lChangeScoringScenario1(lua_State*)+0xe357e8>
    0x2cd2397: lea    rcx,[rip+0x2af4c2]        # 2f81860 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10a0>
    0x2cd239e: xor    edx,edx
    0x2cd23a0: xor    r8d,r8d
    0x2cd23a3: mov    rdi,rbx
    0x2cd23a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd23ab: lea    rdx,[rip+0x2af4af]        # 2f81861 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10a1>
    0x2cd23b2: mov    rdi,rbx
    0x2cd23b5: mov    esi,ebp
    0x2cd23b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd23bc: mov    rsi,QWORD PTR [rip+0xe383ad]        # 3b0a770 <GameCore::Lua::IPlayer::lChangeScoringScenario2(lua_State*)+0xe37a10>
    0x2cd23c3: lea    rcx,[rip+0x2af4ae]        # 2f81878 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10b8>
    0x2cd23ca: xor    edx,edx
    0x2cd23cc: xor    r8d,r8d
    0x2cd23cf: mov    rdi,rbx
    0x2cd23d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd23d7: lea    rdx,[rip+0x2af49b]        # 2f81879 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10b9>
    0x2cd23de: mov    rdi,rbx
    0x2cd23e1: mov    esi,ebp
    0x2cd23e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd23e8: mov    rsi,QWORD PTR [rip+0xe4b781]        # 3b1db70 <GameCore::Lua::IPlayer::lChangeScoringScenario3(lua_State*)+0xe4add0>
    0x2cd23ef: lea    rcx,[rip+0x2af49a]        # 2f81890 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10d0>
    0x2cd23f6: xor    edx,edx
    0x2cd23f8: xor    r8d,r8d
    0x2cd23fb: mov    rdi,rbx
    0x2cd23fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2403: lea    rdx,[rip+0x2af487]        # 2f81891 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10d1>
    0x2cd240a: mov    rdi,rbx
    0x2cd240d: mov    esi,ebp
    0x2cd240f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2414: mov    rsi,QWORD PTR [rip+0xe3405d]        # 3b06478 <GameCore::Lua::IPlayer::lSetScoringScenario1(lua_State*)+0xe33698>
    0x2cd241b: lea    rcx,[rip+0x2af486]        # 2f818a8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10e8>
    0x2cd2422: xor    edx,edx
    0x2cd2424: xor    r8d,r8d
    0x2cd2427: mov    rdi,rbx
    0x2cd242a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd242f: lea    rdx,[rip+0x2af473]        # 2f818a9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10e9>
    0x2cd2436: mov    rdi,rbx
    0x2cd2439: mov    esi,ebp
    0x2cd243b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2440: mov    rsi,QWORD PTR [rip+0xe34421]        # 3b06868 <GameCore::Lua::IPlayer::lSetScoringScenario2(lua_State*)+0xe33a38>
    0x2cd2447: lea    rcx,[rip+0x2af46f]        # 2f818bd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10fd>
    0x2cd244e: xor    edx,edx
    0x2cd2450: xor    r8d,r8d
    0x2cd2453: mov    rdi,rbx
    0x2cd2456: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd245b: lea    rdx,[rip+0x2af45c]        # 2f818be <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10fe>
    0x2cd2462: mov    rdi,rbx
    0x2cd2465: mov    esi,ebp
    0x2cd2467: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd246c: mov    rsi,QWORD PTR [rip+0xe383d5]        # 3b0a848 <GameCore::Lua::IPlayer::lSetScoringScenario3(lua_State*)+0xe379c8>
    0x2cd2473: lea    rcx,[rip+0x2af458]        # 2f818d2 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1112>
    0x2cd247a: xor    edx,edx
    0x2cd247c: xor    r8d,r8d
    0x2cd247f: mov    rdi,rbx
    0x2cd2482: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd2487: lea    rdx,[rip+0x2af445]        # 2f818d3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1113>
    0x2cd248e: mov    rdi,rbx
    0x2cd2491: mov    esi,ebp
    0x2cd2493: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd2498: mov    rsi,QWORD PTR [rip+0xe3afe9]        # 3b0d488 <GameCore::Lua::IPlayer::lGetProperty(lua_State*)+0xe3a5b8>
    0x2cd249f: lea    rcx,[rip+0x237988]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x2cd24a6: xor    edx,edx
    0x2cd24a8: xor    r8d,r8d
    0x2cd24ab: mov    rdi,rbx
    0x2cd24ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd24b3: lea    rdx,[rip+0x237975]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2cd24ba: mov    rdi,rbx
    0x2cd24bd: mov    esi,ebp
    0x2cd24bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd24c4: mov    rsi,QWORD PTR [rip+0xe47335]        # 3b19800 <GameCore::Lua::IPlayer::lSetProperty(lua_State*)+0xe46900>
    0x2cd24cb: lea    rcx,[rip+0x2a8cf4]        # 2f7b1c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f6>
    0x2cd24d2: xor    edx,edx
    0x2cd24d4: xor    r8d,r8d
    0x2cd24d7: mov    rdi,rbx
    0x2cd24da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd24df: lea    rdx,[rip+0x2a8ce1]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2cd24e6: mov    rdi,rbx
    0x2cd24e9: mov    esi,ebp
    0x2cd24eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd24f0: mov    rsi,QWORD PTR [rip+0xe4f151]        # 3b21648 <GameCore::Lua::IPlayer::lAttachModifierByID(lua_State*)+0xe4e678>
    0x2cd24f7: lea    rcx,[rip+0x2a8cd5]        # 2f7b1d3 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x403>
    0x2cd24fe: xor    edx,edx
    0x2cd2500: xor    r8d,r8d
    0x2cd2503: mov    rdi,rbx
    0x2cd2506: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd250b: lea    rdx,[rip+0x2a8cc2]        # 2f7b1d4 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x404>
    0x2cd2512: mov    rdi,rbx
    0x2cd2515: mov    esi,ebp
    0x2cd2517: add    rsp,0x8
    0x2cd251b: pop    rbx
    0x2cd251c: pop    rbp
    0x2cd251d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd1d00";
}
// XP2 pending 0x2cd1cf0
void GameCore::Lua::IPlayer::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd1cf0: jmp    1ea6440 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd1cf0";
}
// XP2 pending 0x2cd33b0
const char * GameCore::Lua::IPlayer::GetTypeName() {
    /* XP2 assembly
    0x2cd33b0: lea    rax,[rip+0x21c874]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x2cd33b7: ret
    */
    throw "TODO: reconstruct 0x2cd33b0";
}
// XP2 pending 0x2cd3110
void GameCore::Lua::IPlayer::PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2cd3110: push   rbx
    0x2cd3111: mov    rbx,rdi
    0x2cd3114: mov    edi,esi
    0x2cd3116: call   1ea34d0 <GameCore::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x2cd311b: mov    rdi,rbx
    0x2cd311e: mov    rsi,rax
    0x2cd3121: pop    rbx
    0x2cd3122: jmp    1e00b80 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    */
    throw "TODO: reconstruct 0x2cd3110";
}
// XP2 pending 0x2cd3280
GameCore::Lua::PlayerReference & GameCore::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2cd3280: push   rbx
    0x2cd3281: mov    ebx,edi
    0x2cd3283: cmp    ebx,0x3e8
    0x2cd3289: jne    2cd3294
    0x2cd328b: lea    rax,[rip+0xf2d2aa]        # 3c0053c <GameCore::Lua::ms_kObserverReference>
    0x2cd3292: pop    rbx
    0x2cd3293: ret
    0x2cd3294: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd3299: mov    rdi,rax
    0x2cd329c: call   1eec120 <GameCore::Player::Manager::GetPlayerToID() const@plt>
    0x2cd32a1: movsxd rcx,ebx
    0x2cd32a4: lea    rax,[rax+rcx*4]
    0x2cd32a8: pop    rbx
    0x2cd32a9: ret
    */
    throw "TODO: reconstruct 0x2cd3280";
}
// XP2 pending 0x2cd3190
const GameCore::Player::Instance * GameCore::Lua::IPlayer::GetPlayerInstance(lua_State * L, int iIndex) {
    /* XP2 assembly
    0x2cd3190: push   rbp
    0x2cd3191: push   rbx
    0x2cd3192: push   rax
    0x2cd3193: mov    ebp,esi
    0x2cd3195: mov    rbx,rdi
    0x2cd3198: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd319d: mov    rdi,rax
    0x2cd31a0: call   1e17030 <GameCore::Player::Manager::IsInitialized() const@plt>
    0x2cd31a5: test   al,al
    0x2cd31a7: je     2cd3217
    0x2cd31a9: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2cd31ae: mov    rdi,rbx
    0x2cd31b1: mov    esi,ebp
    0x2cd31b3: mov    rdx,rax
    0x2cd31b6: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd31bb: test   al,al
    0x2cd31bd: je     2cd31d2
    0x2cd31bf: mov    edx,0x1
    0x2cd31c4: mov    rdi,rbx
    0x2cd31c7: mov    esi,ebp
    0x2cd31c9: call   1f853f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd31ce: mov    ebx,DWORD PTR [rax]
    0x2cd31d0: jmp    2cd31f3
    0x2cd31d2: mov    rdi,rbx
    0x2cd31d5: mov    esi,ebp
    0x2cd31d7: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cd31dc: test   eax,eax
    0x2cd31de: je     2cd31ee
    0x2cd31e0: mov    rdi,rbx
    0x2cd31e3: mov    esi,ebp
    0x2cd31e5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd31ea: mov    ebx,eax
    0x2cd31ec: jmp    2cd31f3
    0x2cd31ee: mov    ebx,0xffffffff
    0x2cd31f3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd31f8: mov    rdi,rax
    0x2cd31fb: mov    esi,ebx
    0x2cd31fd: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cd3202: test   al,al
    0x2cd3204: je     2cd3217
    0x2cd3206: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cd320b: mov    rdi,rax
    0x2cd320e: mov    esi,ebx
    0x2cd3210: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2cd3215: jmp    2cd3219
    0x2cd3217: xor    eax,eax
    0x2cd3219: add    rsp,0x8
    0x2cd321d: pop    rbx
    0x2cd321e: pop    rbp
    0x2cd321f: ret
    */
    throw "TODO: reconstruct 0x2cd3190";
}
// XP2 pending 0x2cd3220
GameCore::PlayerTypes GameCore::Lua::IPlayer::GetPlayerID(lua_State * L, int iIndex) {
    /* XP2 assembly
    0x2cd3220: push   rbp
    0x2cd3221: push   rbx
    0x2cd3222: push   rax
    0x2cd3223: mov    ebp,esi
    0x2cd3225: mov    rbx,rdi
    0x2cd3228: call   1f71f60 <GameCore::Lua::IPlayer::GetTypeName()@plt>
    0x2cd322d: mov    rdi,rbx
    0x2cd3230: mov    esi,ebp
    0x2cd3232: mov    rdx,rax
    0x2cd3235: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cd323a: test   al,al
    0x2cd323c: je     2cd3251
    0x2cd323e: mov    edx,0x1
    0x2cd3243: mov    rdi,rbx
    0x2cd3246: mov    esi,ebp
    0x2cd3248: call   1f853f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd324d: mov    eax,DWORD PTR [rax]
    0x2cd324f: jmp    2cd3274
    0x2cd3251: mov    rdi,rbx
    0x2cd3254: mov    esi,ebp
    0x2cd3256: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cd325b: test   eax,eax
    0x2cd325d: je     2cd326f
    0x2cd325f: mov    rdi,rbx
    0x2cd3262: mov    esi,ebp
    0x2cd3264: add    rsp,0x8
    0x2cd3268: pop    rbx
    0x2cd3269: pop    rbp
    0x2cd326a: jmp    1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd326f: mov    eax,0xffffffff
    0x2cd3274: add    rsp,0x8
    0x2cd3278: pop    rbx
    0x2cd3279: pop    rbp
    0x2cd327a: ret
    */
    throw "TODO: reconstruct 0x2cd3220";
}
// XP2 pending 0x2cd1b20
int GameCore::Lua::IPlayer::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cd1b20: push   rbp
    0x2cd1b21: push   r15
    0x2cd1b23: push   r14
    0x2cd1b25: push   rbx
    0x2cd1b26: push   rax
    0x2cd1b27: mov    r14,rdi
    0x2cd1b2a: lea    rsi,[rip+0x21f7cf]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x2cd1b31: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd1b36: mov    esi,0xffffffff
    0x2cd1b3b: mov    rdi,r14
    0x2cd1b3e: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd1b43: test   eax,eax
    0x2cd1b45: je     2cd1b7c
    0x2cd1b47: mov    esi,0x1
    0x2cd1b4c: mov    rdi,r14
    0x2cd1b4f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd1b54: xor    esi,esi
    0x2cd1b56: xor    edx,edx
    0x2cd1b58: mov    rdi,r14
    0x2cd1b5b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd1b60: mov    esi,0xffffffff
    0x2cd1b65: mov    rdi,r14
    0x2cd1b68: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd1b6d: lea    rsi,[rip+0x21f78c]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x2cd1b74: mov    rdi,r14
    0x2cd1b77: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd1b7c: xor    ebx,ebx
    0x2cd1b7e: xchg   ax,ax
    0x2cd1b80: mov    rdi,r14
    0x2cd1b83: mov    esi,ebx
    0x2cd1b85: call   1fabf00 <GameCore::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x2cd1b8a: mov    esi,0xfffffffe
    0x2cd1b8f: mov    rdi,r14
    0x2cd1b92: mov    edx,ebx
    0x2cd1b94: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cd1b99: add    ebx,0x1
    0x2cd1b9c: cmp    ebx,0x40
    0x2cd1b9f: jne    2cd1b80
    0x2cd1ba1: lea    rsi,[rip+0x23e64a]        # 2f101f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x232>
    0x2cd1ba8: mov    rdi,r14
    0x2cd1bab: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd1bb0: mov    esi,0xffffffff
    0x2cd1bb5: mov    rdi,r14
    0x2cd1bb8: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd1bbd: mov    ebx,eax
    0x2cd1bbf: mov    esi,0x1
    0x2cd1bc4: mov    rdi,r14
    0x2cd1bc7: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd1bcc: test   ebx,ebx
    0x2cd1bce: je     2cd1cd8
    0x2cd1bd4: xor    esi,esi
    0x2cd1bd6: xor    edx,edx
    0x2cd1bd8: mov    rdi,r14
    0x2cd1bdb: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd1be0: mov    esi,0xffffffff
    0x2cd1be5: mov    rdi,r14
    0x2cd1be8: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd1bed: lea    rsi,[rip+0x23e5fe]        # 2f101f2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x232>
    0x2cd1bf4: mov    rdi,r14
    0x2cd1bf7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd1bfc: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2cd1c01: mov    rdi,rax
    0x2cd1c04: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x2cd1c09: mov    rbp,rax
    0x2cd1c0c: mov    rdi,rbp
    0x2cd1c0f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2cd1c14: mov    rbx,rax
    0x2cd1c17: mov    rdi,rbp
    0x2cd1c1a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2cd1c1f: mov    r15,rax
    0x2cd1c22: cmp    rbx,r15
    0x2cd1c25: je     2cd1cd8
    0x2cd1c2b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cd1c30: mov    rdi,QWORD PTR [rbx]
    0x2cd1c33: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2cd1c38: mov    ebp,eax
    0x2cd1c3a: mov    esi,0xffffffff
    0x2cd1c3f: mov    rdi,r14
    0x2cd1c42: mov    edx,ebp
    0x2cd1c44: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2cd1c49: mov    esi,0xffffffff
    0x2cd1c4e: mov    rdi,r14
    0x2cd1c51: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd1c56: test   eax,eax
    0x2cd1c58: je     2cd1c8f
    0x2cd1c5a: mov    esi,0x1
    0x2cd1c5f: mov    rdi,r14
    0x2cd1c62: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd1c67: xor    esi,esi
    0x2cd1c69: xor    edx,edx
    0x2cd1c6b: mov    rdi,r14
    0x2cd1c6e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd1c73: mov    esi,0xffffffff
    0x2cd1c78: mov    rdi,r14
    0x2cd1c7b: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd1c80: mov    esi,0xfffffffd
    0x2cd1c85: mov    rdi,r14
    0x2cd1c88: mov    edx,ebp
    0x2cd1c8a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cd1c8f: mov    rdi,QWORD PTR [rbx]
    0x2cd1c92: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cd1c97: mov    rdi,r14
    0x2cd1c9a: mov    esi,eax
    0x2cd1c9c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd1ca1: mov    esi,0xfffffffe
    0x2cd1ca6: mov    rdi,r14
    0x2cd1ca9: call   1f72400 <lua_objlen(lua_State*, int)@plt>
    0x2cd1cae: lea    edx,[rax+0x1]
    0x2cd1cb1: mov    esi,0xfffffffe
    0x2cd1cb6: mov    rdi,r14
    0x2cd1cb9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cd1cbe: mov    esi,0x1
    0x2cd1cc3: mov    rdi,r14
    0x2cd1cc6: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd1ccb: add    rbx,0x8
    0x2cd1ccf: cmp    r15,rbx
    0x2cd1cd2: jne    2cd1c30
    0x2cd1cd8: xor    eax,eax
    0x2cd1cda: add    rsp,0x8
    0x2cd1cde: pop    rbx
    0x2cd1cdf: pop    r14
    0x2cd1ce1: pop    r15
    0x2cd1ce3: pop    rbp
    0x2cd1ce4: ret
    */
    throw "TODO: reconstruct 0x2cd1b20";
}
// XP2 pending 0x2cd29d0
int32 GameCore::Lua::IPlayer::lIsInitialized(lua_State * L) {
    /* XP2 assembly
    0x2cd29d0: push   rbx
    0x2cd29d1: mov    rbx,rdi
    0x2cd29d4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd29d9: test   rax,rax
    0x2cd29dc: je     2cd29eb
    0x2cd29de: mov    rdi,rax
    0x2cd29e1: call   1e220a0 <GameCore::Player::Instance::IsInitialized() const@plt>
    0x2cd29e6: movzx  esi,al
    0x2cd29e9: jmp    2cd29ed
    0x2cd29eb: xor    esi,esi
    0x2cd29ed: mov    rdi,rbx
    0x2cd29f0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd29f5: mov    eax,0x1
    0x2cd29fa: pop    rbx
    0x2cd29fb: ret
    */
    throw "TODO: reconstruct 0x2cd29d0";
}
// XP2 pending 0x2cd2a00
int32 GameCore::Lua::IPlayer::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x2cd2a00: push   rbx
    0x2cd2a01: mov    rbx,rdi
    0x2cd2a04: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a09: test   rax,rax
    0x2cd2a0c: je     2cd2a1b
    0x2cd2a0e: mov    rdi,rax
    0x2cd2a11: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2cd2a16: movzx  esi,al
    0x2cd2a19: jmp    2cd2a1d
    0x2cd2a1b: xor    esi,esi
    0x2cd2a1d: mov    rdi,rbx
    0x2cd2a20: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2a25: mov    eax,0x1
    0x2cd2a2a: pop    rbx
    0x2cd2a2b: ret
    */
    throw "TODO: reconstruct 0x2cd2a00";
}
// XP2 pending 0x2cd2a30
int32 GameCore::Lua::IPlayer::lIsBarbarian(lua_State * L) {
    /* XP2 assembly
    0x2cd2a30: push   rbx
    0x2cd2a31: mov    rbx,rdi
    0x2cd2a34: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a39: test   rax,rax
    0x2cd2a3c: je     2cd2a4b
    0x2cd2a3e: mov    rdi,rax
    0x2cd2a41: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2cd2a46: movzx  esi,al
    0x2cd2a49: jmp    2cd2a4d
    0x2cd2a4b: xor    esi,esi
    0x2cd2a4d: mov    rdi,rbx
    0x2cd2a50: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2a55: mov    eax,0x1
    0x2cd2a5a: pop    rbx
    0x2cd2a5b: ret
    */
    throw "TODO: reconstruct 0x2cd2a30";
}
// XP2 pending 0x2cd2a60
int32 GameCore::Lua::IPlayer::lIsTurnActive(lua_State * L) {
    /* XP2 assembly
    0x2cd2a60: push   rbx
    0x2cd2a61: mov    rbx,rdi
    0x2cd2a64: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a69: test   rax,rax
    0x2cd2a6c: je     2cd2a7b
    0x2cd2a6e: mov    rdi,rax
    0x2cd2a71: call   1e317a0 <GameCore::Player::Instance::IsTurnActive() const@plt>
    0x2cd2a76: movzx  esi,al
    0x2cd2a79: jmp    2cd2a7d
    0x2cd2a7b: xor    esi,esi
    0x2cd2a7d: mov    rdi,rbx
    0x2cd2a80: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2a85: mov    eax,0x1
    0x2cd2a8a: pop    rbx
    0x2cd2a8b: ret
    */
    throw "TODO: reconstruct 0x2cd2a60";
}
// XP2 pending 0x2cd2a90
int32 GameCore::Lua::IPlayer::lIsTurnActiveComplete(lua_State * L) {
    /* XP2 assembly
    0x2cd2a90: push   rbx
    0x2cd2a91: mov    rbx,rdi
    0x2cd2a94: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2a99: test   rax,rax
    0x2cd2a9c: je     2cd2aab
    0x2cd2a9e: mov    rdi,rax
    0x2cd2aa1: call   1e8b030 <GameCore::Player::Instance::IsTurnActiveComplete() const@plt>
    0x2cd2aa6: movzx  esi,al
    0x2cd2aa9: jmp    2cd2aad
    0x2cd2aab: xor    esi,esi
    0x2cd2aad: mov    rdi,rbx
    0x2cd2ab0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2ab5: mov    eax,0x1
    0x2cd2aba: pop    rbx
    0x2cd2abb: ret
    */
    throw "TODO: reconstruct 0x2cd2a90";
}
// XP2 pending 0x2cd2ac0
int32 GameCore::Lua::IPlayer::lIsAlive(lua_State * L) {
    /* XP2 assembly
    0x2cd2ac0: push   rbx
    0x2cd2ac1: mov    rbx,rdi
    0x2cd2ac4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2ac9: test   rax,rax
    0x2cd2acc: je     2cd2adb
    0x2cd2ace: mov    rdi,rax
    0x2cd2ad1: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2cd2ad6: movzx  esi,al
    0x2cd2ad9: jmp    2cd2add
    0x2cd2adb: xor    esi,esi
    0x2cd2add: mov    rdi,rbx
    0x2cd2ae0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2ae5: mov    eax,0x1
    0x2cd2aea: pop    rbx
    0x2cd2aeb: ret
    */
    throw "TODO: reconstruct 0x2cd2ac0";
}
// XP2 pending 0x2cd2af0
int32 GameCore::Lua::IPlayer::lWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x2cd2af0: push   rbx
    0x2cd2af1: mov    rbx,rdi
    0x2cd2af4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2af9: test   rax,rax
    0x2cd2afc: je     2cd2b0b
    0x2cd2afe: mov    rdi,rax
    0x2cd2b01: call   1e29dc0 <GameCore::Player::Instance::WasEverAlive() const@plt>
    0x2cd2b06: movzx  esi,al
    0x2cd2b09: jmp    2cd2b0d
    0x2cd2b0b: xor    esi,esi
    0x2cd2b0d: mov    rdi,rbx
    0x2cd2b10: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2b15: mov    eax,0x1
    0x2cd2b1a: pop    rbx
    0x2cd2b1b: ret
    */
    throw "TODO: reconstruct 0x2cd2af0";
}
// XP2 pending 0x2cd2b20
int32 GameCore::Lua::IPlayer::lIsMajor(lua_State * L) {
    /* XP2 assembly
    0x2cd2b20: push   rbx
    0x2cd2b21: mov    rbx,rdi
    0x2cd2b24: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2b29: test   rax,rax
    0x2cd2b2c: je     2cd2b3b
    0x2cd2b2e: mov    rdi,rax
    0x2cd2b31: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2cd2b36: movzx  esi,al
    0x2cd2b39: jmp    2cd2b3d
    0x2cd2b3b: xor    esi,esi
    0x2cd2b3d: mov    rdi,rbx
    0x2cd2b40: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd2b45: mov    eax,0x1
    0x2cd2b4a: pop    rbx
    0x2cd2b4b: ret
    */
    throw "TODO: reconstruct 0x2cd2b20";
}
// XP2 pending 0x2cd2b50
int32 GameCore::Lua::IPlayer::lGetScore(lua_State * L) {
    /* XP2 assembly
    0x2cd2b50: push   rbx
    0x2cd2b51: mov    rbx,rdi
    0x2cd2b54: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2b59: test   rax,rax
    0x2cd2b5c: je     2cd2b6a
    0x2cd2b5e: mov    rdi,rax
    0x2cd2b61: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2cd2b66: mov    esi,eax
    0x2cd2b68: jmp    2cd2b6c
    0x2cd2b6a: xor    esi,esi
    0x2cd2b6c: mov    rdi,rbx
    0x2cd2b6f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2b74: mov    eax,0x1
    0x2cd2b79: pop    rbx
    0x2cd2b7a: ret
    */
    throw "TODO: reconstruct 0x2cd2b50";
}
// XP2 pending 0x2cd2b80
int32 GameCore::Lua::IPlayer::lGetEra(lua_State * L) {
    /* XP2 assembly
    0x2cd2b80: push   rbx
    0x2cd2b81: mov    rbx,rdi
    0x2cd2b84: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2b89: test   rax,rax
    0x2cd2b8c: je     2cd2b9a
    0x2cd2b8e: mov    rdi,rax
    0x2cd2b91: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x2cd2b96: mov    esi,eax
    0x2cd2b98: jmp    2cd2b9f
    0x2cd2b9a: mov    esi,0xffffffff
    0x2cd2b9f: mov    rdi,rbx
    0x2cd2ba2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2ba7: mov    eax,0x1
    0x2cd2bac: pop    rbx
    0x2cd2bad: ret
    */
    throw "TODO: reconstruct 0x2cd2b80";
}
// XP2 pending 0x2cd2530
int32 GameCore::Lua::IPlayer::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2cd2530: push   rbx
    0x2cd2531: mov    rbx,rdi
    0x2cd2534: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2539: test   rax,rax
    0x2cd253c: je     2cd254a
    0x2cd253e: mov    rdi,rax
    0x2cd2541: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cd2546: mov    esi,eax
    0x2cd2548: jmp    2cd254f
    0x2cd254a: mov    esi,0xffffffff
    0x2cd254f: mov    rdi,rbx
    0x2cd2552: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2557: mov    eax,0x1
    0x2cd255c: pop    rbx
    0x2cd255d: ret
    */
    throw "TODO: reconstruct 0x2cd2530";
}
// XP2 pending 0x2cd2560
int32 GameCore::Lua::IPlayer::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2cd2560: push   r14
    0x2cd2562: push   rbx
    0x2cd2563: push   rax
    0x2cd2564: mov    rbx,rdi
    0x2cd2567: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd256c: mov    r14,rsp
    0x2cd256f: mov    rdi,r14
    0x2cd2572: mov    rsi,rax
    0x2cd2575: call   1fb77f0 <GameCore::Player::Instance::GetComponentID() const@plt>
    0x2cd257a: mov    rdi,rbx
    0x2cd257d: mov    rsi,r14
    0x2cd2580: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2cd2585: mov    eax,0x1
    0x2cd258a: add    rsp,0x8
    0x2cd258e: pop    rbx
    0x2cd258f: pop    r14
    0x2cd2591: ret
    */
    throw "TODO: reconstruct 0x2cd2560";
}
// XP2 pending 0x2cd25a0
int32 GameCore::Lua::IPlayer::lGetTeam(lua_State * L) {
    /* XP2 assembly
    0x2cd25a0: push   rbx
    0x2cd25a1: mov    rbx,rdi
    0x2cd25a4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd25a9: test   rax,rax
    0x2cd25ac: je     2cd25ba
    0x2cd25ae: mov    rdi,rax
    0x2cd25b1: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2cd25b6: mov    esi,eax
    0x2cd25b8: jmp    2cd25bf
    0x2cd25ba: mov    esi,0xffffffff
    0x2cd25bf: mov    rdi,rbx
    0x2cd25c2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd25c7: mov    eax,0x1
    0x2cd25cc: pop    rbx
    0x2cd25cd: ret
    */
    throw "TODO: reconstruct 0x2cd25a0";
}
// XP2 pending 0x2cd25d0
int32 GameCore::Lua::IPlayer::lGetCities(lua_State * L) {
    /* XP2 assembly
    0x2cd25d0: push   rbx
    0x2cd25d1: mov    rbx,rdi
    0x2cd25d4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd25d9: test   rax,rax
    0x2cd25dc: je     2cd25f8
    0x2cd25de: mov    rdi,rax
    0x2cd25e1: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2cd25e6: mov    rdi,rbx
    0x2cd25e9: mov    rsi,rax
    0x2cd25ec: call   1e14030 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::Push(lua_State*, GameCore::Player::Cities*)@plt>
    0x2cd25f1: mov    eax,0x1
    0x2cd25f6: pop    rbx
    0x2cd25f7: ret
    0x2cd25f8: xor    eax,eax
    0x2cd25fa: pop    rbx
    0x2cd25fb: ret
    */
    throw "TODO: reconstruct 0x2cd25d0";
}
// XP2 pending 0x2cd2600
int32 GameCore::Lua::IPlayer::lGetDistricts(lua_State * L) {
    /* XP2 assembly
    0x2cd2600: push   rbx
    0x2cd2601: mov    rbx,rdi
    0x2cd2604: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2609: test   rax,rax
    0x2cd260c: je     2cd2628
    0x2cd260e: mov    rdi,rax
    0x2cd2611: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x2cd2616: mov    rdi,rbx
    0x2cd2619: mov    rsi,rax
    0x2cd261c: call   1f13560 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::Push(lua_State*, GameCore::Player::Districts*)@plt>
    0x2cd2621: mov    eax,0x1
    0x2cd2626: pop    rbx
    0x2cd2627: ret
    0x2cd2628: xor    eax,eax
    0x2cd262a: pop    rbx
    0x2cd262b: ret
    */
    throw "TODO: reconstruct 0x2cd2600";
}
// XP2 pending 0x2cd2630
int32 GameCore::Lua::IPlayer::lGetUnits(lua_State * L) {
    /* XP2 assembly
    0x2cd2630: push   rbx
    0x2cd2631: mov    rbx,rdi
    0x2cd2634: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2639: test   rax,rax
    0x2cd263c: je     2cd2658
    0x2cd263e: mov    rdi,rax
    0x2cd2641: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2cd2646: mov    rdi,rbx
    0x2cd2649: mov    rsi,rax
    0x2cd264c: call   1f5fc70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::Push(lua_State*, GameCore::Player::Units*)@plt>
    0x2cd2651: mov    eax,0x1
    0x2cd2656: pop    rbx
    0x2cd2657: ret
    0x2cd2658: xor    eax,eax
    0x2cd265a: pop    rbx
    0x2cd265b: ret
    */
    throw "TODO: reconstruct 0x2cd2630";
}
// XP2 pending 0x2cd2660
int32 GameCore::Lua::IPlayer::lGetTechs(lua_State * L) {
    /* XP2 assembly
    0x2cd2660: push   rbx
    0x2cd2661: mov    rbx,rdi
    0x2cd2664: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2669: test   rax,rax
    0x2cd266c: je     2cd2688
    0x2cd266e: mov    rdi,rax
    0x2cd2671: call   1e764c0 <GameCore::Player::Instance::EditTechs()@plt>
    0x2cd2676: mov    rdi,rbx
    0x2cd2679: mov    rsi,rax
    0x2cd267c: call   1f049c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>::Push(lua_State*, GameCore::Player::Techs*)@plt>
    0x2cd2681: mov    eax,0x1
    0x2cd2686: pop    rbx
    0x2cd2687: ret
    0x2cd2688: xor    eax,eax
    0x2cd268a: pop    rbx
    0x2cd268b: ret
    */
    throw "TODO: reconstruct 0x2cd2660";
}
// XP2 pending 0x2cd2690
int32 GameCore::Lua::IPlayer::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x2cd2690: push   rbx
    0x2cd2691: mov    rbx,rdi
    0x2cd2694: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2699: test   rax,rax
    0x2cd269c: je     2cd26b8
    0x2cd269e: mov    rdi,rax
    0x2cd26a1: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x2cd26a6: mov    rdi,rbx
    0x2cd26a9: mov    rsi,rax
    0x2cd26ac: call   1ef7400 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::Push(lua_State*, GameCore::Player::Trade*)@plt>
    0x2cd26b1: mov    eax,0x1
    0x2cd26b6: pop    rbx
    0x2cd26b7: ret
    0x2cd26b8: xor    eax,eax
    0x2cd26ba: pop    rbx
    0x2cd26bb: ret
    */
    throw "TODO: reconstruct 0x2cd2690";
}
// XP2 pending 0x2cd26f0
int32 GameCore::Lua::IPlayer::lGetTreasury(lua_State * L) {
    /* XP2 assembly
    0x2cd26f0: push   rbx
    0x2cd26f1: mov    rbx,rdi
    0x2cd26f4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd26f9: test   rax,rax
    0x2cd26fc: je     2cd2718
    0x2cd26fe: mov    rdi,rax
    0x2cd2701: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2cd2706: mov    rdi,rbx
    0x2cd2709: mov    rsi,rax
    0x2cd270c: call   1f7bcd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::Push(lua_State*, GameCore::Player::Treasury*)@plt>
    0x2cd2711: mov    eax,0x1
    0x2cd2716: pop    rbx
    0x2cd2717: ret
    0x2cd2718: xor    eax,eax
    0x2cd271a: pop    rbx
    0x2cd271b: ret
    */
    throw "TODO: reconstruct 0x2cd26f0";
}
// XP2 pending 0x2cd2750
int32 GameCore::Lua::IPlayer::lGetDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x2cd2750: push   rbx
    0x2cd2751: mov    rbx,rdi
    0x2cd2754: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2759: test   rax,rax
    0x2cd275c: je     2cd2778
    0x2cd275e: mov    rdi,rax
    0x2cd2761: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2cd2766: mov    rdi,rbx
    0x2cd2769: mov    rsi,rax
    0x2cd276c: call   1e49350 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::Push(lua_State*, GameCore::Player::Diplomacy*)@plt>
    0x2cd2771: mov    eax,0x1
    0x2cd2776: pop    rbx
    0x2cd2777: ret
    0x2cd2778: xor    eax,eax
    0x2cd277a: pop    rbx
    0x2cd277b: ret
    */
    throw "TODO: reconstruct 0x2cd2750";
}
// XP2 pending 0x2cd2720
int32 GameCore::Lua::IPlayer::lGetCulture(lua_State * L) {
    /* XP2 assembly
    0x2cd2720: push   rbx
    0x2cd2721: mov    rbx,rdi
    0x2cd2724: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2729: test   rax,rax
    0x2cd272c: je     2cd2748
    0x2cd272e: mov    rdi,rax
    0x2cd2731: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2cd2736: mov    rdi,rbx
    0x2cd2739: mov    rsi,rax
    0x2cd273c: call   1f7ea60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::Push(lua_State*, GameCore::Player::Culture*)@plt>
    0x2cd2741: mov    eax,0x1
    0x2cd2746: pop    rbx
    0x2cd2747: ret
    0x2cd2748: xor    eax,eax
    0x2cd274a: pop    rbx
    0x2cd274b: ret
    */
    throw "TODO: reconstruct 0x2cd2720";
}
// XP2 pending 0x2cd2780
int32 GameCore::Lua::IPlayer::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2cd2780: push   rbx
    0x2cd2781: mov    rbx,rdi
    0x2cd2784: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2789: test   rax,rax
    0x2cd278c: je     2cd27a8
    0x2cd278e: mov    rdi,rax
    0x2cd2791: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2cd2796: mov    rdi,rbx
    0x2cd2799: mov    rsi,rax
    0x2cd279c: call   1f5a3c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>::Push(lua_State*, GameCore::Player::Religion*)@plt>
    0x2cd27a1: mov    eax,0x1
    0x2cd27a6: pop    rbx
    0x2cd27a7: ret
    0x2cd27a8: xor    eax,eax
    0x2cd27aa: pop    rbx
    0x2cd27ab: ret
    */
    throw "TODO: reconstruct 0x2cd2780";
}
// XP2 pending 0x2cd27b0
int32 GameCore::Lua::IPlayer::lGetResources(lua_State * L) {
    /* XP2 assembly
    0x2cd27b0: push   rbx
    0x2cd27b1: mov    rbx,rdi
    0x2cd27b4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd27b9: test   rax,rax
    0x2cd27bc: je     2cd27d8
    0x2cd27be: mov    rdi,rax
    0x2cd27c1: call   1ea0340 <GameCore::Player::Instance::EditResources()@plt>
    0x2cd27c6: mov    rdi,rbx
    0x2cd27c9: mov    rsi,rax
    0x2cd27cc: call   1ecd460 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::Push(lua_State*, GameCore::Player::Resources*)@plt>
    0x2cd27d1: mov    eax,0x1
    0x2cd27d6: pop    rbx
    0x2cd27d7: ret
    0x2cd27d8: xor    eax,eax
    0x2cd27da: pop    rbx
    0x2cd27db: ret
    */
    throw "TODO: reconstruct 0x2cd27b0";
}
// XP2 pending 0x2cd26c0
int32 GameCore::Lua::IPlayer::lGetStats(lua_State * L) {
    /* XP2 assembly
    0x2cd26c0: push   rbx
    0x2cd26c1: mov    rbx,rdi
    0x2cd26c4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd26c9: test   rax,rax
    0x2cd26cc: je     2cd26e8
    0x2cd26ce: mov    rdi,rax
    0x2cd26d1: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x2cd26d6: mov    rdi,rbx
    0x2cd26d9: mov    rsi,rax
    0x2cd26dc: call   1f4fc40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::Push(lua_State*, GameCore::Player::Stats*)@plt>
    0x2cd26e1: mov    eax,0x1
    0x2cd26e6: pop    rbx
    0x2cd26e7: ret
    0x2cd26e8: xor    eax,eax
    0x2cd26ea: pop    rbx
    0x2cd26eb: ret
    */
    throw "TODO: reconstruct 0x2cd26c0";
}
// XP2 pending 0x2cd27e0
int32 GameCore::Lua::IPlayer::lGetGreatPeoplePoints(lua_State * L) {
    /* XP2 assembly
    0x2cd27e0: push   rbx
    0x2cd27e1: mov    rbx,rdi
    0x2cd27e4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd27e9: test   rax,rax
    0x2cd27ec: je     2cd2808
    0x2cd27ee: mov    rdi,rax
    0x2cd27f1: call   1fb7c30 <GameCore::Player::Instance::EditGreatPeoplePoints()@plt>
    0x2cd27f6: mov    rdi,rbx
    0x2cd27f9: mov    rsi,rax
    0x2cd27fc: call   1fa9080 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::Push(lua_State*, GameCore::Player::GreatPeoplePoints*)@plt>
    0x2cd2801: mov    eax,0x1
    0x2cd2806: pop    rbx
    0x2cd2807: ret
    0x2cd2808: xor    eax,eax
    0x2cd280a: pop    rbx
    0x2cd280b: ret
    */
    throw "TODO: reconstruct 0x2cd27e0";
}
// XP2 pending 0x2cd2810
int32 GameCore::Lua::IPlayer::lGetInfluence(lua_State * L) {
    /* XP2 assembly
    0x2cd2810: push   rbx
    0x2cd2811: mov    rbx,rdi
    0x2cd2814: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2819: test   rax,rax
    0x2cd281c: je     2cd2838
    0x2cd281e: mov    rdi,rax
    0x2cd2821: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2cd2826: mov    rdi,rbx
    0x2cd2829: mov    rsi,rax
    0x2cd282c: call   1efc2a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::Push(lua_State*, GameCore::Player::Influence*)@plt>
    0x2cd2831: mov    eax,0x1
    0x2cd2836: pop    rbx
    0x2cd2837: ret
    0x2cd2838: xor    eax,eax
    0x2cd283a: pop    rbx
    0x2cd283b: ret
    */
    throw "TODO: reconstruct 0x2cd2810";
}
// XP2 pending 0x2cd2840
int32 GameCore::Lua::IPlayer::lGetEras(lua_State * L) {
    /* XP2 assembly
    0x2cd2840: push   rbx
    0x2cd2841: mov    rbx,rdi
    0x2cd2844: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2849: test   rax,rax
    0x2cd284c: je     2cd2868
    0x2cd284e: mov    rdi,rax
    0x2cd2851: call   1f2e470 <GameCore::Player::Instance::EditEras()@plt>
    0x2cd2856: mov    rdi,rbx
    0x2cd2859: mov    rsi,rax
    0x2cd285c: call   1f84520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>::Push(lua_State*, GameCore::Player::Eras*)@plt>
    0x2cd2861: mov    eax,0x1
    0x2cd2866: pop    rbx
    0x2cd2867: ret
    0x2cd2868: xor    eax,eax
    0x2cd286a: pop    rbx
    0x2cd286b: ret
    */
    throw "TODO: reconstruct 0x2cd2840";
}
// XP2 pending 0x2cd2bb0
int32 GameCore::Lua::IPlayer::lGrantYield(lua_State * L) {
    /* XP2 assembly
    0x2cd2bb0: push   rbp
    0x2cd2bb1: push   r14
    0x2cd2bb3: push   rbx
    0x2cd2bb4: sub    rsp,0x10
    0x2cd2bb8: mov    rbx,rdi
    0x2cd2bbb: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2bc0: mov    r14,rax
    0x2cd2bc3: mov    esi,0x2
    0x2cd2bc8: mov    rdi,rbx
    0x2cd2bcb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd2bd0: mov    ebp,eax
    0x2cd2bd2: mov    esi,0x3
    0x2cd2bd7: mov    rdi,rbx
    0x2cd2bda: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd2bdf: cmp    ebp,0xffffffff
    0x2cd2be2: je     2cd2c00
    0x2cd2be4: lea    rbx,[rsp+0x8]
    0x2cd2be9: mov    rdi,rbx
    0x2cd2bec: mov    esi,eax
    0x2cd2bee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cd2bf3: mov    rdi,r14
    0x2cd2bf6: mov    esi,ebp
    0x2cd2bf8: mov    rdx,rbx
    0x2cd2bfb: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x2cd2c00: xor    eax,eax
    0x2cd2c02: add    rsp,0x10
    0x2cd2c06: pop    rbx
    0x2cd2c07: pop    r14
    0x2cd2c09: pop    rbp
    0x2cd2c0a: ret
    */
    throw "TODO: reconstruct 0x2cd2bb0";
}
// XP2 pending 0x2cd2c10
int32 GameCore::Lua::IPlayer::lGrantWMDs(lua_State * L) {
    /* XP2 assembly
    0x2cd2c10: push   rbp
    0x2cd2c11: push   r14
    0x2cd2c13: push   rbx
    0x2cd2c14: mov    rbx,rdi
    0x2cd2c17: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2c1c: mov    r14,rax
    0x2cd2c1f: mov    esi,0x2
    0x2cd2c24: mov    rdi,rbx
    0x2cd2c27: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd2c2c: mov    ebp,eax
    0x2cd2c2e: mov    esi,0x3
    0x2cd2c33: mov    rdi,rbx
    0x2cd2c36: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd2c3b: mov    ebx,eax
    0x2cd2c3d: cmp    ebp,0xffffffff
    0x2cd2c40: je     2cd2c56
    0x2cd2c42: mov    rdi,r14
    0x2cd2c45: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x2cd2c4a: mov    rdi,rax
    0x2cd2c4d: mov    esi,ebp
    0x2cd2c4f: mov    edx,ebx
    0x2cd2c51: call   1ea5300 <GameCore::Player::WMDs::ChangeWeaponCount(GameCore::WMDTypes, int)@plt>
    0x2cd2c56: xor    eax,eax
    0x2cd2c58: pop    rbx
    0x2cd2c59: pop    r14
    0x2cd2c5b: pop    rbp
    0x2cd2c5c: ret
    */
    throw "TODO: reconstruct 0x2cd2c10";
}
// XP2 pending 0x2cd2c60
int32 GameCore::Lua::IPlayer::lGetWMDs(lua_State * L) {
    /* XP2 assembly
    0x2cd2c60: push   rbx
    0x2cd2c61: mov    rbx,rdi
    0x2cd2c64: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2c69: test   rax,rax
    0x2cd2c6c: je     2cd2c88
    0x2cd2c6e: mov    rdi,rax
    0x2cd2c71: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x2cd2c76: mov    rdi,rbx
    0x2cd2c79: mov    rsi,rax
    0x2cd2c7c: call   1e16a10 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>::Push(lua_State*, GameCore::Player::WMDs*)@plt>
    0x2cd2c81: mov    eax,0x1
    0x2cd2c86: pop    rbx
    0x2cd2c87: ret
    0x2cd2c88: xor    eax,eax
    0x2cd2c8a: pop    rbx
    0x2cd2c8b: ret
    */
    throw "TODO: reconstruct 0x2cd2c60";
}
// XP2 pending 0x2cd2870
int32 GameCore::Lua::IPlayer::lGetAi_Diplomacy(lua_State * L) {
    /* XP2 assembly
    0x2cd2870: push   rbx
    0x2cd2871: mov    rbx,rdi
    0x2cd2874: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2879: test   rax,rax
    0x2cd287c: je     2cd2898
    0x2cd287e: mov    rdi,rax
    0x2cd2881: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2cd2886: mov    rdi,rbx
    0x2cd2889: mov    rsi,rax
    0x2cd288c: call   1e75580 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::Push(lua_State*, GameCore::AI::Diplomatic*)@plt>
    0x2cd2891: mov    eax,0x1
    0x2cd2896: pop    rbx
    0x2cd2897: ret
    0x2cd2898: xor    eax,eax
    0x2cd289a: pop    rbx
    0x2cd289b: ret
    */
    throw "TODO: reconstruct 0x2cd2870";
}
// XP2 pending 0x2cd28a0
int32 GameCore::Lua::IPlayer::lGetAi_Military(lua_State * L) {
    /* XP2 assembly
    0x2cd28a0: push   rbx
    0x2cd28a1: mov    rbx,rdi
    0x2cd28a4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd28a9: test   rax,rax
    0x2cd28ac: je     2cd28c8
    0x2cd28ae: mov    rdi,rax
    0x2cd28b1: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2cd28b6: mov    rdi,rbx
    0x2cd28b9: mov    rsi,rax
    0x2cd28bc: call   1ecb8d0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiMilitary, GameCore::AI::Military>::Push(lua_State*, GameCore::AI::Military*)@plt>
    0x2cd28c1: mov    eax,0x1
    0x2cd28c6: pop    rbx
    0x2cd28c7: ret
    0x2cd28c8: xor    eax,eax
    0x2cd28ca: pop    rbx
    0x2cd28cb: ret
    */
    throw "TODO: reconstruct 0x2cd28a0";
}
// XP2 pending 0x2cd28d0
int32 GameCore::Lua::IPlayer::lGetAi_Religion(lua_State * L) {
    /* XP2 assembly
    0x2cd28d0: push   rbx
    0x2cd28d1: mov    rbx,rdi
    0x2cd28d4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd28d9: test   rax,rax
    0x2cd28dc: je     2cd28f8
    0x2cd28de: mov    rdi,rax
    0x2cd28e1: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x2cd28e6: mov    rdi,rbx
    0x2cd28e9: mov    rsi,rax
    0x2cd28ec: call   1f32c20 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::Push(lua_State*, GameCore::AI::Religious*)@plt>
    0x2cd28f1: mov    eax,0x1
    0x2cd28f6: pop    rbx
    0x2cd28f7: ret
    0x2cd28f8: xor    eax,eax
    0x2cd28fa: pop    rbx
    0x2cd28fb: ret
    */
    throw "TODO: reconstruct 0x2cd28d0";
}
// XP2 pending 0x2cd2c90
int32 GameCore::Lua::IPlayer::lGetScoringScenario1(lua_State * L) {
    /* XP2 assembly
    0x2cd2c90: push   rbx
    0x2cd2c91: mov    rbx,rdi
    0x2cd2c94: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2c99: test   rax,rax
    0x2cd2c9c: je     2cd2caa
    0x2cd2c9e: mov    rdi,rax
    0x2cd2ca1: call   1f8a280 <GameCore::Player::Instance::GetScoringScenario1() const@plt>
    0x2cd2ca6: mov    esi,eax
    0x2cd2ca8: jmp    2cd2cac
    0x2cd2caa: xor    esi,esi
    0x2cd2cac: mov    rdi,rbx
    0x2cd2caf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2cb4: mov    eax,0x1
    0x2cd2cb9: pop    rbx
    0x2cd2cba: ret
    */
    throw "TODO: reconstruct 0x2cd2c90";
}
// XP2 pending 0x2cd2cc0
int32 GameCore::Lua::IPlayer::lGetScoringScenario2(lua_State * L) {
    /* XP2 assembly
    0x2cd2cc0: push   rbx
    0x2cd2cc1: mov    rbx,rdi
    0x2cd2cc4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2cc9: test   rax,rax
    0x2cd2ccc: je     2cd2cda
    0x2cd2cce: mov    rdi,rax
    0x2cd2cd1: call   1ecefb0 <GameCore::Player::Instance::GetScoringScenario2() const@plt>
    0x2cd2cd6: mov    esi,eax
    0x2cd2cd8: jmp    2cd2cdc
    0x2cd2cda: xor    esi,esi
    0x2cd2cdc: mov    rdi,rbx
    0x2cd2cdf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2ce4: mov    eax,0x1
    0x2cd2ce9: pop    rbx
    0x2cd2cea: ret
    */
    throw "TODO: reconstruct 0x2cd2cc0";
}
// XP2 pending 0x2cd2cf0
int32 GameCore::Lua::IPlayer::lGetScoringScenario3(lua_State * L) {
    /* XP2 assembly
    0x2cd2cf0: push   rbx
    0x2cd2cf1: mov    rbx,rdi
    0x2cd2cf4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2cf9: test   rax,rax
    0x2cd2cfc: je     2cd2d0a
    0x2cd2cfe: mov    rdi,rax
    0x2cd2d01: call   1f0fd90 <GameCore::Player::Instance::GetScoringScenario3() const@plt>
    0x2cd2d06: mov    esi,eax
    0x2cd2d08: jmp    2cd2d0c
    0x2cd2d0a: xor    esi,esi
    0x2cd2d0c: mov    rdi,rbx
    0x2cd2d0f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd2d14: mov    eax,0x1
    0x2cd2d19: pop    rbx
    0x2cd2d1a: ret
    */
    throw "TODO: reconstruct 0x2cd2cf0";
}
// XP2 pending 0x2cd2d20
int32 GameCore::Lua::IPlayer::lChangeScoringScenario1(lua_State * L) {
    /* XP2 assembly
    0x2cd2d20: push   r14
    0x2cd2d22: push   rbx
    0x2cd2d23: push   rax
    0x2cd2d24: mov    rbx,rdi
    0x2cd2d27: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2d2c: mov    r14,rax
    0x2cd2d2f: mov    esi,0x2
    0x2cd2d34: xor    edx,edx
    0x2cd2d36: mov    rdi,rbx
    0x2cd2d39: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd2d3e: mov    rdi,r14
    0x2cd2d41: mov    esi,eax
    0x2cd2d43: call   1f0d490 <GameCore::Player::Instance::ChangeScoringScenario1(int)@plt>
    0x2cd2d48: mov    eax,0x1
    0x2cd2d4d: add    rsp,0x8
    0x2cd2d51: pop    rbx
    0x2cd2d52: pop    r14
    0x2cd2d54: ret
    */
    throw "TODO: reconstruct 0x2cd2d20";
}
// XP2 pending 0x2cd2d60
int32 GameCore::Lua::IPlayer::lChangeScoringScenario2(lua_State * L) {
    /* XP2 assembly
    0x2cd2d60: push   r14
    0x2cd2d62: push   rbx
    0x2cd2d63: push   rax
    0x2cd2d64: mov    rbx,rdi
    0x2cd2d67: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2d6c: mov    r14,rax
    0x2cd2d6f: mov    esi,0x2
    0x2cd2d74: xor    edx,edx
    0x2cd2d76: mov    rdi,rbx
    0x2cd2d79: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd2d7e: mov    rdi,r14
    0x2cd2d81: mov    esi,eax
    0x2cd2d83: call   1f61630 <GameCore::Player::Instance::ChangeScoringScenario2(int)@plt>
    0x2cd2d88: mov    eax,0x1
    0x2cd2d8d: add    rsp,0x8
    0x2cd2d91: pop    rbx
    0x2cd2d92: pop    r14
    0x2cd2d94: ret
    */
    throw "TODO: reconstruct 0x2cd2d60";
}
// XP2 pending 0x2cd2da0
int32 GameCore::Lua::IPlayer::lChangeScoringScenario3(lua_State * L) {
    /* XP2 assembly
    0x2cd2da0: push   r14
    0x2cd2da2: push   rbx
    0x2cd2da3: push   rax
    0x2cd2da4: mov    rbx,rdi
    0x2cd2da7: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2dac: mov    r14,rax
    0x2cd2daf: mov    esi,0x2
    0x2cd2db4: xor    edx,edx
    0x2cd2db6: mov    rdi,rbx
    0x2cd2db9: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd2dbe: mov    rdi,r14
    0x2cd2dc1: mov    esi,eax
    0x2cd2dc3: call   1ec3400 <GameCore::Player::Instance::ChangeScoringScenario3(int)@plt>
    0x2cd2dc8: mov    eax,0x1
    0x2cd2dcd: add    rsp,0x8
    0x2cd2dd1: pop    rbx
    0x2cd2dd2: pop    r14
    0x2cd2dd4: ret
    */
    throw "TODO: reconstruct 0x2cd2da0";
}
// XP2 pending 0x2cd2de0
int32 GameCore::Lua::IPlayer::lSetScoringScenario1(lua_State * L) {
    /* XP2 assembly
    0x2cd2de0: push   rbp
    0x2cd2de1: push   r14
    0x2cd2de3: push   rbx
    0x2cd2de4: mov    r14,rdi
    0x2cd2de7: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2dec: mov    rbx,rax
    0x2cd2def: test   rbx,rbx
    0x2cd2df2: je     2cd2e19
    0x2cd2df4: mov    esi,0x2
    0x2cd2df9: xor    edx,edx
    0x2cd2dfb: mov    rdi,r14
    0x2cd2dfe: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd2e03: mov    ebp,eax
    0x2cd2e05: mov    rdi,rbx
    0x2cd2e08: call   1f8a280 <GameCore::Player::Instance::GetScoringScenario1() const@plt>
    0x2cd2e0d: sub    ebp,eax
    0x2cd2e0f: mov    rdi,rbx
    0x2cd2e12: mov    esi,ebp
    0x2cd2e14: call   1f0d490 <GameCore::Player::Instance::ChangeScoringScenario1(int)@plt>
    0x2cd2e19: mov    eax,0x1
    0x2cd2e1e: pop    rbx
    0x2cd2e1f: pop    r14
    0x2cd2e21: pop    rbp
    0x2cd2e22: ret
    */
    throw "TODO: reconstruct 0x2cd2de0";
}
// XP2 pending 0x2cd2e30
int32 GameCore::Lua::IPlayer::lSetScoringScenario2(lua_State * L) {
    /* XP2 assembly
    0x2cd2e30: push   rbp
    0x2cd2e31: push   r14
    0x2cd2e33: push   rbx
    0x2cd2e34: mov    r14,rdi
    0x2cd2e37: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2e3c: mov    rbx,rax
    0x2cd2e3f: test   rbx,rbx
    0x2cd2e42: je     2cd2e69
    0x2cd2e44: mov    esi,0x2
    0x2cd2e49: xor    edx,edx
    0x2cd2e4b: mov    rdi,r14
    0x2cd2e4e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd2e53: mov    ebp,eax
    0x2cd2e55: mov    rdi,rbx
    0x2cd2e58: call   1ecefb0 <GameCore::Player::Instance::GetScoringScenario2() const@plt>
    0x2cd2e5d: sub    ebp,eax
    0x2cd2e5f: mov    rdi,rbx
    0x2cd2e62: mov    esi,ebp
    0x2cd2e64: call   1f61630 <GameCore::Player::Instance::ChangeScoringScenario2(int)@plt>
    0x2cd2e69: mov    eax,0x1
    0x2cd2e6e: pop    rbx
    0x2cd2e6f: pop    r14
    0x2cd2e71: pop    rbp
    0x2cd2e72: ret
    */
    throw "TODO: reconstruct 0x2cd2e30";
}
// XP2 pending 0x2cd2e80
int32 GameCore::Lua::IPlayer::lSetScoringScenario3(lua_State * L) {
    /* XP2 assembly
    0x2cd2e80: push   rbp
    0x2cd2e81: push   r14
    0x2cd2e83: push   rbx
    0x2cd2e84: mov    r14,rdi
    0x2cd2e87: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2e8c: mov    rbx,rax
    0x2cd2e8f: test   rbx,rbx
    0x2cd2e92: je     2cd2eb9
    0x2cd2e94: mov    esi,0x2
    0x2cd2e99: xor    edx,edx
    0x2cd2e9b: mov    rdi,r14
    0x2cd2e9e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd2ea3: mov    ebp,eax
    0x2cd2ea5: mov    rdi,rbx
    0x2cd2ea8: call   1f0fd90 <GameCore::Player::Instance::GetScoringScenario3() const@plt>
    0x2cd2ead: sub    ebp,eax
    0x2cd2eaf: mov    rdi,rbx
    0x2cd2eb2: mov    esi,ebp
    0x2cd2eb4: call   1ec3400 <GameCore::Player::Instance::ChangeScoringScenario3(int)@plt>
    0x2cd2eb9: mov    eax,0x1
    0x2cd2ebe: pop    rbx
    0x2cd2ebf: pop    r14
    0x2cd2ec1: pop    rbp
    0x2cd2ec2: ret
    */
    throw "TODO: reconstruct 0x2cd2e80";
}
// XP2 pending 0x2cd2ed0
int32 GameCore::Lua::IPlayer::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cd2ed0: push   rbx
    0x2cd2ed1: mov    rbx,rdi
    0x2cd2ed4: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2ed9: mov    rdi,rax
    0x2cd2edc: call   1f53670 <GameCore::Player::Instance::GetDynamicProperties() const@plt>
    0x2cd2ee1: mov    esi,0x2
    0x2cd2ee6: mov    rdi,rbx
    0x2cd2ee9: mov    rdx,rax
    0x2cd2eec: pop    rbx
    0x2cd2eed: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x2cd2ed0";
}
// XP2 pending 0x2cd2f00
int32 GameCore::Lua::IPlayer::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cd2f00: push   r14
    0x2cd2f02: push   rbx
    0x2cd2f03: sub    rsp,0x58
    0x2cd2f07: mov    rbx,rdi
    0x2cd2f0a: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2f0f: mov    r14,rax
    0x2cd2f12: mov    rdi,r14
    0x2cd2f15: call   1e35260 <GameCore::Player::Instance::EditDynamicProperties()@plt>
    0x2cd2f1a: lea    rcx,[rsp+0xc]
    0x2cd2f1f: mov    esi,0x2
    0x2cd2f24: mov    rdi,rbx
    0x2cd2f27: mov    rdx,rax
    0x2cd2f2a: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cd2f2f: add    eax,0xfffffffd
    0x2cd2f32: cmp    eax,0x1
    0x2cd2f35: ja     2cd2f9a
    0x2cd2f37: lea    rdi,[rsp+0x10]
    0x2cd2f3c: mov    esi,0x153e72c2
    0x2cd2f41: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2cd2f46: mov    rdi,r14
    0x2cd2f49: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cd2f4e: lea    rdi,[rsp+0x38]
    0x2cd2f53: mov    esi,0xf06a2af2
    0x2cd2f58: mov    edx,eax
    0x2cd2f5a: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2cd2f5f: mov    edx,DWORD PTR [rsp+0xc]
    0x2cd2f63: lea    rdi,[rsp+0x18]
    0x2cd2f68: mov    esi,0xd6fcf3e4
    0x2cd2f6d: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2cd2f72: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cd2f77: lea    rsi,[rsp+0x38]
    0x2cd2f7c: lea    rdx,[rsp+0x18]
    0x2cd2f81: call   1e578a0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2cd2f86: lea    rdi,[rsp+0x18]
    0x2cd2f8b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cd2f90: lea    rdi,[rsp+0x38]
    0x2cd2f95: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cd2f9a: xor    eax,eax
    0x2cd2f9c: add    rsp,0x58
    0x2cd2fa0: pop    rbx
    0x2cd2fa1: pop    r14
    0x2cd2fa3: ret
    0x2cd2fa4: mov    rbx,rax
    0x2cd2fa7: lea    rdi,[rsp+0x18]
    0x2cd2fac: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cd2fb1: jmp    2cd2fb6
    0x2cd2fb3: mov    rbx,rax
    0x2cd2fb6: lea    rdi,[rsp+0x38]
    0x2cd2fbb: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2cd2fc0: mov    rdi,rbx
    0x2cd2fc3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd2f00";
}
// XP2 pending 0x2cd2fd0
int32 GameCore::Lua::IPlayer::lAttachModifierByID(lua_State * L) {
    /* XP2 assembly
    0x2cd2fd0: push   r15
    0x2cd2fd2: push   r14
    0x2cd2fd4: push   rbx
    0x2cd2fd5: sub    rsp,0x40
    0x2cd2fd9: mov    r14,rdi
    0x2cd2fdc: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cd2fe1: mov    r15,rax
    0x2cd2fe4: test   r15,r15
    0x2cd2fe7: je     2cd308c
    0x2cd2fed: mov    esi,0x2
    0x2cd2ff2: mov    rdi,r14
    0x2cd2ff5: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cd2ffa: mov    rbx,rax
    0x2cd2ffd: xorps  xmm0,xmm0
    0x2cd3000: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cd3005: mov    QWORD PTR [rsp+0x20],0x0
    0x2cd300e: mov    rdi,rbx
    0x2cd3011: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2cd3016: lea    rdi,[rsp+0x10]
    0x2cd301b: mov    rsi,rbx
    0x2cd301e: mov    rdx,rax
    0x2cd3021: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x2cd3026: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cd302b: mov    rdi,rax
    0x2cd302e: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2cd3033: mov    rbx,rax
    0x2cd3036: test   rbx,rbx
    0x2cd3039: je     2cd3082
    0x2cd303b: mov    rdi,rsp
    0x2cd303e: mov    rsi,r15
    0x2cd3041: call   1f24290 <GameEffects::MakeObject(GameCore::Player::Instance const*)@plt>
    0x2cd3046: mov    rdi,rbx
    0x2cd3049: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2cd304e: lea    rdi,[rsp+0x28]
    0x2cd3053: mov    rdx,rsp
    0x2cd3056: lea    rcx,[rsp+0x10]
    0x2cd305b: mov    r8d,0x1
    0x2cd3061: mov    rsi,rax
    0x2cd3064: call   1e18610 <GameEffects::ModifierSystem::AttachModifier(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, bool)@plt>
    0x2cd3069: cmp    DWORD PTR [rsp+0x28],0x0
    0x2cd306e: je     2cd30a8
    0x2cd3070: lea    rdi,[rsp+0x28]
    0x2cd3075: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2cd307a: mov    rdi,rsp
    0x2cd307d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2cd3082: lea    rdi,[rsp+0x10]
    0x2cd3087: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cd308c: mov    esi,0xffffffff
    0x2cd3091: mov    rdi,r14
    0x2cd3094: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd3099: mov    eax,0x1
    0x2cd309e: add    rsp,0x40
    0x2cd30a2: pop    rbx
    0x2cd30a3: pop    r14
    0x2cd30a5: pop    r15
    0x2cd30a7: ret
    0x2cd30a8: mov    rdi,QWORD PTR [rsp+0x30]
    0x2cd30ad: mov    rax,QWORD PTR [rdi]
    0x2cd30b0: call   QWORD PTR [rax+0x10]
    0x2cd30b3: mov    rdi,r14
    0x2cd30b6: mov    esi,eax
    0x2cd30b8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd30bd: lea    rdi,[rsp+0x28]
    0x2cd30c2: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2cd30c7: mov    rdi,rsp
    0x2cd30ca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2cd30cf: lea    rdi,[rsp+0x10]
    0x2cd30d4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cd30d9: jmp    2cd3099
    0x2cd30db: mov    rbx,rax
    0x2cd30de: lea    rdi,[rsp+0x28]
    0x2cd30e3: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2cd30e8: jmp    2cd30f4
    0x2cd30ea: jmp    2cd30ec
    0x2cd30ec: mov    rbx,rax
    0x2cd30ef: jmp    2cd30fc
    0x2cd30f1: mov    rbx,rax
    0x2cd30f4: mov    rdi,rsp
    0x2cd30f7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2cd30fc: lea    rdi,[rsp+0x10]
    0x2cd3101: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cd3106: mov    rdi,rbx
    0x2cd3109: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd2fd0";
}
#endif // XP2 scaffold
