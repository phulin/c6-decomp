
#if 0 // XP2 scaffold
// GameCore::Lua::IMapPlot
// XP2 pending 0x2cc6bf0
void GameCore::Lua::IMapPlot::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cc6bf0: push   rbp
    0x2cc6bf1: push   r15
    0x2cc6bf3: push   r14
    0x2cc6bf5: push   r12
    0x2cc6bf7: push   rbx
    0x2cc6bf8: mov    ebp,esi
    0x2cc6bfa: mov    rbx,rdi
    0x2cc6bfd: mov    rsi,QWORD PTR [rip+0xe5426c]        # 3b1ae70 <GameCore::Lua::IMapPlot::lIsNone(lua_State*)+0xe532b0>
    0x2cc6c04: lea    rcx,[rip+0x2b9bee]        # 2f807f9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x39>
    0x2cc6c0b: xor    edx,edx
    0x2cc6c0d: xor    r8d,r8d
    0x2cc6c10: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6c15: lea    rdx,[rip+0x2b9bde]        # 2f807fa <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3a>
    0x2cc6c1c: mov    rdi,rbx
    0x2cc6c1f: mov    esi,ebp
    0x2cc6c21: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6c26: mov    rsi,QWORD PTR [rip+0xe4cc23]        # 3b13850 <GameCore::Lua::IMapPlot::lGetX(lua_State*)+0xe4a310>
    0x2cc6c2d: lea    rcx,[rip+0x24317d]        # 2f09db1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa1>
    0x2cc6c34: xor    edx,edx
    0x2cc6c36: xor    r8d,r8d
    0x2cc6c39: mov    rdi,rbx
    0x2cc6c3c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6c41: lea    rdx,[rip+0x24316a]        # 2f09db2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa2>
    0x2cc6c48: mov    rdi,rbx
    0x2cc6c4b: mov    esi,ebp
    0x2cc6c4d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6c52: mov    rsi,QWORD PTR [rip+0xe5979f]        # 3b203f8 <GameCore::Lua::IMapPlot::lGetY(lua_State*)+0xe56ea8>
    0x2cc6c59: lea    rcx,[rip+0x243157]        # 2f09db7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa7>
    0x2cc6c60: xor    edx,edx
    0x2cc6c62: xor    r8d,r8d
    0x2cc6c65: mov    rdi,rbx
    0x2cc6c68: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6c6d: lea    rdx,[rip+0x243144]        # 2f09db8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xa8>
    0x2cc6c74: mov    rdi,rbx
    0x2cc6c77: mov    esi,ebp
    0x2cc6c79: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6c7e: mov    rsi,QWORD PTR [rip+0xe42efb]        # 3b09b80 <GameCore::Lua::IMapPlot::lIsAt(lua_State*)+0xe40620>
    0x2cc6c85: lea    rcx,[rip+0x2b9e38]        # 2f80ac4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x304>
    0x2cc6c8c: xor    edx,edx
    0x2cc6c8e: xor    r8d,r8d
    0x2cc6c91: mov    rdi,rbx
    0x2cc6c94: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6c99: lea    rdx,[rip+0x2b9e25]        # 2f80ac5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x305>
    0x2cc6ca0: mov    rdi,rbx
    0x2cc6ca3: mov    esi,ebp
    0x2cc6ca5: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6caa: mov    rsi,QWORD PTR [rip+0xe4cc87]        # 3b13938 <GameCore::Lua::IMapPlot::lGetIndex(lua_State*)+0xe4a3c8>
    0x2cc6cb1: lea    rcx,[rip+0x2b8171]        # 2f7ee29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x109>
    0x2cc6cb8: xor    edx,edx
    0x2cc6cba: xor    r8d,r8d
    0x2cc6cbd: mov    rdi,rbx
    0x2cc6cc0: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6cc5: lea    rdx,[rip+0x2b815e]        # 2f7ee2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x10a>
    0x2cc6ccc: mov    rdi,rbx
    0x2cc6ccf: mov    esi,ebp
    0x2cc6cd1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6cd6: mov    rsi,QWORD PTR [rip+0xe4469b]        # 3b0b378 <GameCore::Lua::IMapPlot::lGetComponentID(lua_State*)+0xe43788>
    0x2cc6cdd: lea    rcx,[rip+0x2432aa]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x2cc6ce4: xor    edx,edx
    0x2cc6ce6: xor    r8d,r8d
    0x2cc6ce9: mov    rdi,rbx
    0x2cc6cec: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6cf1: lea    rdx,[rip+0x243297]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2cc6cf8: mov    rdi,rbx
    0x2cc6cfb: mov    esi,ebp
    0x2cc6cfd: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6d02: mov    rsi,QWORD PTR [rip+0xe58967]        # 3b1f670 <GameCore::Lua::IMapPlot::lGetArea(lua_State*)+0xe57a40>
    0x2cc6d09: lea    rcx,[rip+0x2b9dba]        # 2f80aca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x30a>
    0x2cc6d10: xor    edx,edx
    0x2cc6d12: xor    r8d,r8d
    0x2cc6d15: mov    rdi,rbx
    0x2cc6d18: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6d1d: lea    rdx,[rip+0x2b9da7]        # 2f80acb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x30b>
    0x2cc6d24: mov    rdi,rbx
    0x2cc6d27: mov    esi,ebp
    0x2cc6d29: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6d2e: mov    rsi,QWORD PTR [rip+0xe4578b]        # 3b0c4c0 <GameCore::Lua::IMapPlot::lGetAreaID(lua_State*)+0xe44860>
    0x2cc6d35: lea    rcx,[rip+0x2b9d97]        # 2f80ad3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x313>
    0x2cc6d3c: xor    edx,edx
    0x2cc6d3e: xor    r8d,r8d
    0x2cc6d41: mov    rdi,rbx
    0x2cc6d44: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6d49: lea    rdx,[rip+0x2b9d84]        # 2f80ad4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x314>
    0x2cc6d50: mov    rdi,rbx
    0x2cc6d53: mov    esi,ebp
    0x2cc6d55: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6d5a: mov    rsi,QWORD PTR [rip+0xe5764f]        # 3b1e3b0 <GameCore::Lua::IMapPlot::lGetOwner(lua_State*)+0xe54e30>
    0x2cc6d61: lea    rcx,[rip+0x243078]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x2cc6d68: xor    edx,edx
    0x2cc6d6a: xor    r8d,r8d
    0x2cc6d6d: mov    rdi,rbx
    0x2cc6d70: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6d75: lea    rdx,[rip+0x243065]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2cc6d7c: mov    rdi,rbx
    0x2cc6d7f: mov    esi,ebp
    0x2cc6d81: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6d86: mov    rsi,QWORD PTR [rip+0xe40c93]        # 3b07a20 <GameCore::Lua::IMapPlot::lIsOwned(lua_State*)+0xe3e490>
    0x2cc6d8d: lea    rcx,[rip+0x2b9d4a]        # 2f80ade <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x31e>
    0x2cc6d94: xor    edx,edx
    0x2cc6d96: xor    r8d,r8d
    0x2cc6d99: mov    rdi,rbx
    0x2cc6d9c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6da1: lea    rdx,[rip+0x2b9d37]        # 2f80adf <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x31f>
    0x2cc6da8: mov    rdi,rbx
    0x2cc6dab: mov    esi,ebp
    0x2cc6dad: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6db2: mov    rsi,QWORD PTR [rip+0xe5156f]        # 3b18328 <GameCore::Lua::IMapPlot::lIsFlatlands(lua_State*)+0xe4ed88>
    0x2cc6db9: lea    rcx,[rip+0x2b9d27]        # 2f80ae7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x327>
    0x2cc6dc0: xor    edx,edx
    0x2cc6dc2: xor    r8d,r8d
    0x2cc6dc5: mov    rdi,rbx
    0x2cc6dc8: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6dcd: lea    rdx,[rip+0x2b9d14]        # 2f80ae8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x328>
    0x2cc6dd4: mov    rdi,rbx
    0x2cc6dd7: mov    esi,ebp
    0x2cc6dd9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6dde: mov    rsi,QWORD PTR [rip+0xe523bb]        # 3b191a0 <GameCore::Lua::IMapPlot::lIsHills(lua_State*)+0xe4fbf0>
    0x2cc6de5: lea    rcx,[rip+0x2b9d08]        # 2f80af4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x334>
    0x2cc6dec: xor    edx,edx
    0x2cc6dee: xor    r8d,r8d
    0x2cc6df1: mov    rdi,rbx
    0x2cc6df4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6df9: lea    rdx,[rip+0x2b9cf5]        # 2f80af5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x335>
    0x2cc6e00: mov    rdi,rbx
    0x2cc6e03: mov    esi,ebp
    0x2cc6e05: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6e0a: mov    rsi,QWORD PTR [rip+0xe47c97]        # 3b0eaa8 <GameCore::Lua::IMapPlot::lIsOpenGround(lua_State*)+0xe454e8>
    0x2cc6e11: lea    rcx,[rip+0x2b9ce5]        # 2f80afd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x33d>
    0x2cc6e18: xor    edx,edx
    0x2cc6e1a: xor    r8d,r8d
    0x2cc6e1d: mov    rdi,rbx
    0x2cc6e20: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6e25: lea    rdx,[rip+0x2b9cd2]        # 2f80afe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x33e>
    0x2cc6e2c: mov    rdi,rbx
    0x2cc6e2f: mov    esi,ebp
    0x2cc6e31: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6e36: mov    rsi,QWORD PTR [rip+0xe44253]        # 3b0b090 <GameCore::Lua::IMapPlot::lIsRoughGround(lua_State*)+0xe41ac0>
    0x2cc6e3d: lea    rcx,[rip+0x2b9cc7]        # 2f80b0b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x34b>
    0x2cc6e44: xor    edx,edx
    0x2cc6e46: xor    r8d,r8d
    0x2cc6e49: mov    rdi,rbx
    0x2cc6e4c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6e51: lea    rdx,[rip+0x2b9cb4]        # 2f80b0c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x34c>
    0x2cc6e58: mov    rdi,rbx
    0x2cc6e5b: mov    esi,ebp
    0x2cc6e5d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6e62: mov    rsi,QWORD PTR [rip+0xe3f167]        # 3b05fd0 <GameCore::Lua::IMapPlot::lIsMountain(lua_State*)+0xe3c9f0>
    0x2cc6e69: lea    rcx,[rip+0x2b9caa]        # 2f80b1a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x35a>
    0x2cc6e70: xor    edx,edx
    0x2cc6e72: xor    r8d,r8d
    0x2cc6e75: mov    rdi,rbx
    0x2cc6e78: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6e7d: lea    rdx,[rip+0x2b9c97]        # 2f80b1b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x35b>
    0x2cc6e84: mov    rdi,rbx
    0x2cc6e87: mov    esi,ebp
    0x2cc6e89: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6e8e: mov    rsi,QWORD PTR [rip+0xe55043]        # 3b1bed8 <GameCore::Lua::IMapPlot::lIsCanyon(lua_State*)+0xe528e8>
    0x2cc6e95: lea    rcx,[rip+0x2b9c8a]        # 2f80b26 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x366>
    0x2cc6e9c: xor    edx,edx
    0x2cc6e9e: xor    r8d,r8d
    0x2cc6ea1: mov    rdi,rbx
    0x2cc6ea4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6ea9: lea    rdx,[rip+0x2b9c77]        # 2f80b27 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x367>
    0x2cc6eb0: mov    rdi,rbx
    0x2cc6eb3: mov    esi,ebp
    0x2cc6eb5: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6eba: mov    rsi,QWORD PTR [rip+0xe4bd97]        # 3b12c58 <GameCore::Lua::IMapPlot::lIsRiver(lua_State*)+0xe49658>
    0x2cc6ec1: lea    rcx,[rip+0x2b9c68]        # 2f80b30 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x370>
    0x2cc6ec8: xor    edx,edx
    0x2cc6eca: xor    r8d,r8d
    0x2cc6ecd: mov    rdi,rbx
    0x2cc6ed0: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6ed5: lea    rdx,[rip+0x2b9c55]        # 2f80b31 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x371>
    0x2cc6edc: mov    rdi,rbx
    0x2cc6edf: mov    esi,ebp
    0x2cc6ee1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6ee6: mov    rsi,QWORD PTR [rip+0xe4aae3]        # 3b119d0 <GameCore::Lua::IMapPlot::lIsWater(lua_State*)+0xe483c0>
    0x2cc6eed: lea    rcx,[rip+0x2b992e]        # 2f80822 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x62>
    0x2cc6ef4: xor    edx,edx
    0x2cc6ef6: xor    r8d,r8d
    0x2cc6ef9: mov    rdi,rbx
    0x2cc6efc: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6f01: lea    rdx,[rip+0x2b991b]        # 2f80823 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x63>
    0x2cc6f08: mov    rdi,rbx
    0x2cc6f0b: mov    esi,ebp
    0x2cc6f0d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6f12: mov    rsi,QWORD PTR [rip+0xe55e6f]        # 3b1cd88 <GameCore::Lua::IMapPlot::lIsShallowWater(lua_State*)+0xe53768>
    0x2cc6f19: lea    rcx,[rip+0x2b9c19]        # 2f80b39 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x379>
    0x2cc6f20: xor    edx,edx
    0x2cc6f22: xor    r8d,r8d
    0x2cc6f25: mov    rdi,rbx
    0x2cc6f28: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6f2d: lea    rdx,[rip+0x2b9c06]        # 2f80b3a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x37a>
    0x2cc6f34: mov    rdi,rbx
    0x2cc6f37: mov    esi,ebp
    0x2cc6f39: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6f3e: mov    rsi,QWORD PTR [rip+0xe5181b]        # 3b18760 <GameCore::Lua::IMapPlot::lIsLake(lua_State*)+0xe4f130>
    0x2cc6f45: lea    rcx,[rip+0x2b9bfd]        # 2f80b49 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x389>
    0x2cc6f4c: xor    edx,edx
    0x2cc6f4e: xor    r8d,r8d
    0x2cc6f51: mov    rdi,rbx
    0x2cc6f54: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6f59: lea    rdx,[rip+0x2b9bea]        # 2f80b4a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x38a>
    0x2cc6f60: mov    rdi,rbx
    0x2cc6f63: mov    esi,ebp
    0x2cc6f65: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6f6a: mov    rsi,QWORD PTR [rip+0xe564cf]        # 3b1d440 <GameCore::Lua::IMapPlot::lIsFreshWater(lua_State*)+0xe53e00>
    0x2cc6f71: lea    rcx,[rip+0x2b9bd9]        # 2f80b51 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x391>
    0x2cc6f78: xor    edx,edx
    0x2cc6f7a: xor    r8d,r8d
    0x2cc6f7d: mov    rdi,rbx
    0x2cc6f80: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6f85: lea    rdx,[rip+0x2b9bc6]        # 2f80b52 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x392>
    0x2cc6f8c: mov    rdi,rbx
    0x2cc6f8f: mov    esi,ebp
    0x2cc6f91: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6f96: mov    rsi,QWORD PTR [rip+0xe533f3]        # 3b1a390 <GameCore::Lua::IMapPlot::lIsImpassable(lua_State*)+0xe50d40>
    0x2cc6f9d: lea    rcx,[rip+0x2b9bbb]        # 2f80b5f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x39f>
    0x2cc6fa4: xor    edx,edx
    0x2cc6fa6: xor    r8d,r8d
    0x2cc6fa9: mov    rdi,rbx
    0x2cc6fac: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6fb1: lea    rdx,[rip+0x2b9ba8]        # 2f80b60 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3a0>
    0x2cc6fb8: mov    rdi,rbx
    0x2cc6fbb: mov    esi,ebp
    0x2cc6fbd: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6fc2: mov    rsi,QWORD PTR [rip+0xe3f54f]        # 3b06518 <GameCore::Lua::IMapPlot::lIsNaturalWonder(lua_State*)+0xe3ceb8>
    0x2cc6fc9: lea    rcx,[rip+0x2b9b9d]        # 2f80b6d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3ad>
    0x2cc6fd0: xor    edx,edx
    0x2cc6fd2: xor    r8d,r8d
    0x2cc6fd5: mov    rdi,rbx
    0x2cc6fd8: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6fdd: lea    rdx,[rip+0x2b9b8a]        # 2f80b6e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3ae>
    0x2cc6fe4: mov    rdi,rbx
    0x2cc6fe7: mov    esi,ebp
    0x2cc6fe9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc6fee: mov    rsi,QWORD PTR [rip+0xe412e3]        # 3b082d8 <GameCore::Lua::IMapPlot::lIsStartingPlot(lua_State*)+0xe3ec68>
    0x2cc6ff5: lea    rcx,[rip+0x2b9b82]        # 2f80b7e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3be>
    0x2cc6ffc: xor    edx,edx
    0x2cc6ffe: xor    r8d,r8d
    0x2cc7001: mov    rdi,rbx
    0x2cc7004: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7009: lea    rdx,[rip+0x2b9b6f]        # 2f80b7f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3bf>
    0x2cc7010: mov    rdi,rbx
    0x2cc7013: mov    esi,ebp
    0x2cc7015: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc701a: mov    rsi,QWORD PTR [rip+0xe3fa5f]        # 3b06a80 <GameCore::Lua::IMapPlot::lGetWorkerCount(lua_State*)+0xe3d400>
    0x2cc7021: lea    rcx,[rip+0x2b9b66]        # 2f80b8e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3ce>
    0x2cc7028: xor    edx,edx
    0x2cc702a: xor    r8d,r8d
    0x2cc702d: mov    rdi,rbx
    0x2cc7030: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7035: lea    rdx,[rip+0x2b9b53]        # 2f80b8f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3cf>
    0x2cc703c: mov    rdi,rbx
    0x2cc703f: mov    esi,ebp
    0x2cc7041: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7046: mov    rsi,QWORD PTR [rip+0xe538ab]        # 3b1a8f8 <GameCore::Lua::IMapPlot::lIsCity(lua_State*)+0xe51268>
    0x2cc704d: lea    rcx,[rip+0x2b9b4a]        # 2f80b9e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3de>
    0x2cc7054: xor    edx,edx
    0x2cc7056: xor    r8d,r8d
    0x2cc7059: mov    rdi,rbx
    0x2cc705c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7061: lea    rdx,[rip+0x2b9b37]        # 2f80b9f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3df>
    0x2cc7068: mov    rdi,rbx
    0x2cc706b: mov    esi,ebp
    0x2cc706d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7072: mov    rsi,QWORD PTR [rip+0xe4855f]        # 3b0f5d8 <GameCore::Lua::IMapPlot::lIsUnit(lua_State*)+0xe45f38>
    0x2cc7079: lea    rcx,[rip+0x2b9b26]        # 2f80ba6 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3e6>
    0x2cc7080: xor    edx,edx
    0x2cc7082: xor    r8d,r8d
    0x2cc7085: mov    rdi,rbx
    0x2cc7088: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc708d: lea    rdx,[rip+0x2b9b13]        # 2f80ba7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3e7>
    0x2cc7094: mov    rdi,rbx
    0x2cc7097: mov    esi,ebp
    0x2cc7099: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc709e: mov    rsi,QWORD PTR [rip+0xe5314b]        # 3b1a1f0 <GameCore::Lua::IMapPlot::lGetUnitCount(lua_State*)+0xe50b40>
    0x2cc70a5: lea    rcx,[rip+0x2b9b02]        # 2f80bae <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3ee>
    0x2cc70ac: xor    edx,edx
    0x2cc70ae: xor    r8d,r8d
    0x2cc70b1: mov    rdi,rbx
    0x2cc70b4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc70b9: lea    rdx,[rip+0x2b9aef]        # 2f80baf <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3ef>
    0x2cc70c0: mov    rdi,rbx
    0x2cc70c3: mov    esi,ebp
    0x2cc70c5: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc70ca: mov    rsi,QWORD PTR [rip+0xe51e07]        # 3b18ed8 <GameCore::Lua::IMapPlot::lIsRiverAdjacent(lua_State*)+0xe4f818>
    0x2cc70d1: lea    rcx,[rip+0x2b9ae4]        # 2f80bbc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3fc>
    0x2cc70d8: xor    edx,edx
    0x2cc70da: xor    r8d,r8d
    0x2cc70dd: mov    rdi,rbx
    0x2cc70e0: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc70e5: lea    rdx,[rip+0x2b9ad1]        # 2f80bbd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3fd>
    0x2cc70ec: mov    rdi,rbx
    0x2cc70ef: mov    esi,ebp
    0x2cc70f1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc70f6: mov    rsi,QWORD PTR [rip+0xe41ffb]        # 3b090f8 <GameCore::Lua::IMapPlot::lIsRiverSide(lua_State*)+0xe3fa28>
    0x2cc70fd: lea    rcx,[rip+0x2b9ac9]        # 2f80bcd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x40d>
    0x2cc7104: xor    edx,edx
    0x2cc7106: xor    r8d,r8d
    0x2cc7109: mov    rdi,rbx
    0x2cc710c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7111: lea    rdx,[rip+0x2b9ab6]        # 2f80bce <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x40e>
    0x2cc7118: mov    rdi,rbx
    0x2cc711b: mov    esi,ebp
    0x2cc711d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7122: mov    rsi,QWORD PTR [rip+0xe59777]        # 3b208a0 <GameCore::Lua::IMapPlot::lIsRiverConnection(lua_State*)+0xe571c0>
    0x2cc7129: lea    rcx,[rip+0x2b9aaa]        # 2f80bda <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x41a>
    0x2cc7130: xor    edx,edx
    0x2cc7132: xor    r8d,r8d
    0x2cc7135: mov    rdi,rbx
    0x2cc7138: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc713d: lea    rdx,[rip+0x2b9a97]        # 2f80bdb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x41b>
    0x2cc7144: mov    rdi,rbx
    0x2cc7147: mov    esi,ebp
    0x2cc7149: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc714e: mov    rsi,QWORD PTR [rip+0xe4410b]        # 3b0b260 <GameCore::Lua::IMapPlot::lIsNEOfRiver(lua_State*)+0xe41b70>
    0x2cc7155: lea    rcx,[rip+0x2b9a91]        # 2f80bed <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x42d>
    0x2cc715c: xor    edx,edx
    0x2cc715e: xor    r8d,r8d
    0x2cc7161: mov    rdi,rbx
    0x2cc7164: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7169: lea    rdx,[rip+0x2b9a7e]        # 2f80bee <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x42e>
    0x2cc7170: mov    rdi,rbx
    0x2cc7173: mov    esi,ebp
    0x2cc7175: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc717a: mov    rsi,QWORD PTR [rip+0xe541cf]        # 3b1b350 <GameCore::Lua::IMapPlot::lIsWOfRiver(lua_State*)+0xe51c50>
    0x2cc7181: lea    rcx,[rip+0x2b9a72]        # 2f80bfa <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x43a>
    0x2cc7188: xor    edx,edx
    0x2cc718a: xor    r8d,r8d
    0x2cc718d: mov    rdi,rbx
    0x2cc7190: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7195: lea    rdx,[rip+0x2b9a5f]        # 2f80bfb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x43b>
    0x2cc719c: mov    rdi,rbx
    0x2cc719f: mov    esi,ebp
    0x2cc71a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc71a6: mov    rsi,QWORD PTR [rip+0xe40e1b]        # 3b07fc8 <GameCore::Lua::IMapPlot::lIsNWOfRiver(lua_State*)+0xe3e8b8>
    0x2cc71ad: lea    rcx,[rip+0x2b9a52]        # 2f80c06 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x446>
    0x2cc71b4: xor    edx,edx
    0x2cc71b6: xor    r8d,r8d
    0x2cc71b9: mov    rdi,rbx
    0x2cc71bc: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc71c1: lea    rdx,[rip+0x2b9a3f]        # 2f80c07 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x447>
    0x2cc71c8: mov    rdi,rbx
    0x2cc71cb: mov    esi,ebp
    0x2cc71cd: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc71d2: mov    rsi,QWORD PTR [rip+0xe560e7]        # 3b1d2c0 <GameCore::Lua::IMapPlot::lGetRiverEFlowDirection(lua_State*)+0xe53ba0>
    0x2cc71d9: lea    rcx,[rip+0x2b9a33]        # 2f80c13 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x453>
    0x2cc71e0: xor    edx,edx
    0x2cc71e2: xor    r8d,r8d
    0x2cc71e5: mov    rdi,rbx
    0x2cc71e8: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc71ed: lea    rdx,[rip+0x2b9a20]        # 2f80c14 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x454>
    0x2cc71f4: mov    rdi,rbx
    0x2cc71f7: mov    esi,ebp
    0x2cc71f9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc71fe: mov    rsi,QWORD PTR [rip+0xe4e7b3]        # 3b159b8 <GameCore::Lua::IMapPlot::lGetRiverSEFlowDirection(lua_State*)+0xe4c288>
    0x2cc7205: lea    rcx,[rip+0x2b9a1f]        # 2f80c2b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x46b>
    0x2cc720c: xor    edx,edx
    0x2cc720e: xor    r8d,r8d
    0x2cc7211: mov    rdi,rbx
    0x2cc7214: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7219: lea    rdx,[rip+0x2b9a0c]        # 2f80c2c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x46c>
    0x2cc7220: mov    rdi,rbx
    0x2cc7223: mov    esi,ebp
    0x2cc7225: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc722a: mov    rsi,QWORD PTR [rip+0xe48837]        # 3b0fa68 <GameCore::Lua::IMapPlot::lGetRiverSWFlowDirection(lua_State*)+0xe46328>
    0x2cc7231: lea    rcx,[rip+0x2b9a0c]        # 2f80c44 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x484>
    0x2cc7238: xor    edx,edx
    0x2cc723a: xor    r8d,r8d
    0x2cc723d: mov    rdi,rbx
    0x2cc7240: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7245: lea    rdx,[rip+0x2b99f9]        # 2f80c45 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x485>
    0x2cc724c: mov    rdi,rbx
    0x2cc724f: mov    esi,ebp
    0x2cc7251: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7256: mov    rsi,QWORD PTR [rip+0xe523fb]        # 3b19658 <GameCore::Lua::IMapPlot::lGetRiverCrossingCount(lua_State*)+0xe4ff08>
    0x2cc725d: lea    rcx,[rip+0x2b99f9]        # 2f80c5d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x49d>
    0x2cc7264: xor    edx,edx
    0x2cc7266: xor    r8d,r8d
    0x2cc7269: mov    rdi,rbx
    0x2cc726c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7271: lea    rdx,[rip+0x2b99e6]        # 2f80c5e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x49e>
    0x2cc7278: mov    rdi,rbx
    0x2cc727b: mov    esi,ebp
    0x2cc727d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7282: mov    rsi,QWORD PTR [rip+0xe50347]        # 3b175d0 <GameCore::Lua::IMapPlot::lIsRiverCrossing(lua_State*)+0xe4de70>
    0x2cc7289: lea    rcx,[rip+0x2b99e4]        # 2f80c74 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4b4>
    0x2cc7290: xor    edx,edx
    0x2cc7292: xor    r8d,r8d
    0x2cc7295: mov    rdi,rbx
    0x2cc7298: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc729d: lea    rdx,[rip+0x2b99d1]        # 2f80c75 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4b5>
    0x2cc72a4: mov    rdi,rbx
    0x2cc72a7: mov    esi,ebp
    0x2cc72a9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc72ae: mov    rsi,QWORD PTR [rip+0xe4f76b]        # 3b16a20 <GameCore::Lua::IMapPlot::lIsRiverCrossingToPlot(lua_State*)+0xe4ed70>
    0x2cc72b5: lea    rcx,[rip+0x2b99c9]        # 2f80c85 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4c5>
    0x2cc72bc: xor    edx,edx
    0x2cc72be: xor    r8d,r8d
    0x2cc72c1: mov    rdi,rbx
    0x2cc72c4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc72c9: lea    rdx,[rip+0x2b99b6]        # 2f80c86 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4c6>
    0x2cc72d0: mov    rdi,rbx
    0x2cc72d3: mov    esi,ebp
    0x2cc72d5: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc72da: mov    rsi,QWORD PTR [rip+0xe424b7]        # 3b09798 <GameCore::Lua::IMapPlot::lIsRiverCrossingFlowClockwise(lua_State*)+0xe41a38>
    0x2cc72e1: lea    rcx,[rip+0x2b99b4]        # 2f80c9c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4dc>
    0x2cc72e8: xor    edx,edx
    0x2cc72ea: xor    r8d,r8d
    0x2cc72ed: mov    rdi,rbx
    0x2cc72f0: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc72f5: lea    rdx,[rip+0x2b99a1]        # 2f80c9d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4dd>
    0x2cc72fc: mov    rdi,rbx
    0x2cc72ff: mov    esi,ebp
    0x2cc7301: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7306: mov    rsi,QWORD PTR [rip+0xe434a3]        # 3b0a7b0 <GameCore::Lua::IMapPlot::lIsNEOfCliff(lua_State*)+0xe41040>
    0x2cc730d: lea    rcx,[rip+0x2b99a6]        # 2f80cba <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4fa>
    0x2cc7314: xor    edx,edx
    0x2cc7316: xor    r8d,r8d
    0x2cc7319: mov    rdi,rbx
    0x2cc731c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7321: lea    rdx,[rip+0x2b9993]        # 2f80cbb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4fb>
    0x2cc7328: mov    rdi,rbx
    0x2cc732b: mov    esi,ebp
    0x2cc732d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7332: mov    rsi,QWORD PTR [rip+0xe54687]        # 3b1b9c0 <GameCore::Lua::IMapPlot::lIsWOfCliff(lua_State*)+0xe52240>
    0x2cc7339: lea    rcx,[rip+0x2b9987]        # 2f80cc7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x507>
    0x2cc7340: xor    edx,edx
    0x2cc7342: xor    r8d,r8d
    0x2cc7345: mov    rdi,rbx
    0x2cc7348: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc734d: lea    rdx,[rip+0x2b9974]        # 2f80cc8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x508>
    0x2cc7354: mov    rdi,rbx
    0x2cc7357: mov    esi,ebp
    0x2cc7359: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc735e: mov    rsi,QWORD PTR [rip+0xe55c8b]        # 3b1cff0 <GameCore::Lua::IMapPlot::lIsNWOfCliff(lua_State*)+0xe53860>
    0x2cc7365: lea    rcx,[rip+0x2b9967]        # 2f80cd3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x513>
    0x2cc736c: xor    edx,edx
    0x2cc736e: xor    r8d,r8d
    0x2cc7371: mov    rdi,rbx
    0x2cc7374: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7379: lea    rdx,[rip+0x2b9954]        # 2f80cd4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x514>
    0x2cc7380: mov    rdi,rbx
    0x2cc7383: mov    esi,ebp
    0x2cc7385: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc738a: mov    r14,QWORD PTR [rip+0xe52faf]        # 3b1a340 <GameCore::Lua::IMapPlot::lIsCoastalLand(lua_State*)+0xe50ba0>
    0x2cc7391: lea    r15,[rip+0x2b9948]        # 2f80ce0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x520>
    0x2cc7398: xor    edx,edx
    0x2cc739a: xor    r8d,r8d
    0x2cc739d: mov    rdi,rbx
    0x2cc73a0: mov    rsi,r14
    0x2cc73a3: mov    rcx,r15
    0x2cc73a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc73ab: lea    r12,[rip+0x2b992f]        # 2f80ce1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x521>
    0x2cc73b2: mov    rdi,rbx
    0x2cc73b5: mov    esi,ebp
    0x2cc73b7: mov    rdx,r12
    0x2cc73ba: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc73bf: mov    rsi,QWORD PTR [rip+0xe449da]        # 3b0bda0 <GameCore::Lua::IMapPlot::lGetResourceType(lua_State*)+0xe43ff0>
    0x2cc73c6: lea    rcx,[rip+0x2b9922]        # 2f80cef <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x52f>
    0x2cc73cd: xor    edx,edx
    0x2cc73cf: xor    r8d,r8d
    0x2cc73d2: mov    rdi,rbx
    0x2cc73d5: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc73da: lea    rdx,[rip+0x2b990f]        # 2f80cf0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x530>
    0x2cc73e1: mov    rdi,rbx
    0x2cc73e4: mov    esi,ebp
    0x2cc73e6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc73eb: mov    rsi,QWORD PTR [rip+0xe5a926]        # 3b21d18 <GameCore::Lua::IMapPlot::lGetResourceTypeHash(lua_State*)+0xe59f28>
    0x2cc73f2: lea    rcx,[rip+0x2b9907]        # 2f80d00 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x540>
    0x2cc73f9: xor    edx,edx
    0x2cc73fb: xor    r8d,r8d
    0x2cc73fe: mov    rdi,rbx
    0x2cc7401: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7406: lea    rdx,[rip+0x2b98f4]        # 2f80d01 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x541>
    0x2cc740d: mov    rdi,rbx
    0x2cc7410: mov    esi,ebp
    0x2cc7412: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7417: mov    rsi,QWORD PTR [rip+0xe4129a]        # 3b086b8 <GameCore::Lua::IMapPlot::lGetResourceCount(lua_State*)+0xe3ef08>
    0x2cc741e: lea    rcx,[rip+0x2b942e]        # 2f80853 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x93>
    0x2cc7425: xor    edx,edx
    0x2cc7427: xor    r8d,r8d
    0x2cc742a: mov    rdi,rbx
    0x2cc742d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7432: lea    rdx,[rip+0x2b941b]        # 2f80854 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x94>
    0x2cc7439: mov    rdi,rbx
    0x2cc743c: mov    esi,ebp
    0x2cc743e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7443: mov    rsi,QWORD PTR [rip+0xe4ea4e]        # 3b15e98 <GameCore::Lua::IMapPlot::lGetRouteType(lua_State*)+0xe4c6d8>
    0x2cc744a: lea    rcx,[rip+0x2b98c4]        # 2f80d15 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x555>
    0x2cc7451: xor    edx,edx
    0x2cc7453: xor    r8d,r8d
    0x2cc7456: mov    rdi,rbx
    0x2cc7459: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc745e: lea    rdx,[rip+0x2b98b1]        # 2f80d16 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x556>
    0x2cc7465: mov    rdi,rbx
    0x2cc7468: mov    esi,ebp
    0x2cc746a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc746f: mov    rsi,QWORD PTR [rip+0xe3f1d2]        # 3b06648 <GameCore::Lua::IMapPlot::lIsRoute(lua_State*)+0xe3ce78>
    0x2cc7476: lea    rcx,[rip+0x2b98a6]        # 2f80d23 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x563>
    0x2cc747d: xor    edx,edx
    0x2cc747f: xor    r8d,r8d
    0x2cc7482: mov    rdi,rbx
    0x2cc7485: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc748a: lea    rdx,[rip+0x2b9893]        # 2f80d24 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x564>
    0x2cc7491: mov    rdi,rbx
    0x2cc7494: mov    esi,ebp
    0x2cc7496: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc749b: mov    rsi,QWORD PTR [rip+0xe489ce]        # 3b0fe70 <GameCore::Lua::IMapPlot::lIsRoutePillaged(lua_State*)+0xe46690>
    0x2cc74a2: lea    rcx,[rip+0x2b9883]        # 2f80d2c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x56c>
    0x2cc74a9: xor    edx,edx
    0x2cc74ab: xor    r8d,r8d
    0x2cc74ae: mov    rdi,rbx
    0x2cc74b1: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc74b6: lea    rdx,[rip+0x2b9870]        # 2f80d2d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x56d>
    0x2cc74bd: mov    rdi,rbx
    0x2cc74c0: mov    esi,ebp
    0x2cc74c2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc74c7: mov    rsi,QWORD PTR [rip+0xe4cea2]        # 3b14370 <GameCore::Lua::IMapPlot::lGetFeatureType(lua_State*)+0xe4c520>
    0x2cc74ce: lea    rcx,[rip+0x2b9868]        # 2f80d3d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x57d>
    0x2cc74d5: xor    edx,edx
    0x2cc74d7: xor    r8d,r8d
    0x2cc74da: mov    rdi,rbx
    0x2cc74dd: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc74e2: lea    rdx,[rip+0x2b9855]        # 2f80d3e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x57e>
    0x2cc74e9: mov    rdi,rbx
    0x2cc74ec: mov    esi,ebp
    0x2cc74ee: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc74f3: mov    rsi,QWORD PTR [rip+0xe4c17e]        # 3b13678 <GameCore::Lua::IMapPlot::lHasFeatureBeenAdded(lua_State*)+0xe49e88>
    0x2cc74fa: lea    rcx,[rip+0x2b984c]        # 2f80d4d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x58d>
    0x2cc7501: xor    edx,edx
    0x2cc7503: xor    r8d,r8d
    0x2cc7506: mov    rdi,rbx
    0x2cc7509: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc750e: lea    rdx,[rip+0x2b9839]        # 2f80d4e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x58e>
    0x2cc7515: mov    rdi,rbx
    0x2cc7518: mov    esi,ebp
    0x2cc751a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc751f: mov    rsi,QWORD PTR [rip+0xe4f02a]        # 3b16550 <GameCore::Lua::IMapPlot::lGetFeature(lua_State*)+0xe4e6c0>
    0x2cc7526: lea    rcx,[rip+0x2b9835]        # 2f80d62 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5a2>
    0x2cc752d: xor    edx,edx
    0x2cc752f: xor    r8d,r8d
    0x2cc7532: mov    rdi,rbx
    0x2cc7535: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc753a: lea    rdx,[rip+0x2b9822]        # 2f80d63 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5a3>
    0x2cc7541: mov    rdi,rbx
    0x2cc7544: mov    esi,ebp
    0x2cc7546: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc754b: mov    rsi,QWORD PTR [rip+0xe5a69e]        # 3b21bf0 <GameCore::Lua::IMapPlot::lGetTerrainType(lua_State*)+0xe59d20>
    0x2cc7552: lea    rcx,[rip+0x2b9815]        # 2f80d6e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5ae>
    0x2cc7559: xor    edx,edx
    0x2cc755b: xor    r8d,r8d
    0x2cc755e: mov    rdi,rbx
    0x2cc7561: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7566: lea    rdx,[rip+0x2b9802]        # 2f80d6f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5af>
    0x2cc756d: mov    rdi,rbx
    0x2cc7570: mov    esi,ebp
    0x2cc7572: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7577: mov    rsi,QWORD PTR [rip+0xe5470a]        # 3b1bc88 <GameCore::Lua::IMapPlot::lGetTerrainClassType(lua_State*)+0xe53d78>
    0x2cc757e: lea    rcx,[rip+0x2b97f9]        # 2f80d7e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5be>
    0x2cc7585: xor    edx,edx
    0x2cc7587: xor    r8d,r8d
    0x2cc758a: mov    rdi,rbx
    0x2cc758d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7592: lea    rdx,[rip+0x2b97e6]        # 2f80d7f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5bf>
    0x2cc7599: mov    rdi,rbx
    0x2cc759c: mov    esi,ebp
    0x2cc759e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc75a3: mov    rsi,QWORD PTR [rip+0xe43ad6]        # 3b0b080 <GameCore::Lua::IMapPlot::lGetImprovementType(lua_State*)+0xe41880>
    0x2cc75aa: lea    rcx,[rip+0x2b97e2]        # 2f80d93 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5d3>
    0x2cc75b1: xor    edx,edx
    0x2cc75b3: xor    r8d,r8d
    0x2cc75b6: mov    rdi,rbx
    0x2cc75b9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc75be: lea    rdx,[rip+0x2b97cf]        # 2f80d94 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5d4>
    0x2cc75c5: mov    rdi,rbx
    0x2cc75c8: mov    esi,ebp
    0x2cc75ca: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc75cf: mov    rsi,QWORD PTR [rip+0xe4df12]        # 3b154e8 <GameCore::Lua::IMapPlot::lIsImprovementPillaged(lua_State*)+0xe4bcd8>
    0x2cc75d6: lea    rcx,[rip+0x2b97ca]        # 2f80da7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5e7>
    0x2cc75dd: xor    edx,edx
    0x2cc75df: xor    r8d,r8d
    0x2cc75e2: mov    rdi,rbx
    0x2cc75e5: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc75ea: lea    rdx,[rip+0x2b97b7]        # 2f80da8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5e8>
    0x2cc75f1: mov    rdi,rbx
    0x2cc75f4: mov    esi,ebp
    0x2cc75f6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc75fb: mov    rsi,QWORD PTR [rip+0xe5a98e]        # 3b21f90 <GameCore::Lua::IMapPlot::lGetImprovementOwner(lua_State*)+0xe58770>
    0x2cc7602: lea    rcx,[rip+0x2b97b5]        # 2f80dbe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5fe>
    0x2cc7609: xor    edx,edx
    0x2cc760b: xor    r8d,r8d
    0x2cc760e: mov    rdi,rbx
    0x2cc7611: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7616: lea    rdx,[rip+0x2b97a2]        # 2f80dbf <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x5ff>
    0x2cc761d: mov    rdi,rbx
    0x2cc7620: mov    esi,ebp
    0x2cc7622: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7627: mov    rsi,QWORD PTR [rip+0xe4a12a]        # 3b11758 <GameCore::Lua::IMapPlot::lGetDistrictType(lua_State*)+0xe49808>
    0x2cc762e: lea    rcx,[rip+0x2b979e]        # 2f80dd3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x613>
    0x2cc7635: xor    edx,edx
    0x2cc7637: xor    r8d,r8d
    0x2cc763a: mov    rdi,rbx
    0x2cc763d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7642: lea    rdx,[rip+0x2b978b]        # 2f80dd4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x614>
    0x2cc7649: mov    rdi,rbx
    0x2cc764c: mov    esi,ebp
    0x2cc764e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7653: mov    rsi,QWORD PTR [rip+0xe57dfe]        # 3b1f458 <GameCore::Lua::IMapPlot::lGetDistrictID(lua_State*)+0xe574b8>
    0x2cc765a: lea    rcx,[rip+0x242770]        # 2f09dd1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xc1>
    0x2cc7661: xor    edx,edx
    0x2cc7663: xor    r8d,r8d
    0x2cc7666: mov    rdi,rbx
    0x2cc7669: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc766e: lea    rdx,[rip+0x24275d]        # 2f09dd2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xc2>
    0x2cc7675: mov    rdi,rbx
    0x2cc7678: mov    esi,ebp
    0x2cc767a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc767f: mov    rsi,QWORD PTR [rip+0xe4427a]        # 3b0b900 <GameCore::Lua::IMapPlot::lIsInternalOnlyDistrict(lua_State*)+0xe438e0>
    0x2cc7686: lea    rcx,[rip+0x2b9757]        # 2f80de4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x624>
    0x2cc768d: xor    edx,edx
    0x2cc768f: xor    r8d,r8d
    0x2cc7692: mov    rdi,rbx
    0x2cc7695: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc769a: lea    rdx,[rip+0x2b9744]        # 2f80de5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x625>
    0x2cc76a1: mov    rdi,rbx
    0x2cc76a4: mov    esi,ebp
    0x2cc76a6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc76ab: mov    rsi,QWORD PTR [rip+0xe41326]        # 3b089d8 <GameCore::Lua::IMapPlot::lGetWonderType(lua_State*)+0xe40958>
    0x2cc76b2: lea    rcx,[rip+0x2b9743]        # 2f80dfc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x63c>
    0x2cc76b9: xor    edx,edx
    0x2cc76bb: xor    r8d,r8d
    0x2cc76be: mov    rdi,rbx
    0x2cc76c1: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc76c6: lea    rdx,[rip+0x2b9730]        # 2f80dfd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x63d>
    0x2cc76cd: mov    rdi,rbx
    0x2cc76d0: mov    esi,ebp
    0x2cc76d2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc76d7: mov    rsi,QWORD PTR [rip+0xe40902]        # 3b07fe0 <GameCore::Lua::IMapPlot::lIsWonderComplete(lua_State*)+0xe3ff10>
    0x2cc76de: lea    rcx,[rip+0x2b9726]        # 2f80e0b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x64b>
    0x2cc76e5: xor    edx,edx
    0x2cc76e7: xor    r8d,r8d
    0x2cc76ea: mov    rdi,rbx
    0x2cc76ed: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc76f2: lea    rdx,[rip+0x2b9713]        # 2f80e0c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x64c>
    0x2cc76f9: mov    rdi,rbx
    0x2cc76fc: mov    esi,ebp
    0x2cc76fe: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7703: mov    rsi,QWORD PTR [rip+0xe4f166]        # 3b16870 <GameCore::Lua::IMapPlot::lGetAirUnits(lua_State*)+0xe4e760>
    0x2cc770a: lea    rcx,[rip+0x24527e]        # 2f0c98f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x13f>
    0x2cc7711: xor    edx,edx
    0x2cc7713: xor    r8d,r8d
    0x2cc7716: mov    rdi,rbx
    0x2cc7719: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc771e: lea    rdx,[rip+0x24526b]        # 2f0c990 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x140>
    0x2cc7725: mov    rdi,rbx
    0x2cc7728: mov    esi,ebp
    0x2cc772a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc772f: mov    rsi,QWORD PTR [rip+0xe459a2]        # 3b0d0d8 <GameCore::Lua::IMapPlot::lIsAdjacentToArea(lua_State*)+0xe44dd8>
    0x2cc7736: lea    rcx,[rip+0x2b96e0]        # 2f80e1d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x65d>
    0x2cc773d: xor    edx,edx
    0x2cc773f: xor    r8d,r8d
    0x2cc7742: mov    rdi,rbx
    0x2cc7745: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc774a: lea    rdx,[rip+0x2b96cd]        # 2f80e1e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x65e>
    0x2cc7751: mov    rdi,rbx
    0x2cc7754: mov    esi,ebp
    0x2cc7756: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc775b: mov    rsi,QWORD PTR [rip+0xe54f86]        # 3b1c6e8 <GameCore::Lua::IMapPlot::lSharesAdjacentArea(lua_State*)+0xe54388>
    0x2cc7762: lea    rcx,[rip+0x2b96c6]        # 2f80e2f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x66f>
    0x2cc7769: xor    edx,edx
    0x2cc776b: xor    r8d,r8d
    0x2cc776e: mov    rdi,rbx
    0x2cc7771: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7776: lea    rdx,[rip+0x2b96b3]        # 2f80e30 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x670>
    0x2cc777d: mov    rdi,rbx
    0x2cc7780: mov    esi,ebp
    0x2cc7782: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7787: mov    rsi,QWORD PTR [rip+0xe52cd2]        # 3b1a460 <GameCore::Lua::IMapPlot::lIsAdjacentToLand(lua_State*)+0xe50c30>
    0x2cc778e: lea    rcx,[rip+0x2b96ae]        # 2f80e43 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x683>
    0x2cc7795: xor    edx,edx
    0x2cc7797: xor    r8d,r8d
    0x2cc779a: mov    rdi,rbx
    0x2cc779d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc77a2: lea    rdx,[rip+0x2b969b]        # 2f80e44 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x684>
    0x2cc77a9: mov    rdi,rbx
    0x2cc77ac: mov    esi,ebp
    0x2cc77ae: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc77b3: mov    rsi,QWORD PTR [rip+0xe47bf6]        # 3b0f3b0 <GameCore::Lua::IMapPlot::lIsAdjacentToShallowWater(lua_State*)+0xe45b70>
    0x2cc77ba: lea    rcx,[rip+0x2b9694]        # 2f80e55 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x695>
    0x2cc77c1: xor    edx,edx
    0x2cc77c3: xor    r8d,r8d
    0x2cc77c6: mov    rdi,rbx
    0x2cc77c9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc77ce: lea    rdx,[rip+0x2b9681]        # 2f80e56 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x696>
    0x2cc77d5: mov    rdi,rbx
    0x2cc77d8: mov    esi,ebp
    0x2cc77da: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc77df: xor    edx,edx
    0x2cc77e1: xor    r8d,r8d
    0x2cc77e4: mov    rdi,rbx
    0x2cc77e7: mov    rsi,r14
    0x2cc77ea: mov    rcx,r15
    0x2cc77ed: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc77f2: mov    rdi,rbx
    0x2cc77f5: mov    esi,ebp
    0x2cc77f7: mov    rdx,r12
    0x2cc77fa: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc77ff: mov    rsi,QWORD PTR [rip+0xe405ca]        # 3b07dd0 <GameCore::Lua::IMapPlot::lGetNearestLandArea(lua_State*)+0xe3fa20>
    0x2cc7806: lea    rcx,[rip+0x2b9662]        # 2f80e6f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6af>
    0x2cc780d: xor    edx,edx
    0x2cc780f: xor    r8d,r8d
    0x2cc7812: mov    rdi,rbx
    0x2cc7815: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc781a: lea    rdx,[rip+0x2b964f]        # 2f80e70 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6b0>
    0x2cc7821: mov    rdi,rbx
    0x2cc7824: mov    esi,ebp
    0x2cc7826: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc782b: mov    rsi,QWORD PTR [rip+0xe4ae16]        # 3b12648 <GameCore::Lua::IMapPlot::lGetNearestLandPlot(lua_State*)+0xe4a268>
    0x2cc7832: lea    rcx,[rip+0x2b964a]        # 2f80e83 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6c3>
    0x2cc7839: xor    edx,edx
    0x2cc783b: xor    r8d,r8d
    0x2cc783e: mov    rdi,rbx
    0x2cc7841: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7846: lea    rdx,[rip+0x2b9637]        # 2f80e84 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6c4>
    0x2cc784d: mov    rdi,rbx
    0x2cc7850: mov    esi,ebp
    0x2cc7852: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7857: mov    rsi,QWORD PTR [rip+0xe59a32]        # 3b21290 <GameCore::Lua::IMapPlot::lIsAdjacentOwned(lua_State*)+0xe57a40>
    0x2cc785e: lea    rcx,[rip+0x2b9632]        # 2f80e97 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6d7>
    0x2cc7865: xor    edx,edx
    0x2cc7867: xor    r8d,r8d
    0x2cc786a: mov    rdi,rbx
    0x2cc786d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7872: lea    rdx,[rip+0x2b961f]        # 2f80e98 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6d8>
    0x2cc7879: mov    rdi,rbx
    0x2cc787c: mov    esi,ebp
    0x2cc787e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7883: mov    rsi,QWORD PTR [rip+0xe531ae]        # 3b1aa38 <GameCore::Lua::IMapPlot::lIsAdjacentPlayer(lua_State*)+0xe511d8>
    0x2cc788a: lea    rcx,[rip+0x2b9617]        # 2f80ea8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6e8>
    0x2cc7891: xor    edx,edx
    0x2cc7893: xor    r8d,r8d
    0x2cc7896: mov    rdi,rbx
    0x2cc7899: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc789e: lea    rdx,[rip+0x2b9604]        # 2f80ea9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6e9>
    0x2cc78a5: mov    rdi,rbx
    0x2cc78a8: mov    esi,ebp
    0x2cc78aa: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc78af: mov    rsi,QWORD PTR [rip+0xe4ff62]        # 3b17818 <GameCore::Lua::IMapPlot::lGetContinentType(lua_State*)+0xe4f408>
    0x2cc78b6: lea    rcx,[rip+0x2b95fd]        # 2f80eba <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6fa>
    0x2cc78bd: xor    edx,edx
    0x2cc78bf: xor    r8d,r8d
    0x2cc78c2: mov    rdi,rbx
    0x2cc78c5: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc78ca: lea    rdx,[rip+0x2b95ea]        # 2f80ebb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6fb>
    0x2cc78d1: mov    rdi,rbx
    0x2cc78d4: mov    esi,ebp
    0x2cc78d6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc78db: mov    rsi,QWORD PTR [rip+0xe524ae]        # 3b19d90 <GameCore::Lua::IMapPlot::lGetYield(lua_State*)+0xe51940>
    0x2cc78e2: lea    rcx,[rip+0x242639]        # 2f09f22 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x212>
    0x2cc78e9: xor    edx,edx
    0x2cc78eb: xor    r8d,r8d
    0x2cc78ee: mov    rdi,rbx
    0x2cc78f1: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc78f6: lea    rdx,[rip+0x242626]        # 2f09f23 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x213>
    0x2cc78fd: mov    rdi,rbx
    0x2cc7900: mov    esi,ebp
    0x2cc7902: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7907: mov    rsi,QWORD PTR [rip+0xe4aad2]        # 3b123e0 <GameCore::Lua::IMapPlot::lIsChokepoint(lua_State*)+0xe49ea0>
    0x2cc790e: lea    rcx,[rip+0x2b95b7]        # 2f80ecc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x70c>
    0x2cc7915: xor    edx,edx
    0x2cc7917: xor    r8d,r8d
    0x2cc791a: mov    rdi,rbx
    0x2cc791d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7922: lea    rdx,[rip+0x2b95a4]        # 2f80ecd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x70d>
    0x2cc7929: mov    rdi,rbx
    0x2cc792c: mov    esi,ebp
    0x2cc792e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7933: mov    rsi,QWORD PTR [rip+0xe50d7e]        # 3b186b8 <GameCore::Lua::IMapPlot::lIsValidFoundLocation(lua_State*)+0xe50118>
    0x2cc793a: lea    rcx,[rip+0x2b9599]        # 2f80eda <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x71a>
    0x2cc7941: xor    edx,edx
    0x2cc7943: xor    r8d,r8d
    0x2cc7946: mov    rdi,rbx
    0x2cc7949: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc794e: lea    rdx,[rip+0x2b9586]        # 2f80edb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x71b>
    0x2cc7955: mov    rdi,rbx
    0x2cc7958: mov    esi,ebp
    0x2cc795a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc795f: mov    rsi,QWORD PTR [rip+0xe4ffc2]        # 3b17928 <GameCore::Lua::IMapPlot::lGetMovementCost(lua_State*)+0xe4f328>
    0x2cc7966: lea    rcx,[rip+0x2b9583]        # 2f80ef0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x730>
    0x2cc796d: xor    edx,edx
    0x2cc796f: xor    r8d,r8d
    0x2cc7972: mov    rdi,rbx
    0x2cc7975: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc797a: lea    rdx,[rip+0x2b9570]        # 2f80ef1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x731>
    0x2cc7981: mov    rdi,rbx
    0x2cc7984: mov    esi,ebp
    0x2cc7986: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc798b: mov    rsi,QWORD PTR [rip+0xe4b0b6]        # 3b12a48 <GameCore::Lua::IMapPlot::lGetDefenseModifier(lua_State*)+0xe4a408>
    0x2cc7992: lea    rcx,[rip+0x2b9568]        # 2f80f01 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x741>
    0x2cc7999: xor    edx,edx
    0x2cc799b: xor    r8d,r8d
    0x2cc799e: mov    rdi,rbx
    0x2cc79a1: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc79a6: lea    rdx,[rip+0x2b9555]        # 2f80f02 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x742>
    0x2cc79ad: mov    rdi,rbx
    0x2cc79b0: mov    esi,ebp
    0x2cc79b2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc79b7: mov    rsi,QWORD PTR [rip+0xe50092]        # 3b17a50 <GameCore::Lua::IMapPlot::lGetAppeal(lua_State*)+0xe4e1e0>
    0x2cc79be: lea    rcx,[rip+0x2b9550]        # 2f80f15 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x755>
    0x2cc79c5: xor    edx,edx
    0x2cc79c7: xor    r8d,r8d
    0x2cc79ca: mov    rdi,rbx
    0x2cc79cd: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc79d2: lea    rdx,[rip+0x2b953d]        # 2f80f16 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x756>
    0x2cc79d9: mov    rdi,rbx
    0x2cc79dc: mov    esi,ebp
    0x2cc79de: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc79e3: mov    rsi,QWORD PTR [rip+0xe4f45e]        # 3b16e48 <GameCore::Lua::IMapPlot::lGetAdjacencyYield(lua_State*)+0xe4e7c8>
    0x2cc79ea: lea    rcx,[rip+0x244f7a]        # 2f0c96b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x11b>
    0x2cc79f1: xor    edx,edx
    0x2cc79f3: xor    r8d,r8d
    0x2cc79f6: mov    rdi,rbx
    0x2cc79f9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc79fe: lea    rdx,[rip+0x244f67]        # 2f0c96c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0x11c>
    0x2cc7a05: mov    rdi,rbx
    0x2cc7a08: mov    esi,ebp
    0x2cc7a0a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7a0f: mov    rsi,QWORD PTR [rip+0xe429a2]        # 3b0a3b8 <GameCore::Lua::IMapPlot::lCanHaveDistrict(lua_State*)+0xe41c98>
    0x2cc7a16: lea    rcx,[rip+0x2b9503]        # 2f80f20 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x760>
    0x2cc7a1d: xor    edx,edx
    0x2cc7a1f: xor    r8d,r8d
    0x2cc7a22: mov    rdi,rbx
    0x2cc7a25: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7a2a: lea    rdx,[rip+0x2b94f0]        # 2f80f21 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x761>
    0x2cc7a31: mov    rdi,rbx
    0x2cc7a34: mov    esi,ebp
    0x2cc7a36: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7a3b: mov    rsi,QWORD PTR [rip+0xe3ee4e]        # 3b06890 <GameCore::Lua::IMapPlot::lCanHaveWonder(lua_State*)+0xe3e0d0>
    0x2cc7a42: lea    rcx,[rip+0x2b94e8]        # 2f80f31 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x771>
    0x2cc7a49: xor    edx,edx
    0x2cc7a4b: xor    r8d,r8d
    0x2cc7a4e: mov    rdi,rbx
    0x2cc7a51: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7a56: lea    rdx,[rip+0x2b94d5]        # 2f80f32 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x772>
    0x2cc7a5d: mov    rdi,rbx
    0x2cc7a60: mov    esi,ebp
    0x2cc7a62: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7a67: mov    rsi,QWORD PTR [rip+0xe47ca2]        # 3b0f710 <GameCore::Lua::IMapPlot::lGetAdjacencyBonusType(lua_State*)+0xe46eb0>
    0x2cc7a6e: lea    rcx,[rip+0x2b94cb]        # 2f80f40 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x780>
    0x2cc7a75: xor    edx,edx
    0x2cc7a77: xor    r8d,r8d
    0x2cc7a7a: mov    rdi,rbx
    0x2cc7a7d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7a82: lea    rdx,[rip+0x2b94b8]        # 2f80f41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x781>
    0x2cc7a89: mov    rdi,rbx
    0x2cc7a8c: mov    esi,ebp
    0x2cc7a8e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7a93: mov    rsi,QWORD PTR [rip+0xe5023e]        # 3b17cd8 <GameCore::Lua::IMapPlot::lGetAdjacencyBonusTooltip(lua_State*)+0xe4f378>
    0x2cc7a9a: lea    rcx,[rip+0x2b94b6]        # 2f80f57 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x797>
    0x2cc7aa1: xor    edx,edx
    0x2cc7aa3: xor    r8d,r8d
    0x2cc7aa6: mov    rdi,rbx
    0x2cc7aa9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7aae: lea    rdx,[rip+0x2b94a3]        # 2f80f58 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x798>
    0x2cc7ab5: mov    rdi,rbx
    0x2cc7ab8: mov    esi,ebp
    0x2cc7aba: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7abf: mov    rsi,QWORD PTR [rip+0xe41c02]        # 3b096c8 <GameCore::Lua::IMapPlot::lIsNationalPark(lua_State*)+0xe40918>
    0x2cc7ac6: lea    rcx,[rip+0x24781a]        # 2f0f2e7 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x127>
    0x2cc7acd: xor    edx,edx
    0x2cc7acf: xor    r8d,r8d
    0x2cc7ad2: mov    rdi,rbx
    0x2cc7ad5: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7ada: lea    rdx,[rip+0x247807]        # 2f0f2e8 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x128>
    0x2cc7ae1: mov    rdi,rbx
    0x2cc7ae4: mov    esi,ebp
    0x2cc7ae6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7aeb: mov    rsi,QWORD PTR [rip+0xe5676e]        # 3b1e260 <GameCore::Lua::IMapPlot::lGetNationalParkName(lua_State*)+0xe55400>
    0x2cc7af2: lea    rcx,[rip+0x2477fe]        # 2f0f2f7 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x137>
    0x2cc7af9: xor    edx,edx
    0x2cc7afb: xor    r8d,r8d
    0x2cc7afe: mov    rdi,rbx
    0x2cc7b01: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7b06: lea    rdx,[rip+0x2477eb]        # 2f0f2f8 <rapidjson::internal::GetDigitsLut()::cDigitsLut+0x138>
    0x2cc7b0d: mov    rdi,rbx
    0x2cc7b10: mov    esi,ebp
    0x2cc7b12: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7b17: mov    rsi,QWORD PTR [rip+0xe54812]        # 3b1c330 <GameCore::Lua::IMapPlot::lGetProperty(lua_State*)+0xe533a0>
    0x2cc7b1e: lea    rcx,[rip+0x242309]        # 2f09e2e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11e>
    0x2cc7b25: xor    edx,edx
    0x2cc7b27: xor    r8d,r8d
    0x2cc7b2a: mov    rdi,rbx
    0x2cc7b2d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7b32: lea    rdx,[rip+0x2422f6]        # 2f09e2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x11f>
    0x2cc7b39: mov    rdi,rbx
    0x2cc7b3c: mov    esi,ebp
    0x2cc7b3e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7b43: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cc7b48: mov    rdi,rax
    0x2cc7b4b: mov    rsi,rbx
    0x2cc7b4e: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2cc7b53: test   al,al
    0x2cc7b55: je     2cc7bb7
    0x2cc7b57: mov    rsi,QWORD PTR [rip+0xe425b2]        # 3b0a110 <GameCore::Lua::IMapPlot::lSetOwner(lua_State*)+0xe41150>
    0x2cc7b5e: lea    rcx,[rip+0x2b940c]        # 2f80f71 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7b1>
    0x2cc7b65: xor    edx,edx
    0x2cc7b67: xor    r8d,r8d
    0x2cc7b6a: mov    rdi,rbx
    0x2cc7b6d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7b72: lea    rdx,[rip+0x2b93f9]        # 2f80f72 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7b2>
    0x2cc7b79: mov    rdi,rbx
    0x2cc7b7c: mov    esi,ebp
    0x2cc7b7e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7b83: mov    rsi,QWORD PTR [rip+0xe4d056]        # 3b14be0 <GameCore::Lua::IMapPlot::lSetProperty(lua_State*)+0xe4bc10>
    0x2cc7b8a: lea    rcx,[rip+0x2b3635]        # 2f7b1c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f6>
    0x2cc7b91: xor    edx,edx
    0x2cc7b93: xor    r8d,r8d
    0x2cc7b96: mov    rdi,rbx
    0x2cc7b99: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc7b9e: lea    rdx,[rip+0x2b3622]        # 2f7b1c7 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x3f7>
    0x2cc7ba5: mov    rdi,rbx
    0x2cc7ba8: mov    esi,ebp
    0x2cc7baa: pop    rbx
    0x2cc7bab: pop    r12
    0x2cc7bad: pop    r14
    0x2cc7baf: pop    r15
    0x2cc7bb1: pop    rbp
    0x2cc7bb2: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc7bb7: pop    rbx
    0x2cc7bb8: pop    r12
    0x2cc7bba: pop    r14
    0x2cc7bbc: pop    r15
    0x2cc7bbe: pop    rbp
    0x2cc7bbf: ret
    */
    throw "TODO: reconstruct 0x2cc6bf0";
}
// XP2 pending 0x2cc9090
void GameCore::Lua::IMapPlot::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cc9090: jmp    1e715a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cc9090";
}
// XP2 pending 0x2cc90a0
const char * GameCore::Lua::IMapPlot::GetTypeName() {
    /* XP2 assembly
    0x2cc90a0: lea    rax,[rip+0x23b659]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc90a7: ret
    */
    throw "TODO: reconstruct 0x2cc90a0";
}
// XP2 pending 0x2cc90b0
bool GameCore::Lua::IMapPlot::GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2cc90b0: push   rbp
    0x2cc90b1: push   r15
    0x2cc90b3: push   r14
    0x2cc90b5: push   r13
    0x2cc90b7: push   r12
    0x2cc90b9: push   rbx
    0x2cc90ba: push   rax
    0x2cc90bb: mov    r14,r8
    0x2cc90be: mov    ebp,ecx
    0x2cc90c0: mov    r12d,edx
    0x2cc90c3: mov    r15,rsi
    0x2cc90c6: mov    r13,rdi
    0x2cc90c9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc90ce: mov    ebx,0x1
    0x2cc90d3: sub    ebx,r12d
    0x2cc90d6: sub    ebx,ebp
    0x2cc90d8: add    ebx,eax
    0x2cc90da: test   ebx,ebx
    0x2cc90dc: jle    2cc915a
    0x2cc90de: lea    rdx,[rip+0x23b61b]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc90e5: mov    rdi,r13
    0x2cc90e8: mov    esi,r12d
    0x2cc90eb: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc90f0: test   al,al
    0x2cc90f2: je     2cc9113
    0x2cc90f4: mov    edx,0x1
    0x2cc90f9: mov    rdi,r13
    0x2cc90fc: mov    esi,r12d
    0x2cc90ff: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9104: test   rax,rax
    0x2cc9107: je     2cc9166
    0x2cc9109: mov    rdi,rax
    0x2cc910c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc9111: jmp    2cc916b
    0x2cc9113: cmp    ebx,0x1
    0x2cc9116: je     2cc9177
    0x2cc9118: cmp    ebx,0x2
    0x2cc911b: jne    2cc915a
    0x2cc911d: mov    rdi,r13
    0x2cc9120: mov    esi,r12d
    0x2cc9123: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc9128: mov    ebp,eax
    0x2cc912a: lea    esi,[r12+0x1]
    0x2cc912f: mov    rdi,r13
    0x2cc9132: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc9137: mov    ebx,eax
    0x2cc9139: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc913e: mov    rdi,rax
    0x2cc9141: mov    esi,ebp
    0x2cc9143: mov    edx,ebx
    0x2cc9145: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2cc914a: mov    DWORD PTR [r15],eax
    0x2cc914d: mov    al,0x1
    0x2cc914f: test   r14,r14
    0x2cc9152: je     2cc9193
    0x2cc9154: add    r12d,0x2
    0x2cc9158: jmp    2cc9190
    0x2cc915a: test   r14,r14
    0x2cc915d: je     2cc9162
    0x2cc915f: mov    DWORD PTR [r14],r12d
    0x2cc9162: xor    eax,eax
    0x2cc9164: jmp    2cc9193
    0x2cc9166: mov    eax,0xffffffff
    0x2cc916b: mov    DWORD PTR [r15],eax
    0x2cc916e: mov    al,0x1
    0x2cc9170: test   r14,r14
    0x2cc9173: jne    2cc9190
    0x2cc9175: jmp    2cc9193
    0x2cc9177: mov    rdi,r13
    0x2cc917a: mov    esi,r12d
    0x2cc917d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc9182: mov    DWORD PTR [r15],eax
    0x2cc9185: mov    al,0x1
    0x2cc9187: test   r14,r14
    0x2cc918a: je     2cc9193
    0x2cc918c: add    r12d,0x1
    0x2cc9190: mov    DWORD PTR [r14],r12d
    0x2cc9193: add    rsp,0x8
    0x2cc9197: pop    rbx
    0x2cc9198: pop    r12
    0x2cc919a: pop    r13
    0x2cc919c: pop    r14
    0x2cc919e: pop    r15
    0x2cc91a0: pop    rbp
    0x2cc91a1: ret
    */
    throw "TODO: reconstruct 0x2cc90b0";
}
// XP2 pending 0x2cc92b0
bool GameCore::Lua::IMapPlot::GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    /* XP2 assembly
    0x2cc92b0: push   rbp
    0x2cc92b1: push   r15
    0x2cc92b3: push   r14
    0x2cc92b5: push   r12
    0x2cc92b7: push   rbx
    0x2cc92b8: mov    r14,r8
    0x2cc92bb: mov    ebp,ecx
    0x2cc92bd: mov    r12d,edx
    0x2cc92c0: mov    r15,rsi
    0x2cc92c3: mov    rbx,rdi
    0x2cc92c6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc92cb: mov    ecx,0x1
    0x2cc92d0: sub    ecx,r12d
    0x2cc92d3: sub    ecx,ebp
    0x2cc92d5: add    ecx,eax
    0x2cc92d7: cmp    ecx,0x1
    0x2cc92da: je     2cc931f
    0x2cc92dc: cmp    ecx,0x2
    0x2cc92df: jne    2cc9347
    0x2cc92e1: mov    rdi,rbx
    0x2cc92e4: mov    esi,r12d
    0x2cc92e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc92ec: mov    ebp,eax
    0x2cc92ee: lea    esi,[r12+0x1]
    0x2cc92f3: mov    rdi,rbx
    0x2cc92f6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc92fb: mov    ebx,eax
    0x2cc92fd: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc9302: mov    rcx,QWORD PTR [rax]
    0x2cc9305: mov    rdi,rax
    0x2cc9308: mov    esi,ebp
    0x2cc930a: mov    edx,ebx
    0x2cc930c: call   QWORD PTR [rcx+0x68]
    0x2cc930f: mov    QWORD PTR [r15],rax
    0x2cc9312: mov    al,0x1
    0x2cc9314: test   r14,r14
    0x2cc9317: je     2cc9381
    0x2cc9319: add    r12d,0x2
    0x2cc931d: jmp    2cc937e
    0x2cc931f: lea    rdx,[rip+0x23b3da]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc9326: mov    rdi,rbx
    0x2cc9329: mov    esi,r12d
    0x2cc932c: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc9331: test   al,al
    0x2cc9333: je     2cc9353
    0x2cc9335: mov    edx,0x1
    0x2cc933a: mov    rdi,rbx
    0x2cc933d: mov    esi,r12d
    0x2cc9340: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc9345: jmp    2cc9370
    0x2cc9347: test   r14,r14
    0x2cc934a: je     2cc934f
    0x2cc934c: mov    DWORD PTR [r14],r12d
    0x2cc934f: xor    eax,eax
    0x2cc9351: jmp    2cc9381
    0x2cc9353: mov    rdi,rbx
    0x2cc9356: mov    esi,r12d
    0x2cc9359: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc935e: mov    ebx,eax
    0x2cc9360: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc9365: mov    rcx,QWORD PTR [rax]
    0x2cc9368: mov    rdi,rax
    0x2cc936b: mov    esi,ebx
    0x2cc936d: call   QWORD PTR [rcx+0x48]
    0x2cc9370: mov    QWORD PTR [r15],rax
    0x2cc9373: mov    al,0x1
    0x2cc9375: test   r14,r14
    0x2cc9378: je     2cc9381
    0x2cc937a: add    r12d,0x1
    0x2cc937e: mov    DWORD PTR [r14],r12d
    0x2cc9381: pop    rbx
    0x2cc9382: pop    r12
    0x2cc9384: pop    r14
    0x2cc9386: pop    r15
    0x2cc9388: pop    rbp
    0x2cc9389: ret
    */
    throw "TODO: reconstruct 0x2cc92b0";
}
// XP2 pending 0x2cc9470
bool GameCore::Lua::IMapPlot::EditPlotInstance(lua_State * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex) {
    /* XP2 assembly
    0x2cc9470: push   rbp
    0x2cc9471: push   r15
    0x2cc9473: push   r14
    0x2cc9475: push   r13
    0x2cc9477: push   r12
    0x2cc9479: push   rbx
    0x2cc947a: push   rax
    0x2cc947b: mov    r14,rcx
    0x2cc947e: mov    r12d,edx
    0x2cc9481: mov    r15,rsi
    0x2cc9484: mov    rbx,rdi
    0x2cc9487: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc948c: mov    ebp,eax
    0x2cc948e: cmp    ebp,r12d
    0x2cc9491: jge    2cc9497
    0x2cc9493: xor    eax,eax
    0x2cc9495: jmp    2cc9515
    0x2cc9497: lea    rdx,[rip+0x23b262]        # 2f04700 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1c0>
    0x2cc949e: mov    rdi,rbx
    0x2cc94a1: mov    esi,r12d
    0x2cc94a4: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2cc94a9: test   al,al
    0x2cc94ab: je     2cc94cd
    0x2cc94ad: mov    edx,0x1
    0x2cc94b2: mov    rdi,rbx
    0x2cc94b5: mov    esi,r12d
    0x2cc94b8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc94bd: mov    QWORD PTR [r15],rax
    0x2cc94c0: mov    al,0x1
    0x2cc94c2: test   r14,r14
    0x2cc94c5: je     2cc9515
    0x2cc94c7: add    r12d,0x1
    0x2cc94cb: jmp    2cc9512
    0x2cc94cd: cmp    ebp,r12d
    0x2cc94d0: jle    2cc9493
    0x2cc94d2: lea    ebp,[r12+0x1]
    0x2cc94d7: mov    rdi,rbx
    0x2cc94da: mov    esi,r12d
    0x2cc94dd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc94e2: mov    r13d,eax
    0x2cc94e5: mov    rdi,rbx
    0x2cc94e8: mov    esi,ebp
    0x2cc94ea: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc94ef: mov    ebx,eax
    0x2cc94f1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc94f6: mov    rcx,QWORD PTR [rax]
    0x2cc94f9: mov    rdi,rax
    0x2cc94fc: mov    esi,r13d
    0x2cc94ff: mov    edx,ebx
    0x2cc9501: call   QWORD PTR [rcx+0x60]
    0x2cc9504: mov    QWORD PTR [r15],rax
    0x2cc9507: mov    al,0x1
    0x2cc9509: test   r14,r14
    0x2cc950c: je     2cc9515
    0x2cc950e: add    r12d,0x2
    0x2cc9512: mov    DWORD PTR [r14],r12d
    0x2cc9515: add    rsp,0x8
    0x2cc9519: pop    rbx
    0x2cc951a: pop    r12
    0x2cc951c: pop    r13
    0x2cc951e: pop    r14
    0x2cc9520: pop    r15
    0x2cc9522: pop    rbp
    0x2cc9523: ret
    */
    throw "TODO: reconstruct 0x2cc9470";
}
// XP2 pending 0x2cc7bc0
int32 GameCore::Lua::IMapPlot::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2cc7bc0: push   rbx
    0x2cc7bc1: mov    rbx,rdi
    0x2cc7bc4: xor    esi,esi
    0x2cc7bc6: mov    edx,0x1
    0x2cc7bcb: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7bd0: xor    esi,esi
    0x2cc7bd2: test   rax,rax
    0x2cc7bd5: sete   sil
    0x2cc7bd9: mov    rdi,rbx
    0x2cc7bdc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc7be1: mov    eax,0x1
    0x2cc7be6: pop    rbx
    0x2cc7be7: ret
    */
    throw "TODO: reconstruct 0x2cc7bc0";
}
// XP2 pending 0x2cc9540
int32 GameCore::Lua::IMapPlot::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2cc9540: mov    rsi,QWORD PTR [rip+0xe40ef1]        # 3b0a438 <GameCore::Map::Plot::Instance::GetX() const+0x1a17288>
    0x2cc9547: xor    edx,edx
    0x2cc9549: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9540";
}
// XP2 pending 0x2cc9550
int32 GameCore::Lua::IMapPlot::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2cc9550: mov    rsi,QWORD PTR [rip+0xe3ec79]        # 3b081d0 <GameCore::Map::Plot::Instance::GetY() const+0x1a15010>
    0x2cc9557: xor    edx,edx
    0x2cc9559: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9550";
}
// XP2 pending 0x2cc9560
int32 GameCore::Lua::IMapPlot::lIsAt(lua_State * L) {
    /* XP2 assembly
    0x2cc9560: mov    rsi,QWORD PTR [rip+0xe431a1]        # 3b0c708 <GameCore::Map::Plot::Instance::IsAt(int, int) const+0xe429d8>
    0x2cc9567: xor    edx,edx
    0x2cc9569: jmp    1e4d270 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, int, int>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(int, int) const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9560";
}
// XP2 pending 0x2cc9570
int32 GameCore::Lua::IMapPlot::lGetIndex(lua_State * L) {
    /* XP2 assembly
    0x2cc9570: mov    rsi,QWORD PTR [rip+0xe46159]        # 3b0f6d0 <GameCore::Map::Plot::Instance::GetIndex() const+0xf46940>
    0x2cc9577: xor    edx,edx
    0x2cc9579: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9570";
}
// XP2 pending 0x2cc7bf0
int32 GameCore::Lua::IMapPlot::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2cc7bf0: push   r14
    0x2cc7bf2: push   rbx
    0x2cc7bf3: push   rax
    0x2cc7bf4: mov    rbx,rdi
    0x2cc7bf7: mov    esi,0x1
    0x2cc7bfc: mov    edx,0x1
    0x2cc7c01: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7c06: mov    r14,rsp
    0x2cc7c09: mov    rdi,r14
    0x2cc7c0c: mov    rsi,rax
    0x2cc7c0f: call   1f54e50 <GameCore::Map::Plot::Instance::GetComponentID() const@plt>
    0x2cc7c14: mov    rdi,rbx
    0x2cc7c17: mov    rsi,r14
    0x2cc7c1a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2cc7c1f: mov    eax,0x1
    0x2cc7c24: add    rsp,0x8
    0x2cc7c28: pop    rbx
    0x2cc7c29: pop    r14
    0x2cc7c2b: ret
    */
    throw "TODO: reconstruct 0x2cc7bf0";
}
// XP2 pending 0x2cc7c30
int32 GameCore::Lua::IMapPlot::lGetArea(lua_State * L) {
    /* XP2 assembly
    0x2cc7c30: push   rbx
    0x2cc7c31: mov    rbx,rdi
    0x2cc7c34: mov    esi,0x1
    0x2cc7c39: mov    edx,0x1
    0x2cc7c3e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7c43: mov    rdi,rax
    0x2cc7c46: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x2cc7c4b: mov    rdi,rbx
    0x2cc7c4e: mov    rsi,rax
    0x2cc7c51: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc7c56: mov    eax,0x1
    0x2cc7c5b: pop    rbx
    0x2cc7c5c: ret
    */
    throw "TODO: reconstruct 0x2cc7c30";
}
// XP2 pending 0x2cc7c60
int32 GameCore::Lua::IMapPlot::lGetAreaID(lua_State * L) {
    /* XP2 assembly
    0x2cc7c60: push   rbx
    0x2cc7c61: mov    rbx,rdi
    0x2cc7c64: mov    esi,0x1
    0x2cc7c69: mov    edx,0x1
    0x2cc7c6e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7c73: mov    rdi,rax
    0x2cc7c76: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x2cc7c7b: test   rax,rax
    0x2cc7c7e: je     2cc7c8f
    0x2cc7c80: mov    rdi,rax
    0x2cc7c83: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2cc7c88: mov    rdi,rbx
    0x2cc7c8b: mov    esi,eax
    0x2cc7c8d: jmp    2cc7c97
    0x2cc7c8f: mov    esi,0xffffffff
    0x2cc7c94: mov    rdi,rbx
    0x2cc7c97: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7c9c: mov    eax,0x1
    0x2cc7ca1: pop    rbx
    0x2cc7ca2: ret
    */
    throw "TODO: reconstruct 0x2cc7c60";
}
// XP2 pending 0x2cc9580
int32 GameCore::Lua::IMapPlot::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2cc9580: mov    rsi,QWORD PTR [rip+0xe53f91]        # 3b1d518 <GameCore::Map::Plot::Instance::GetOwner() const+0x1b3b148>
    0x2cc9587: xor    edx,edx
    0x2cc9589: jmp    1f332d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9580";
}
// XP2 pending 0x2cc8fc0
int32 GameCore::Lua::IMapPlot::lSetOwner(lua_State * L) {
    /* XP2 assembly
    0x2cc8fc0: mov    rsi,QWORD PTR [rip+0xe4a5a9]        # 3b13570 <GameCore::Map::Plot::Instance::SetOwner(GameCore::PlayerTypes, unsigned int)+0xf4a7c0>
    0x2cc8fc7: xor    edx,edx
    0x2cc8fc9: jmp    1f3caf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes, unsigned int>(lua_State*, void (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, unsigned int))@plt>
    */
    throw "TODO: reconstruct 0x2cc8fc0";
}
// XP2 pending 0x2cc9590
int32 GameCore::Lua::IMapPlot::lIsOwned(lua_State * L) {
    /* XP2 assembly
    0x2cc9590: mov    rsi,QWORD PTR [rip+0xe58809]        # 3b21da0 <GameCore::Map::Plot::Instance::IsOwned() const+0x19e4bb0>
    0x2cc9597: xor    edx,edx
    0x2cc9599: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9590";
}
// XP2 pending 0x2cc95a0
int32 GameCore::Lua::IMapPlot::lIsFlatlands(lua_State * L) {
    /* XP2 assembly
    0x2cc95a0: mov    rsi,QWORD PTR [rip+0xe57119]        # 3b206c0 <GameCore::Map::Plot::Instance::IsFlatlands() const+0xe568c0>
    0x2cc95a7: xor    edx,edx
    0x2cc95a9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc95a0";
}
// XP2 pending 0x2cc95b0
int32 GameCore::Lua::IMapPlot::lIsHills(lua_State * L) {
    /* XP2 assembly
    0x2cc95b0: mov    rsi,QWORD PTR [rip+0xe500b9]        # 3b19670 <GameCore::Map::Plot::Instance::IsHills() const+0xf4fc30>
    0x2cc95b7: xor    edx,edx
    0x2cc95b9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc95b0";
}
// XP2 pending 0x2cc95c0
int32 GameCore::Lua::IMapPlot::lIsOpenGround(lua_State * L) {
    /* XP2 assembly
    0x2cc95c0: mov    rsi,QWORD PTR [rip+0xe4ec71]        # 3b18238 <GameCore::Map::Plot::Instance::IsOpenGround() const+0xe4e408>
    0x2cc95c7: xor    edx,edx
    0x2cc95c9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc95c0";
}
// XP2 pending 0x2cc95d0
int32 GameCore::Lua::IMapPlot::lIsRoughGround(lua_State * L) {
    /* XP2 assembly
    0x2cc95d0: mov    rsi,QWORD PTR [rip+0xe54141]        # 3b1d718 <GameCore::Map::Plot::Instance::IsRoughGround() const+0xe538a8>
    0x2cc95d7: xor    edx,edx
    0x2cc95d9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc95d0";
}
// XP2 pending 0x2cc95e0
int32 GameCore::Lua::IMapPlot::lIsMountain(lua_State * L) {
    /* XP2 assembly
    0x2cc95e0: mov    rsi,QWORD PTR [rip+0xe49f59]        # 3b13540 <GameCore::Map::Plot::Instance::IsMountain() const+0x1a2ffc0>
    0x2cc95e7: xor    edx,edx
    0x2cc95e9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc95e0";
}
// XP2 pending 0x2cc95f0
int32 GameCore::Lua::IMapPlot::lIsCanyon(lua_State * L) {
    /* XP2 assembly
    0x2cc95f0: mov    rsi,QWORD PTR [rip+0xe49009]        # 3b12600 <GameCore::Map::Plot::Instance::IsCanyon() const+0xf48a00>
    0x2cc95f7: xor    edx,edx
    0x2cc95f9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc95f0";
}
// XP2 pending 0x2cc9600
int32 GameCore::Lua::IMapPlot::lIsRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc9600: mov    rsi,QWORD PTR [rip+0xe47961]        # 3b10f68 <GameCore::Map::Plot::Instance::IsRiver() const+0x1a321d8>
    0x2cc9607: xor    edx,edx
    0x2cc9609: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9600";
}
// XP2 pending 0x2cc9610
int32 GameCore::Lua::IMapPlot::lIsWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9610: mov    rsi,QWORD PTR [rip+0xe56111]        # 3b1f728 <GameCore::Map::Plot::Instance::IsWater() const+0xf55f58>
    0x2cc9617: xor    edx,edx
    0x2cc9619: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9610";
}
// XP2 pending 0x2cc9620
int32 GameCore::Lua::IMapPlot::lIsShallowWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9620: mov    rsi,QWORD PTR [rip+0xe44e61]        # 3b0e488 <GameCore::Map::Plot::Instance::IsShallowWater() const+0xf44a98>
    0x2cc9627: xor    edx,edx
    0x2cc9629: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9620";
}
// XP2 pending 0x2cc9630
int32 GameCore::Lua::IMapPlot::lIsLake(lua_State * L) {
    /* XP2 assembly
    0x2cc9630: mov    rsi,QWORD PTR [rip+0xe3dd71]        # 3b073a8 <GameCore::Map::Plot::Instance::IsLake() const+0xf3d8c8>
    0x2cc9637: xor    edx,edx
    0x2cc9639: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9630";
}
// XP2 pending 0x2cc9640
int32 GameCore::Lua::IMapPlot::lIsFreshWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9640: mov    rsi,QWORD PTR [rip+0xe4f331]        # 3b18978 <GameCore::Map::Plot::Instance::IsFreshWater() const+0xf4ee78>
    0x2cc9647: xor    edx,edx
    0x2cc9649: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9640";
}
// XP2 pending 0x2cc97a0
int32 GameCore::Lua::IMapPlot::lIsCoastalLand(lua_State * L) {
    /* XP2 assembly
    0x2cc97a0: mov    rsi,QWORD PTR [rip+0xe48d41]        # 3b124e8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const+0xf48dd8>
    0x2cc97a7: xor    edx,edx
    0x2cc97a9: jmp    1f0f440 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, int>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x2cc97a0";
}
// XP2 pending 0x2cc9690
int32 GameCore::Lua::IMapPlot::lIsCity(lua_State * L) {
    /* XP2 assembly
    0x2cc9690: mov    rsi,QWORD PTR [rip+0xe41471]        # 3b0ab08 <GameCore::Map::Plot::Instance::IsCity() const+0x1b28558>
    0x2cc9697: xor    edx,edx
    0x2cc9699: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9690";
}
// XP2 pending 0x2cc96a0
int32 GameCore::Lua::IMapPlot::lIsUnit(lua_State * L) {
    /* XP2 assembly
    0x2cc96a0: mov    rsi,QWORD PTR [rip+0xe56789]        # 3b1fe30 <GameCore::Map::Plot::Instance::IsUnit() const+0x11d4ef0>
    0x2cc96a7: xor    edx,edx
    0x2cc96a9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc96a0";
}
// XP2 pending 0x2cc96b0
int32 GameCore::Lua::IMapPlot::lGetUnitCount(lua_State * L) {
    /* XP2 assembly
    0x2cc96b0: mov    rsi,QWORD PTR [rip+0xe548d9]        # 3b1df90 <GameCore::Map::Plot::Instance::GetUnitCount() const+0x19e0d70>
    0x2cc96b7: xor    edx,edx
    0x2cc96b9: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc96b0";
}
// XP2 pending 0x2cc96c0
int32 GameCore::Lua::IMapPlot::lIsRiverAdjacent(lua_State * L) {
    /* XP2 assembly
    0x2cc96c0: mov    rsi,QWORD PTR [rip+0xe51459]        # 3b1ab20 <GameCore::Map::Plot::Instance::IsRiverAdjacent() const+0xf50c10>
    0x2cc96c7: xor    edx,edx
    0x2cc96c9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc96c0";
}
// XP2 pending 0x2cc96d0
int32 GameCore::Lua::IMapPlot::lIsRiverSide(lua_State * L) {
    /* XP2 assembly
    0x2cc96d0: mov    rsi,QWORD PTR [rip+0xe50ed9]        # 3b1a5b0 <GameCore::Map::Plot::Instance::IsRiverSide() const+0xf50730>
    0x2cc96d7: xor    edx,edx
    0x2cc96d9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc96d0";
}
// XP2 pending 0x2cc96e0
int32 GameCore::Lua::IMapPlot::lIsRiverConnection(lua_State * L) {
    /* XP2 assembly
    0x2cc96e0: mov    rsi,QWORD PTR [rip+0xe44b79]        # 3b0e260 <GameCore::Map::Plot::Instance::IsRiverConnection(GameCore::DirectionTypes) const+0xf442e0>
    0x2cc96e7: xor    edx,edx
    0x2cc96e9: jmp    1e102d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(GameCore::DirectionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cc96e0";
}
// XP2 pending 0x2cc96f0
int32 GameCore::Lua::IMapPlot::lIsNEOfRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc96f0: mov    rsi,QWORD PTR [rip+0xe48279]        # 3b11970 <GameCore::Map::Plot::Instance::IsNEOfRiver() const+0xf46b80>
    0x2cc96f7: xor    edx,edx
    0x2cc96f9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc96f0";
}
// XP2 pending 0x2cc9700
int32 GameCore::Lua::IMapPlot::lIsWOfRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc9700: mov    rsi,QWORD PTR [rip+0xe4d419]        # 3b16b20 <GameCore::Map::Plot::Instance::IsWOfRiver() const+0xf4bd20>
    0x2cc9707: xor    edx,edx
    0x2cc9709: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9700";
}
// XP2 pending 0x2cc9710
int32 GameCore::Lua::IMapPlot::lIsNWOfRiver(lua_State * L) {
    /* XP2 assembly
    0x2cc9710: mov    rsi,QWORD PTR [rip+0xe4a651]        # 3b13d68 <GameCore::Map::Plot::Instance::IsNWOfRiver() const+0xf48f58>
    0x2cc9717: xor    edx,edx
    0x2cc9719: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9710";
}
// XP2 pending 0x2cc9770
int32 GameCore::Lua::IMapPlot::lIsNEOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cc9770: mov    rsi,QWORD PTR [rip+0xe46001]        # 3b0f778 <GameCore::Map::Plot::Instance::IsNEOfCliff() const+0xf44958>
    0x2cc9777: xor    edx,edx
    0x2cc9779: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9770";
}
// XP2 pending 0x2cc9780
int32 GameCore::Lua::IMapPlot::lIsWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cc9780: mov    rsi,QWORD PTR [rip+0xe48da1]        # 3b12528 <GameCore::Map::Plot::Instance::IsWOfCliff() const+0xf476f8>
    0x2cc9787: xor    edx,edx
    0x2cc9789: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9780";
}
// XP2 pending 0x2cc9790
int32 GameCore::Lua::IMapPlot::lIsNWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cc9790: mov    rsi,QWORD PTR [rip+0xe45fa1]        # 3b0f738 <GameCore::Map::Plot::Instance::IsNWOfCliff() const+0xf448f8>
    0x2cc9797: xor    edx,edx
    0x2cc9799: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9790";
}
// XP2 pending 0x2cc9720
int32 GameCore::Lua::IMapPlot::lGetRiverEFlowDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc9720: mov    rsi,QWORD PTR [rip+0xe4e639]        # 3b17d60 <GameCore::Map::Plot::Instance::GetRiverEFlowDirection() const+0xf4df00>
    0x2cc9727: xor    edx,edx
    0x2cc9729: jmp    1e16c50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9720";
}
// XP2 pending 0x2cc9730
int32 GameCore::Lua::IMapPlot::lGetRiverSEFlowDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc9730: mov    rsi,QWORD PTR [rip+0xe4b569]        # 3b14ca0 <GameCore::Map::Plot::Instance::GetRiverSEFlowDirection() const+0xf4ae30>
    0x2cc9737: xor    edx,edx
    0x2cc9739: jmp    1e16c50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9730";
}
// XP2 pending 0x2cc9740
int32 GameCore::Lua::IMapPlot::lGetRiverSWFlowDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc9740: mov    rsi,QWORD PTR [rip+0xe4f731]        # 3b18e78 <GameCore::Map::Plot::Instance::GetRiverSWFlowDirection() const+0xf4f028>
    0x2cc9747: xor    edx,edx
    0x2cc9749: jmp    1e16c50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State*, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9740";
}
// XP2 pending 0x2cc9750
int32 GameCore::Lua::IMapPlot::lGetRiverCrossingCount(lua_State * L) {
    /* XP2 assembly
    0x2cc9750: mov    rsi,QWORD PTR [rip+0xe3f119]        # 3b08870 <GameCore::Map::Plot::Instance::GetRiverCrossingCount() const+0xe75e90>
    0x2cc9757: xor    edx,edx
    0x2cc9759: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9750";
}
// XP2 pending 0x2cc9760
int32 GameCore::Lua::IMapPlot::lIsRiverCrossing(lua_State * L) {
    /* XP2 assembly
    0x2cc9760: mov    rsi,QWORD PTR [rip+0xe57759]        # 3b20ec0 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const+0x146ff40>
    0x2cc9767: xor    edx,edx
    0x2cc9769: jmp    1e102d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(GameCore::DirectionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9760";
}
// XP2 pending 0x2cc7cb0
int32 GameCore::Lua::IMapPlot::lIsRiverCrossingToPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc7cb0: push   rbp
    0x2cc7cb1: push   r15
    0x2cc7cb3: push   r14
    0x2cc7cb5: push   r13
    0x2cc7cb7: push   r12
    0x2cc7cb9: push   rbx
    0x2cc7cba: sub    rsp,0x18
    0x2cc7cbe: mov    rbx,rdi
    0x2cc7cc1: mov    esi,0x1
    0x2cc7cc6: mov    edx,0x1
    0x2cc7ccb: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7cd0: mov    r14,rax
    0x2cc7cd3: mov    esi,0x2
    0x2cc7cd8: mov    edx,0x1
    0x2cc7cdd: mov    rdi,rbx
    0x2cc7ce0: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7ce5: mov    r15,rax
    0x2cc7ce8: xor    esi,esi
    0x2cc7cea: test   r14,r14
    0x2cc7ced: je     2cc7d37
    0x2cc7cef: test   r15,r15
    0x2cc7cf2: je     2cc7d37
    0x2cc7cf4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc7cf9: mov    r12,rax
    0x2cc7cfc: lea    r13,[rsp+0x10]
    0x2cc7d01: mov    rdi,r13
    0x2cc7d04: mov    rsi,r14
    0x2cc7d07: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc7d0c: lea    rbp,[rsp+0x8]
    0x2cc7d11: mov    rdi,rbp
    0x2cc7d14: mov    rsi,r15
    0x2cc7d17: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc7d1c: mov    rdi,r12
    0x2cc7d1f: mov    rsi,r13
    0x2cc7d22: mov    rdx,rbp
    0x2cc7d25: call   1ebaae0 <GameCore::Map::IInstance::GetDirectionToPlot(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2cc7d2a: mov    rdi,r14
    0x2cc7d2d: mov    esi,eax
    0x2cc7d2f: call   1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2cc7d34: movzx  esi,al
    0x2cc7d37: mov    rdi,rbx
    0x2cc7d3a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc7d3f: mov    eax,0x1
    0x2cc7d44: add    rsp,0x18
    0x2cc7d48: pop    rbx
    0x2cc7d49: pop    r12
    0x2cc7d4b: pop    r13
    0x2cc7d4d: pop    r14
    0x2cc7d4f: pop    r15
    0x2cc7d51: pop    rbp
    0x2cc7d52: ret
    */
    throw "TODO: reconstruct 0x2cc7cb0";
}
// XP2 pending 0x2cc7d60
int32 GameCore::Lua::IMapPlot::lIsRiverCrossingFlowClockwise(lua_State * L) {
    /* XP2 assembly
    0x2cc7d60: push   r14
    0x2cc7d62: push   rbx
    0x2cc7d63: push   rax
    0x2cc7d64: mov    rbx,rdi
    0x2cc7d67: mov    esi,0x1
    0x2cc7d6c: mov    edx,0x1
    0x2cc7d71: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7d76: mov    r14,rax
    0x2cc7d79: mov    esi,0x2
    0x2cc7d7e: mov    rdi,rbx
    0x2cc7d81: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc7d86: mov    rdi,r14
    0x2cc7d89: mov    esi,eax
    0x2cc7d8b: call   1f15860 <GameCore::Map::Plot::Instance::IsRiverCrossingFlowClockwise(GameCore::DirectionTypes) const@plt>
    0x2cc7d90: movzx  esi,al
    0x2cc7d93: mov    rdi,rbx
    0x2cc7d96: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc7d9b: mov    eax,0x1
    0x2cc7da0: add    rsp,0x8
    0x2cc7da4: pop    rbx
    0x2cc7da5: pop    r14
    0x2cc7da7: ret
    */
    throw "TODO: reconstruct 0x2cc7d60";
}
// XP2 pending 0x2cc7db0
int32 GameCore::Lua::IMapPlot::lGetResourceType(lua_State * L) {
    /* XP2 assembly
    0x2cc7db0: push   rbx
    0x2cc7db1: mov    rbx,rdi
    0x2cc7db4: mov    esi,0x1
    0x2cc7db9: mov    edx,0x1
    0x2cc7dbe: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7dc3: test   rax,rax
    0x2cc7dc6: je     2cc7dd4
    0x2cc7dc8: mov    rdi,rax
    0x2cc7dcb: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2cc7dd0: mov    esi,eax
    0x2cc7dd2: jmp    2cc7dd9
    0x2cc7dd4: mov    esi,0xffffffff
    0x2cc7dd9: mov    rdi,rbx
    0x2cc7ddc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7de1: mov    eax,0x1
    0x2cc7de6: pop    rbx
    0x2cc7de7: ret
    */
    throw "TODO: reconstruct 0x2cc7db0";
}
// XP2 pending 0x2cc7df0
int32 GameCore::Lua::IMapPlot::lGetResourceTypeHash(lua_State * L) {
    /* XP2 assembly
    0x2cc7df0: push   rbp
    0x2cc7df1: push   r14
    0x2cc7df3: push   rbx
    0x2cc7df4: mov    r14,rdi
    0x2cc7df7: mov    esi,0x1
    0x2cc7dfc: mov    edx,0x1
    0x2cc7e01: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7e06: mov    ebp,0xffffffff
    0x2cc7e0b: test   rax,rax
    0x2cc7e0e: je     2cc7e38
    0x2cc7e10: mov    rdi,rax
    0x2cc7e13: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2cc7e18: mov    ebx,eax
    0x2cc7e1a: cmp    ebx,0xffffffff
    0x2cc7e1d: je     2cc7e38
    0x2cc7e1f: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2cc7e24: mov    rdi,rax
    0x2cc7e27: mov    esi,ebx
    0x2cc7e29: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2cc7e2e: mov    rdi,rax
    0x2cc7e31: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x2cc7e36: mov    ebp,eax
    0x2cc7e38: mov    rdi,r14
    0x2cc7e3b: mov    esi,ebp
    0x2cc7e3d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7e42: mov    eax,0x1
    0x2cc7e47: pop    rbx
    0x2cc7e48: pop    r14
    0x2cc7e4a: pop    rbp
    0x2cc7e4b: ret
    */
    throw "TODO: reconstruct 0x2cc7df0";
}
// XP2 pending 0x2cc97b0
int32 GameCore::Lua::IMapPlot::lGetResourceCount(lua_State * L) {
    /* XP2 assembly
    0x2cc97b0: mov    rsi,QWORD PTR [rip+0xe4c221]        # 3b159d8 <GameCore::Map::Plot::Instance::GetResourceCount() const+0x19eb818>
    0x2cc97b7: xor    edx,edx
    0x2cc97b9: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc97b0";
}
// XP2 pending 0x2cc97c0
int32 GameCore::Lua::IMapPlot::lGetRouteType(lua_State * L) {
    /* XP2 assembly
    0x2cc97c0: mov    rsi,QWORD PTR [rip+0xe52911]        # 3b1c0d8 <GameCore::Map::Plot::Instance::GetRouteType() const+0x16eea38>
    0x2cc97c7: xor    edx,edx
    0x2cc97c9: jmp    1ee4dc0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::RouteTypes>(lua_State*, GameCore::RouteTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc97c0";
}
// XP2 pending 0x2cc97e0
int32 GameCore::Lua::IMapPlot::lIsRoutePillaged(lua_State * L) {
    /* XP2 assembly
    0x2cc97e0: mov    rsi,QWORD PTR [rip+0xe3e411]        # 3b07bf8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const+0xf391e8>
    0x2cc97e7: xor    edx,edx
    0x2cc97e9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc97e0";
}
// XP2 pending 0x2cc7e50
int32 GameCore::Lua::IMapPlot::lGetFeatureType(lua_State * L) {
    /* XP2 assembly
    0x2cc7e50: push   rbx
    0x2cc7e51: mov    rbx,rdi
    0x2cc7e54: mov    esi,0x1
    0x2cc7e59: mov    edx,0x1
    0x2cc7e5e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7e63: test   rax,rax
    0x2cc7e66: je     2cc7e74
    0x2cc7e68: mov    rdi,rax
    0x2cc7e6b: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2cc7e70: mov    esi,eax
    0x2cc7e72: jmp    2cc7e79
    0x2cc7e74: mov    esi,0xffffffff
    0x2cc7e79: mov    rdi,rbx
    0x2cc7e7c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7e81: mov    eax,0x1
    0x2cc7e86: pop    rbx
    0x2cc7e87: ret
    */
    throw "TODO: reconstruct 0x2cc7e50";
}
// XP2 pending 0x2cc97f0
int32 GameCore::Lua::IMapPlot::lHasFeatureBeenAdded(lua_State * L) {
    /* XP2 assembly
    0x2cc97f0: mov    rsi,QWORD PTR [rip+0xe3dde1]        # 3b075d8 <GameCore::Map::Plot::Instance::HasFeatureBeenAdded() const+0xf338c8>
    0x2cc97f7: xor    edx,edx
    0x2cc97f9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc97f0";
}
// XP2 pending 0x2cc7e90
int32 GameCore::Lua::IMapPlot::lGetFeature(lua_State * L) {
    /* XP2 assembly
    0x2cc7e90: push   rbp
    0x2cc7e91: push   rbx
    0x2cc7e92: push   rax
    0x2cc7e93: mov    rbx,rdi
    0x2cc7e96: mov    ebp,0x1
    0x2cc7e9b: mov    esi,0x1
    0x2cc7ea0: mov    edx,0x1
    0x2cc7ea5: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7eaa: test   rax,rax
    0x2cc7ead: je     2cc7ebc
    0x2cc7eaf: mov    rdi,rbx
    0x2cc7eb2: mov    rsi,rax
    0x2cc7eb5: call   1f8b0f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cc7eba: jmp    2cc7ebe
    0x2cc7ebc: xor    ebp,ebp
    0x2cc7ebe: mov    eax,ebp
    0x2cc7ec0: add    rsp,0x8
    0x2cc7ec4: pop    rbx
    0x2cc7ec5: pop    rbp
    0x2cc7ec6: ret
    */
    throw "TODO: reconstruct 0x2cc7e90";
}
// XP2 pending 0x2cc7ed0
int32 GameCore::Lua::IMapPlot::lGetTerrainType(lua_State * L) {
    /* XP2 assembly
    0x2cc7ed0: push   rbx
    0x2cc7ed1: mov    rbx,rdi
    0x2cc7ed4: mov    esi,0x1
    0x2cc7ed9: mov    edx,0x1
    0x2cc7ede: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7ee3: test   rax,rax
    0x2cc7ee6: je     2cc7ef4
    0x2cc7ee8: mov    rdi,rax
    0x2cc7eeb: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2cc7ef0: mov    esi,eax
    0x2cc7ef2: jmp    2cc7ef9
    0x2cc7ef4: mov    esi,0xffffffff
    0x2cc7ef9: mov    rdi,rbx
    0x2cc7efc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7f01: mov    eax,0x1
    0x2cc7f06: pop    rbx
    0x2cc7f07: ret
    */
    throw "TODO: reconstruct 0x2cc7ed0";
}
// XP2 pending 0x2cc7f10
int32 GameCore::Lua::IMapPlot::lGetTerrainClassType(lua_State * L) {
    /* XP2 assembly
    0x2cc7f10: push   rbx
    0x2cc7f11: mov    rbx,rdi
    0x2cc7f14: mov    esi,0x1
    0x2cc7f19: mov    edx,0x1
    0x2cc7f1e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7f23: test   rax,rax
    0x2cc7f26: je     2cc7f34
    0x2cc7f28: mov    rdi,rax
    0x2cc7f2b: call   1e6d8f0 <GameCore::Map::Plot::Instance::GetTerrainClassType() const@plt>
    0x2cc7f30: mov    esi,eax
    0x2cc7f32: jmp    2cc7f39
    0x2cc7f34: mov    esi,0xffffffff
    0x2cc7f39: mov    rdi,rbx
    0x2cc7f3c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7f41: mov    eax,0x1
    0x2cc7f46: pop    rbx
    0x2cc7f47: ret
    */
    throw "TODO: reconstruct 0x2cc7f10";
}
// XP2 pending 0x2cc9800
int32 GameCore::Lua::IMapPlot::lGetImprovementType(lua_State * L) {
    /* XP2 assembly
    0x2cc9800: mov    rsi,QWORD PTR [rip+0xe4ad39]        # 3b14540 <GameCore::Map::Plot::Instance::GetImprovementType() const+0x1b32110>
    0x2cc9807: xor    edx,edx
    0x2cc9809: jmp    1f2c520 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::ImprovementTypes>(lua_State*, GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9800";
}
// XP2 pending 0x2cc9820
int32 GameCore::Lua::IMapPlot::lGetImprovementOwner(lua_State * L) {
    /* XP2 assembly
    0x2cc9820: mov    rsi,QWORD PTR [rip+0xe50529]        # 3b19d50 <GameCore::Map::Plot::Instance::GetImprovementOwner() const+0x16eb680>
    0x2cc9827: xor    edx,edx
    0x2cc9829: jmp    1f332d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9820";
}
// XP2 pending 0x2cc9810
int32 GameCore::Lua::IMapPlot::lIsImprovementPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cc9810: mov    rsi,QWORD PTR [rip+0xe440e9]        # 3b0d900 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const+0x1b2b4c0>
    0x2cc9817: xor    edx,edx
    0x2cc9819: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9810";
}
// XP2 pending 0x2cc8110
int32 GameCore::Lua::IMapPlot::lGetAirUnits(lua_State * L) {
    /* XP2 assembly
    0x2cc8110: push   rbp
    0x2cc8111: push   r15
    0x2cc8113: push   r14
    0x2cc8115: push   r13
    0x2cc8117: push   r12
    0x2cc8119: push   rbx
    0x2cc811a: sub    rsp,0x28
    0x2cc811e: mov    r12,rdi
    0x2cc8121: mov    esi,0x1
    0x2cc8126: mov    edx,0x1
    0x2cc812b: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8130: mov    rbx,rax
    0x2cc8133: xor    ebp,ebp
    0x2cc8135: test   rbx,rbx
    0x2cc8138: je     2cc82ce
    0x2cc813e: mov    rax,QWORD PTR [rbx]
    0x2cc8141: mov    esi,0x49ec56a8
    0x2cc8146: mov    rdi,rbx
    0x2cc8149: call   QWORD PTR [rax+0x18]
    0x2cc814c: test   al,al
    0x2cc814e: je     2cc82ce
    0x2cc8154: mov    rdi,rbx
    0x2cc8157: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2cc815c: cmp    eax,0xffffffff
    0x2cc815f: je     2cc82ce
    0x2cc8165: mov    rdi,rbx
    0x2cc8168: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2cc816d: mov    r14d,eax
    0x2cc8170: cmp    r14d,0xffffffff
    0x2cc8174: je     2cc82ce
    0x2cc817a: mov    rdi,rbx
    0x2cc817d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc8182: mov    r15d,eax
    0x2cc8185: lea    rdi,[rsp+0x8]
    0x2cc818a: call   1e722b0 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::vector()@plt>
    0x2cc818f: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2cc8194: mov    rbp,rax
    0x2cc8197: mov    rbx,rsp
    0x2cc819a: mov    ecx,0x46
    0x2cc819f: mov    rdi,rbx
    0x2cc81a2: mov    esi,r14d
    0x2cc81a5: mov    edx,r15d
    0x2cc81a8: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cc81ad: mov    rdi,rbp
    0x2cc81b0: mov    rsi,rbx
    0x2cc81b3: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2cc81b8: mov    r15,rax
    0x2cc81bb: mov    rdi,r15
    0x2cc81be: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x2cc81c3: mov    rbp,rax
    0x2cc81c6: mov    rdi,r15
    0x2cc81c9: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2cc81ce: cmp    rbp,rax
    0x2cc81d1: je     2cc8251
    0x2cc81d3: mov    r13,rsp
    0x2cc81d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc81e0: mov    rdi,rbp
    0x2cc81e3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2cc81e8: cmp    eax,0x1
    0x2cc81eb: jne    2cc8240
    0x2cc81ed: mov    edi,r14d
    0x2cc81f0: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2cc81f5: mov    rdi,rax
    0x2cc81f8: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2cc81fd: mov    rbx,rax
    0x2cc8200: mov    rdi,rbp
    0x2cc8203: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cc8208: mov    rdi,rbx
    0x2cc820b: mov    esi,eax
    0x2cc820d: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2cc8212: mov    QWORD PTR [rsp],rax
    0x2cc8216: test   rax,rax
    0x2cc8219: je     2cc8240
    0x2cc821b: mov    rdi,rax
    0x2cc821e: call   1e561f0 <GameCore::Cache::Unit::Instance::GetDomain() const@plt>
    0x2cc8223: cmp    eax,0x1
    0x2cc8226: jne    2cc8240
    0x2cc8228: lea    rdi,[rsp+0x8]
    0x2cc822d: mov    rsi,r13
    0x2cc8230: call   1f82c90 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::push_back(GameCore::Cache::Unit::Instance const* const&)@plt>
    0x2cc8235: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc8240: add    rbp,0x8
    0x2cc8244: mov    rdi,r15
    0x2cc8247: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2cc824c: cmp    rbp,rax
    0x2cc824f: jne    2cc81e0
    0x2cc8251: lea    rdi,[rsp+0x8]
    0x2cc8256: call   1e69200 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::size() const@plt>
    0x2cc825b: xor    edx,edx
    0x2cc825d: mov    rdi,r12
    0x2cc8260: mov    esi,eax
    0x2cc8262: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc8267: lea    rbx,[rsp+0x8]
    0x2cc826c: mov    rdi,rbx
    0x2cc826f: call   1e69a00 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::begin()@plt>
    0x2cc8274: mov    rbp,rax
    0x2cc8277: mov    rdi,rbx
    0x2cc827a: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x2cc827f: cmp    rbp,rax
    0x2cc8282: je     2cc82bf
    0x2cc8284: mov    ebx,0x1
    0x2cc8289: lea    r14,[rsp+0x8]
    0x2cc828e: xchg   ax,ax
    0x2cc8290: mov    rsi,QWORD PTR [rbp+0x0]
    0x2cc8294: mov    rdi,r12
    0x2cc8297: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x2cc829c: mov    esi,0xfffffffe
    0x2cc82a1: mov    rdi,r12
    0x2cc82a4: mov    edx,ebx
    0x2cc82a6: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc82ab: add    ebx,0x1
    0x2cc82ae: add    rbp,0x8
    0x2cc82b2: mov    rdi,r14
    0x2cc82b5: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x2cc82ba: cmp    rbp,rax
    0x2cc82bd: jne    2cc8290
    0x2cc82bf: lea    rdi,[rsp+0x8]
    0x2cc82c4: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x2cc82c9: mov    ebp,0x1
    0x2cc82ce: mov    eax,ebp
    0x2cc82d0: add    rsp,0x28
    0x2cc82d4: pop    rbx
    0x2cc82d5: pop    r12
    0x2cc82d7: pop    r13
    0x2cc82d9: pop    r14
    0x2cc82db: pop    r15
    0x2cc82dd: pop    rbp
    0x2cc82de: ret
    0x2cc82df: jmp    2cc82e9
    0x2cc82e1: jmp    2cc82e9
    0x2cc82e3: jmp    2cc82e9
    0x2cc82e5: jmp    2cc82e9
    0x2cc82e7: jmp    2cc82e9
    0x2cc82e9: mov    rbx,rax
    0x2cc82ec: lea    rdi,[rsp+0x8]
    0x2cc82f1: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x2cc82f6: mov    rdi,rbx
    0x2cc82f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cc8110";
}
// XP2 pending 0x2cc7f50
int32 GameCore::Lua::IMapPlot::lGetDistrictType(lua_State * L) {
    /* XP2 assembly
    0x2cc7f50: push   rbx
    0x2cc7f51: mov    rbx,rdi
    0x2cc7f54: mov    esi,0x1
    0x2cc7f59: mov    edx,0x1
    0x2cc7f5e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7f63: test   rax,rax
    0x2cc7f66: je     2cc7f7d
    0x2cc7f68: mov    rcx,QWORD PTR [rax]
    0x2cc7f6b: mov    rdi,rax
    0x2cc7f6e: call   QWORD PTR [rcx+0x38]
    0x2cc7f71: mov    rdi,rax
    0x2cc7f74: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2cc7f79: mov    esi,eax
    0x2cc7f7b: jmp    2cc7f82
    0x2cc7f7d: mov    esi,0xffffffff
    0x2cc7f82: mov    rdi,rbx
    0x2cc7f85: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc7f8a: mov    eax,0x1
    0x2cc7f8f: pop    rbx
    0x2cc7f90: ret
    */
    throw "TODO: reconstruct 0x2cc7f50";
}
// XP2 pending 0x2cc7fa0
int32 GameCore::Lua::IMapPlot::lGetDistrictID(lua_State * L) {
    /* XP2 assembly
    0x2cc7fa0: push   r14
    0x2cc7fa2: push   rbx
    0x2cc7fa3: sub    rsp,0x18
    0x2cc7fa7: mov    rbx,rdi
    0x2cc7faa: lea    rdi,[rsp+0x8]
    0x2cc7faf: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cc7fb4: mov    esi,0x1
    0x2cc7fb9: mov    edx,0x1
    0x2cc7fbe: mov    rdi,rbx
    0x2cc7fc1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc7fc6: test   rax,rax
    0x2cc7fc9: je     2cc7ff1
    0x2cc7fcb: mov    rcx,QWORD PTR [rax]
    0x2cc7fce: mov    rdi,rax
    0x2cc7fd1: call   QWORD PTR [rcx+0x38]
    0x2cc7fd4: lea    r14,[rsp+0x10]
    0x2cc7fd9: mov    rdi,r14
    0x2cc7fdc: mov    rsi,rax
    0x2cc7fdf: call   1e09c10 <GameCore::Map::Plot::CityAttributes::GetDistrict() const@plt>
    0x2cc7fe4: lea    rdi,[rsp+0x8]
    0x2cc7fe9: mov    rsi,r14
    0x2cc7fec: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2cc7ff1: lea    rdi,[rsp+0x8]
    0x2cc7ff6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cc7ffb: mov    rdi,rbx
    0x2cc7ffe: mov    esi,eax
    0x2cc8000: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8005: mov    eax,0x1
    0x2cc800a: add    rsp,0x18
    0x2cc800e: pop    rbx
    0x2cc800f: pop    r14
    0x2cc8011: ret
    */
    throw "TODO: reconstruct 0x2cc7fa0";
}
// XP2 pending 0x2cc8020
int32 GameCore::Lua::IMapPlot::lIsInternalOnlyDistrict(lua_State * L) {
    /* XP2 assembly
    0x2cc8020: push   rbp
    0x2cc8021: push   r14
    0x2cc8023: push   rbx
    0x2cc8024: mov    r14,rdi
    0x2cc8027: mov    esi,0x1
    0x2cc802c: mov    edx,0x1
    0x2cc8031: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8036: mov    rbx,rax
    0x2cc8039: xor    ebp,ebp
    0x2cc803b: test   rbx,rbx
    0x2cc803e: je     2cc8061
    0x2cc8040: mov    rdi,rbx
    0x2cc8043: call   1e97590 <GameCore::Map::Plot::Instance::GetDistrictType() const@plt>
    0x2cc8048: cmp    eax,0xffffffff
    0x2cc804b: je     2cc8061
    0x2cc804d: mov    rax,QWORD PTR [rbx]
    0x2cc8050: mov    rdi,rbx
    0x2cc8053: call   QWORD PTR [rax+0x38]
    0x2cc8056: mov    rdi,rax
    0x2cc8059: call   1f1fd80 <GameCore::Map::Plot::CityAttributes::IsInternalOnlyDistrict() const@plt>
    0x2cc805e: movzx  ebp,al
    0x2cc8061: mov    rdi,r14
    0x2cc8064: mov    esi,ebp
    0x2cc8066: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc806b: mov    eax,0x1
    0x2cc8070: pop    rbx
    0x2cc8071: pop    r14
    0x2cc8073: pop    rbp
    0x2cc8074: ret
    */
    throw "TODO: reconstruct 0x2cc8020";
}
// XP2 pending 0x2cc8080
int32 GameCore::Lua::IMapPlot::lGetWonderType(lua_State * L) {
    /* XP2 assembly
    0x2cc8080: push   rbx
    0x2cc8081: mov    rbx,rdi
    0x2cc8084: mov    esi,0x1
    0x2cc8089: mov    edx,0x1
    0x2cc808e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8093: test   rax,rax
    0x2cc8096: je     2cc80ad
    0x2cc8098: mov    rcx,QWORD PTR [rax]
    0x2cc809b: mov    rdi,rax
    0x2cc809e: call   QWORD PTR [rcx+0x38]
    0x2cc80a1: mov    rdi,rax
    0x2cc80a4: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x2cc80a9: mov    esi,eax
    0x2cc80ab: jmp    2cc80b2
    0x2cc80ad: mov    esi,0xffffffff
    0x2cc80b2: mov    rdi,rbx
    0x2cc80b5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc80ba: mov    eax,0x1
    0x2cc80bf: pop    rbx
    0x2cc80c0: ret
    */
    throw "TODO: reconstruct 0x2cc8080";
}
// XP2 pending 0x2cc80d0
int32 GameCore::Lua::IMapPlot::lIsWonderComplete(lua_State * L) {
    /* XP2 assembly
    0x2cc80d0: push   rbx
    0x2cc80d1: mov    rbx,rdi
    0x2cc80d4: mov    esi,0x1
    0x2cc80d9: mov    edx,0x1
    0x2cc80de: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc80e3: test   rax,rax
    0x2cc80e6: je     2cc80fe
    0x2cc80e8: mov    rcx,QWORD PTR [rax]
    0x2cc80eb: mov    rdi,rax
    0x2cc80ee: call   QWORD PTR [rcx+0x38]
    0x2cc80f1: mov    rdi,rax
    0x2cc80f4: call   1f19bc0 <GameCore::Map::Plot::CityAttributes::IsWonderComplete() const@plt>
    0x2cc80f9: movzx  esi,al
    0x2cc80fc: jmp    2cc8100
    0x2cc80fe: xor    esi,esi
    0x2cc8100: mov    rdi,rbx
    0x2cc8103: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc8108: mov    eax,0x1
    0x2cc810d: pop    rbx
    0x2cc810e: ret
    */
    throw "TODO: reconstruct 0x2cc80d0";
}
// XP2 pending 0x2cc8300
int32 GameCore::Lua::IMapPlot::lIsAdjacentToArea(lua_State * L) {
    /* XP2 assembly
    0x2cc8300: push   r14
    0x2cc8302: push   rbx
    0x2cc8303: push   rax
    0x2cc8304: mov    rbx,rdi
    0x2cc8307: mov    esi,0x1
    0x2cc830c: mov    edx,0x1
    0x2cc8311: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8316: mov    r14,rax
    0x2cc8319: mov    esi,0x2
    0x2cc831e: mov    edx,0x1
    0x2cc8323: mov    rdi,rbx
    0x2cc8326: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc832b: mov    rdi,rax
    0x2cc832e: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2cc8333: mov    rdi,r14
    0x2cc8336: mov    esi,eax
    0x2cc8338: call   1e160c0 <GameCore::Map::Plot::Instance::IsAdjacentToArea(int) const@plt>
    0x2cc833d: movzx  esi,al
    0x2cc8340: mov    rdi,rbx
    0x2cc8343: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc8348: mov    eax,0x1
    0x2cc834d: add    rsp,0x8
    0x2cc8351: pop    rbx
    0x2cc8352: pop    r14
    0x2cc8354: ret
    */
    throw "TODO: reconstruct 0x2cc8300";
}
// XP2 pending 0x2cc8360
int32 GameCore::Lua::IMapPlot::lSharesAdjacentArea(lua_State * L) {
    /* XP2 assembly
    0x2cc8360: push   r14
    0x2cc8362: push   rbx
    0x2cc8363: push   rax
    0x2cc8364: mov    rbx,rdi
    0x2cc8367: mov    esi,0x1
    0x2cc836c: mov    edx,0x1
    0x2cc8371: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8376: mov    r14,rax
    0x2cc8379: mov    esi,0x2
    0x2cc837e: mov    edx,0x1
    0x2cc8383: mov    rdi,rbx
    0x2cc8386: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc838b: mov    rdi,r14
    0x2cc838e: mov    rsi,rax
    0x2cc8391: call   1f15b60 <GameCore::Map::Plot::Instance::SharesAdjacentArea(GameCore::Map::Plot::Instance const*) const@plt>
    0x2cc8396: movzx  esi,al
    0x2cc8399: mov    rdi,rbx
    0x2cc839c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc83a1: mov    eax,0x1
    0x2cc83a6: add    rsp,0x8
    0x2cc83aa: pop    rbx
    0x2cc83ab: pop    r14
    0x2cc83ad: ret
    */
    throw "TODO: reconstruct 0x2cc8360";
}
// XP2 pending 0x2cc9830
int32 GameCore::Lua::IMapPlot::lIsAdjacentToLand(lua_State * L) {
    /* XP2 assembly
    0x2cc9830: mov    rsi,QWORD PTR [rip+0xe45a39]        # 3b0f270 <GameCore::Map::Plot::Instance::IsAdjacentToLand() const+0xf458e0>
    0x2cc9837: xor    edx,edx
    0x2cc9839: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9830";
}
// XP2 pending 0x2cc9840
int32 GameCore::Lua::IMapPlot::lIsAdjacentToShallowWater(lua_State * L) {
    /* XP2 assembly
    0x2cc9840: mov    rsi,QWORD PTR [rip+0xe495b1]        # 3b12df8 <GameCore::Map::Plot::Instance::IsAdjacentToShallowWater() const+0xf49388>
    0x2cc9847: xor    edx,edx
    0x2cc9849: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9840";
}
// XP2 pending 0x2cc83b0
int32 GameCore::Lua::IMapPlot::lGetNearestLandArea(lua_State * L) {
    /* XP2 assembly
    0x2cc83b0: push   rbx
    0x2cc83b1: mov    rbx,rdi
    0x2cc83b4: mov    esi,0x1
    0x2cc83b9: mov    edx,0x1
    0x2cc83be: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc83c3: mov    rdi,rax
    0x2cc83c6: call   1eefef0 <GameCore::Map::Plot::Instance::GetNearestLandArea() const@plt>
    0x2cc83cb: mov    rdi,rbx
    0x2cc83ce: mov    rsi,rax
    0x2cc83d1: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc83d6: mov    eax,0x1
    0x2cc83db: pop    rbx
    0x2cc83dc: ret
    */
    throw "TODO: reconstruct 0x2cc83b0";
}
// XP2 pending 0x2cc83e0
int32 GameCore::Lua::IMapPlot::lGetNearestLandPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc83e0: push   rbx
    0x2cc83e1: mov    rbx,rdi
    0x2cc83e4: mov    esi,0x1
    0x2cc83e9: mov    edx,0x1
    0x2cc83ee: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc83f3: mov    rdi,rax
    0x2cc83f6: call   1eaf060 <GameCore::Map::Plot::Instance::GetNearestLandPlot() const@plt>
    0x2cc83fb: mov    rdi,rbx
    0x2cc83fe: mov    rsi,rax
    0x2cc8401: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2cc8406: mov    eax,0x1
    0x2cc840b: pop    rbx
    0x2cc840c: ret
    */
    throw "TODO: reconstruct 0x2cc83e0";
}
// XP2 pending 0x2cc9850
int32 GameCore::Lua::IMapPlot::lIsAdjacentOwned(lua_State * L) {
    /* XP2 assembly
    0x2cc9850: mov    rsi,QWORD PTR [rip+0xe42789]        # 3b0bfe0 <GameCore::Map::Plot::Instance::IsAdjacentOwned() const+0xf41c90>
    0x2cc9857: xor    edx,edx
    0x2cc9859: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9850";
}
// XP2 pending 0x2cc9860
int32 GameCore::Lua::IMapPlot::lIsAdjacentPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cc9860: mov    rsi,QWORD PTR [rip+0xe52d71]        # 3b1c5d8 <GameCore::Map::Plot::Instance::IsAdjacentPlayer(GameCore::PlayerTypes, bool) const+0xf52228>
    0x2cc9867: xor    edx,edx
    0x2cc9869: jmp    1e79730 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool, GameCore::PlayerTypes, bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9860";
}
// XP2 pending 0x2cc97d0
int32 GameCore::Lua::IMapPlot::lIsRoute(lua_State * L) {
    /* XP2 assembly
    0x2cc97d0: mov    rsi,QWORD PTR [rip+0xe57581]        # 3b20d58 <GameCore::Map::Plot::Instance::IsRoute() const+0x1a3d7e8>
    0x2cc97d7: xor    edx,edx
    0x2cc97d9: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc97d0";
}
// XP2 pending 0x2cc9650
int32 GameCore::Lua::IMapPlot::lIsImpassable(lua_State * L) {
    /* XP2 assembly
    0x2cc9650: mov    rsi,QWORD PTR [rip+0xe4d0e1]        # 3b16738 <GameCore::Map::Plot::Instance::IsImpassable() const+0x1b34278>
    0x2cc9657: xor    edx,edx
    0x2cc9659: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9650";
}
// XP2 pending 0x2cc9660
int32 GameCore::Lua::IMapPlot::lIsNaturalWonder(lua_State * L) {
    /* XP2 assembly
    0x2cc9660: mov    rsi,QWORD PTR [rip+0xe4e291]        # 3b178f8 <GameCore::Map::Plot::Instance::IsNaturalWonder() const+0xf4d2b8>
    0x2cc9667: xor    edx,edx
    0x2cc9669: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9660";
}
// XP2 pending 0x2cc9670
int32 GameCore::Lua::IMapPlot::lIsStartingPlot(lua_State * L) {
    /* XP2 assembly
    0x2cc9670: mov    rsi,QWORD PTR [rip+0xe55fd9]        # 3b1f650 <GameCore::Map::Plot::Instance::IsStartingPlot() const+0xe557a0>
    0x2cc9677: xor    edx,edx
    0x2cc9679: jmp    1ea58a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9670";
}
// XP2 pending 0x2cc9680
int32 GameCore::Lua::IMapPlot::lGetWorkerCount(lua_State * L) {
    /* XP2 assembly
    0x2cc9680: mov    rsi,QWORD PTR [rip+0xe3c9d9]        # 3b06060 <GameCore::Map::Plot::Instance::GetWorkerCount() const+0xf3b970>
    0x2cc9687: xor    edx,edx
    0x2cc9689: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9680";
}
// XP2 pending 0x2cc8410
int32 GameCore::Lua::IMapPlot::lGetContinentType(lua_State * L) {
    /* XP2 assembly
    0x2cc8410: push   rbx
    0x2cc8411: mov    rbx,rdi
    0x2cc8414: mov    esi,0x1
    0x2cc8419: mov    edx,0x1
    0x2cc841e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8423: test   rax,rax
    0x2cc8426: je     2cc8437
    0x2cc8428: mov    rdi,rax
    0x2cc842b: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2cc8430: mov    rdi,rbx
    0x2cc8433: mov    esi,eax
    0x2cc8435: jmp    2cc843c
    0x2cc8437: xor    esi,esi
    0x2cc8439: mov    rdi,rbx
    0x2cc843c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8441: mov    eax,0x1
    0x2cc8446: pop    rbx
    0x2cc8447: ret
    */
    throw "TODO: reconstruct 0x2cc8410";
}
// XP2 pending 0x2cc8450
int32 GameCore::Lua::IMapPlot::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2cc8450: push   rbp
    0x2cc8451: push   r15
    0x2cc8453: push   r14
    0x2cc8455: push   r13
    0x2cc8457: push   r12
    0x2cc8459: push   rbx
    0x2cc845a: push   rax
    0x2cc845b: mov    rbx,rdi
    0x2cc845e: mov    esi,0x1
    0x2cc8463: mov    edx,0x1
    0x2cc8468: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc846d: mov    r14,rax
    0x2cc8470: mov    esi,0x2
    0x2cc8475: mov    rdi,rbx
    0x2cc8478: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc847d: mov    r15d,eax
    0x2cc8480: mov    rax,QWORD PTR [r14]
    0x2cc8483: mov    esi,0x49ec56a8
    0x2cc8488: mov    rdi,r14
    0x2cc848b: call   QWORD PTR [rax+0x10]
    0x2cc848e: test   al,al
    0x2cc8490: je     2cc849f
    0x2cc8492: xor    r13d,r13d
    0x2cc8495: call   1ed6520 <GameCore::Cache::Context::GetLocalObserver()@plt>
    0x2cc849a: mov    r12d,eax
    0x2cc849d: jmp    2cc84a8
    0x2cc849f: mov    r13b,0x1
    0x2cc84a2: mov    r12d,0xffffffff
    0x2cc84a8: mov    rdi,rbx
    0x2cc84ab: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc84b0: cmp    eax,0x3
    0x2cc84b3: jl     2cc84c5
    0x2cc84b5: mov    esi,0x3
    0x2cc84ba: mov    rdi,rbx
    0x2cc84bd: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cc84c2: mov    r13d,eax
    0x2cc84c5: mov    rdi,rbx
    0x2cc84c8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc84cd: cmp    eax,0x4
    0x2cc84d0: jl     2cc84fc
    0x2cc84d2: mov    esi,0x4
    0x2cc84d7: mov    rdi,rbx
    0x2cc84da: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc84df: mov    ebp,eax
    0x2cc84e1: cmp    ebp,0xffffffff
    0x2cc84e4: je     2cc84f9
    0x2cc84e6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2cc84eb: mov    rdi,rax
    0x2cc84ee: mov    esi,ebp
    0x2cc84f0: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2cc84f5: test   al,al
    0x2cc84f7: je     2cc84fc
    0x2cc84f9: mov    r12d,ebp
    0x2cc84fc: test   r14,r14
    0x2cc84ff: je     2cc851a
    0x2cc8501: movzx  ecx,r13b
    0x2cc8505: mov    rdi,r14
    0x2cc8508: mov    esi,r15d
    0x2cc850b: mov    edx,r12d
    0x2cc850e: call   1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2cc8513: mov    rdi,rbx
    0x2cc8516: mov    esi,eax
    0x2cc8518: jmp    2cc851f
    0x2cc851a: xor    esi,esi
    0x2cc851c: mov    rdi,rbx
    0x2cc851f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8524: mov    eax,0x1
    0x2cc8529: add    rsp,0x8
    0x2cc852d: pop    rbx
    0x2cc852e: pop    r12
    0x2cc8530: pop    r13
    0x2cc8532: pop    r14
    0x2cc8534: pop    r15
    0x2cc8536: pop    rbp
    0x2cc8537: ret
    */
    throw "TODO: reconstruct 0x2cc8450";
}
// XP2 pending 0x2cc9870
int32 GameCore::Lua::IMapPlot::lGetAppeal(lua_State * L) {
    /* XP2 assembly
    0x2cc9870: mov    esi,0x31
    0x2cc9875: xor    edx,edx
    0x2cc9877: jmp    1f63e30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Map::Plot::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cc9870";
}
// XP2 pending 0x2cc8540
int32 GameCore::Lua::IMapPlot::lIsChokepoint(lua_State * L) {
    /* XP2 assembly
    0x2cc8540: push   rbp
    0x2cc8541: push   r14
    0x2cc8543: push   rbx
    0x2cc8544: mov    rbx,rdi
    0x2cc8547: mov    esi,0x1
    0x2cc854c: mov    edx,0x1
    0x2cc8551: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8556: mov    rbp,rax
    0x2cc8559: xor    r14d,r14d
    0x2cc855c: test   rbp,rbp
    0x2cc855f: je     2cc8580
    0x2cc8561: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc8565: mov    esi,0x49ec56a8
    0x2cc856a: mov    rdi,rbp
    0x2cc856d: call   QWORD PTR [rax+0x18]
    0x2cc8570: test   al,al
    0x2cc8572: je     2cc8580
    0x2cc8574: mov    rdi,rbp
    0x2cc8577: call   1f35800 <GameCore::Cache::Map::Plot::Instance::IsChokepoint() const@plt>
    0x2cc857c: movzx  r14d,al
    0x2cc8580: mov    rdi,rbx
    0x2cc8583: mov    esi,r14d
    0x2cc8586: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc858b: mov    eax,0x1
    0x2cc8590: pop    rbx
    0x2cc8591: pop    r14
    0x2cc8593: pop    rbp
    0x2cc8594: ret
    */
    throw "TODO: reconstruct 0x2cc8540";
}
// XP2 pending 0x2cc85a0
int32 GameCore::Lua::IMapPlot::lIsValidFoundLocation(lua_State * L) {
    /* XP2 assembly
    0x2cc85a0: push   rbp
    0x2cc85a1: push   r14
    0x2cc85a3: push   rbx
    0x2cc85a4: mov    rbx,rdi
    0x2cc85a7: mov    esi,0x1
    0x2cc85ac: mov    edx,0x1
    0x2cc85b1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc85b6: mov    rbp,rax
    0x2cc85b9: xor    r14d,r14d
    0x2cc85bc: test   rbp,rbp
    0x2cc85bf: je     2cc85e0
    0x2cc85c1: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc85c5: mov    esi,0x49ec56a8
    0x2cc85ca: mov    rdi,rbp
    0x2cc85cd: call   QWORD PTR [rax+0x18]
    0x2cc85d0: test   al,al
    0x2cc85d2: je     2cc85e0
    0x2cc85d4: mov    rdi,rbp
    0x2cc85d7: call   1f03b60 <GameCore::Cache::Map::Plot::Instance::IsValidFoundLocation() const@plt>
    0x2cc85dc: movzx  r14d,al
    0x2cc85e0: mov    rdi,rbx
    0x2cc85e3: mov    esi,r14d
    0x2cc85e6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc85eb: mov    eax,0x1
    0x2cc85f0: pop    rbx
    0x2cc85f1: pop    r14
    0x2cc85f3: pop    rbp
    0x2cc85f4: ret
    */
    throw "TODO: reconstruct 0x2cc85a0";
}
// XP2 pending 0x2cc8600
int32 GameCore::Lua::IMapPlot::lGetMovementCost(lua_State * L) {
    /* XP2 assembly
    0x2cc8600: push   rbx
    0x2cc8601: mov    rbx,rdi
    0x2cc8604: mov    esi,0x1
    0x2cc8609: mov    edx,0x1
    0x2cc860e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8613: test   rax,rax
    0x2cc8616: je     2cc8625
    0x2cc8618: mov    rcx,QWORD PTR [rax]
    0x2cc861b: mov    rdi,rax
    0x2cc861e: call   QWORD PTR [rcx+0x20]
    0x2cc8621: mov    esi,eax
    0x2cc8623: jmp    2cc8627
    0x2cc8625: xor    esi,esi
    0x2cc8627: mov    rdi,rbx
    0x2cc862a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc862f: mov    eax,0x1
    0x2cc8634: pop    rbx
    0x2cc8635: ret
    */
    throw "TODO: reconstruct 0x2cc8600";
}
// XP2 pending 0x2cc8640
int32 GameCore::Lua::IMapPlot::lGetDefenseModifier(lua_State * L) {
    /* XP2 assembly
    0x2cc8640: push   rbx
    0x2cc8641: mov    rbx,rdi
    0x2cc8644: mov    esi,0x1
    0x2cc8649: mov    edx,0x1
    0x2cc864e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8653: test   rax,rax
    0x2cc8656: je     2cc8665
    0x2cc8658: mov    rcx,QWORD PTR [rax]
    0x2cc865b: mov    rdi,rax
    0x2cc865e: call   QWORD PTR [rcx+0x28]
    0x2cc8661: mov    esi,eax
    0x2cc8663: jmp    2cc8667
    0x2cc8665: xor    esi,esi
    0x2cc8667: mov    rdi,rbx
    0x2cc866a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc866f: mov    eax,0x1
    0x2cc8674: pop    rbx
    0x2cc8675: ret
    */
    throw "TODO: reconstruct 0x2cc8640";
}
// XP2 pending 0x2cc8860
int32 GameCore::Lua::IMapPlot::lGetAdjacencyBonusType(lua_State * L) {
    /* XP2 assembly
    0x2cc8860: push   rbp
    0x2cc8861: push   r15
    0x2cc8863: push   r14
    0x2cc8865: push   r13
    0x2cc8867: push   r12
    0x2cc8869: push   rbx
    0x2cc886a: sub    rsp,0x18
    0x2cc886e: mov    rbx,rdi
    0x2cc8871: mov    esi,0x1
    0x2cc8876: mov    edx,0x1
    0x2cc887b: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8880: mov    r14,rax
    0x2cc8883: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2cc8888: mov    rbp,rax
    0x2cc888b: mov    rax,QWORD PTR [r14]
    0x2cc888e: xor    esi,esi
    0x2cc8890: mov    rdi,r14
    0x2cc8893: call   QWORD PTR [rax+0x18]
    0x2cc8896: test   al,al
    0x2cc8898: mov    QWORD PTR [rsp+0x10],rbp
    0x2cc889d: jne    2cc88ba
    0x2cc889f: mov    rax,QWORD PTR [rbp+0x0]
    0x2cc88a3: mov    r15,QWORD PTR [rax+0x48]
    0x2cc88a7: mov    rdi,r14
    0x2cc88aa: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc88af: mov    rdi,rbp
    0x2cc88b2: mov    esi,eax
    0x2cc88b4: call   r15
    0x2cc88b7: mov    r14,rax
    0x2cc88ba: mov    esi,0x2
    0x2cc88bf: mov    rdi,rbx
    0x2cc88c2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88c7: mov    r12d,eax
    0x2cc88ca: mov    esi,0x3
    0x2cc88cf: mov    rdi,rbx
    0x2cc88d2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88d7: mov    r13d,eax
    0x2cc88da: mov    esi,0x4
    0x2cc88df: mov    rdi,rbx
    0x2cc88e2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88e7: mov    ebp,eax
    0x2cc88e9: mov    esi,0x5
    0x2cc88ee: mov    rdi,rbx
    0x2cc88f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc88f6: mov    r15d,eax
    0x2cc88f9: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2cc8901: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cc8906: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2cc890b: lea    rcx,[rsp+0xc]
    0x2cc8910: mov    QWORD PTR [rsp],rcx
    0x2cc8914: mov    rdi,rax
    0x2cc8917: mov    esi,r12d
    0x2cc891a: mov    edx,r13d
    0x2cc891d: mov    ecx,ebp
    0x2cc891f: mov    r8,r14
    0x2cc8922: mov    r9d,r15d
    0x2cc8925: call   1f46c90 <GameCore::Map::Improvement::Yields::GetAdjacencyBonusType(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, int&) const@plt>
    0x2cc892a: mov    rdi,rbx
    0x2cc892d: mov    esi,eax
    0x2cc892f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8934: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc8938: mov    rdi,rbx
    0x2cc893b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc8940: mov    eax,0x2
    0x2cc8945: add    rsp,0x18
    0x2cc8949: pop    rbx
    0x2cc894a: pop    r12
    0x2cc894c: pop    r13
    0x2cc894e: pop    r14
    0x2cc8950: pop    r15
    0x2cc8952: pop    rbp
    0x2cc8953: ret
    */
    throw "TODO: reconstruct 0x2cc8860";
}
// XP2 pending 0x2cc8960
int32 GameCore::Lua::IMapPlot::lGetAdjacencyBonusTooltip(lua_State * L) {
    /* XP2 assembly
    0x2cc8960: push   rbp
    0x2cc8961: push   r15
    0x2cc8963: push   r14
    0x2cc8965: push   r13
    0x2cc8967: push   r12
    0x2cc8969: push   rbx
    0x2cc896a: sub    rsp,0xa8
    0x2cc8971: mov    rbp,rdi
    0x2cc8974: mov    esi,0x1
    0x2cc8979: mov    edx,0x1
    0x2cc897e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8983: mov    rbx,rax
    0x2cc8986: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2cc898b: mov    r15,rax
    0x2cc898e: mov    rax,QWORD PTR [rbx]
    0x2cc8991: xor    esi,esi
    0x2cc8993: mov    rdi,rbx
    0x2cc8996: call   QWORD PTR [rax+0x18]
    0x2cc8999: test   al,al
    0x2cc899b: mov    QWORD PTR [rsp+0x20],r15
    0x2cc89a0: je     2cc89a7
    0x2cc89a2: mov    r15,rbx
    0x2cc89a5: jmp    2cc89c1
    0x2cc89a7: mov    rax,QWORD PTR [r15]
    0x2cc89aa: mov    r14,QWORD PTR [rax+0x48]
    0x2cc89ae: mov    rdi,rbx
    0x2cc89b1: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc89b6: mov    rdi,r15
    0x2cc89b9: mov    esi,eax
    0x2cc89bb: call   r14
    0x2cc89be: mov    r15,rax
    0x2cc89c1: mov    esi,0x2
    0x2cc89c6: mov    rdi,rbp
    0x2cc89c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc89ce: mov    r12d,eax
    0x2cc89d1: mov    esi,0x3
    0x2cc89d6: mov    rdi,rbp
    0x2cc89d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc89de: mov    r13d,eax
    0x2cc89e1: mov    esi,0x4
    0x2cc89e6: mov    rdi,rbp
    0x2cc89e9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc89ee: mov    ebx,eax
    0x2cc89f0: mov    esi,0x5
    0x2cc89f5: mov    QWORD PTR [rsp+0x18],rbp
    0x2cc89fa: mov    rdi,rbp
    0x2cc89fd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8a02: mov    r14d,eax
    0x2cc8a05: mov    rdi,QWORD PTR [rsp+0x20]
    0x2cc8a0a: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2cc8a0f: mov    DWORD PTR [rsp],r14d
    0x2cc8a13: lea    rdi,[rsp+0x10]
    0x2cc8a18: mov    rsi,rax
    0x2cc8a1b: mov    edx,r12d
    0x2cc8a1e: mov    ecx,r13d
    0x2cc8a21: mov    r8d,ebx
    0x2cc8a24: mov    r9,r15
    0x2cc8a27: call   1e9d4b0 <GameCore::Map::Improvement::Yields::GetAdjacencyBonusTooltip(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*, GameCore::YieldTypes) const@plt>
    0x2cc8a2c: lea    rdi,[rsp+0x8]
    0x2cc8a31: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2cc8a36: mov    r13,r15
    0x2cc8a39: mov    rdi,r13
    0x2cc8a3c: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2cc8a41: cmp    eax,0xffffffff
    0x2cc8a44: mov    r14,QWORD PTR [rsp+0x18]
    0x2cc8a49: je     2cc8a7d
    0x2cc8a4b: lea    rsi,[rip+0x2b8529]        # 2f80f7b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7bb>
    0x2cc8a52: lea    rdi,[rsp+0x28]
    0x2cc8a57: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8a5c: lea    rdi,[rsp+0x28]
    0x2cc8a61: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8a66: lea    rdi,[rsp+0x8]
    0x2cc8a6b: mov    rsi,rax
    0x2cc8a6e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2cc8a73: lea    rdi,[rsp+0x28]
    0x2cc8a78: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8a7d: mov    edi,r12d
    0x2cc8a80: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2cc8a85: mov    r15,rax
    0x2cc8a88: mov    rdi,r13
    0x2cc8a8b: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2cc8a90: mov    ebx,eax
    0x2cc8a92: cmp    ebx,0xffffffff
    0x2cc8a95: je     2cc8b9e
    0x2cc8a9b: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2cc8aa0: mov    rdi,rax
    0x2cc8aa3: mov    esi,ebx
    0x2cc8aa5: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2cc8aaa: mov    r12,rax
    0x2cc8aad: mov    rdi,r12
    0x2cc8ab0: call   1ef16d0 <GameCore::Definition::Feature::IsRemovable() const@plt>
    0x2cc8ab5: test   al,al
    0x2cc8ab7: je     2cc8b9e
    0x2cc8abd: mov    rdi,r12
    0x2cc8ac0: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x2cc8ac5: test   rax,rax
    0x2cc8ac8: je     2cc8b9e
    0x2cc8ace: mov    rdi,r12
    0x2cc8ad1: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x2cc8ad6: mov    rdi,rax
    0x2cc8ad9: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2cc8ade: mov    ebx,eax
    0x2cc8ae0: cmp    ebx,0xffffffff
    0x2cc8ae3: je     2cc8afb
    0x2cc8ae5: mov    rdi,r15
    0x2cc8ae8: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2cc8aed: mov    rdi,rax
    0x2cc8af0: mov    esi,ebx
    0x2cc8af2: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2cc8af7: test   al,al
    0x2cc8af9: je     2cc8b3a
    0x2cc8afb: lea    rsi,[rip+0x2b84bc]        # 2f80fbe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7fe>
    0x2cc8b02: lea    rdi,[rsp+0x28]
    0x2cc8b07: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8b0c: mov    rdi,r12
    0x2cc8b0f: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2cc8b14: lea    rdi,[rsp+0x28]
    0x2cc8b19: mov    rsi,rax
    0x2cc8b1c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8b21: lea    rdi,[rsp+0x28]
    0x2cc8b26: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8b2b: lea    rdi,[rsp+0x8]
    0x2cc8b30: mov    rsi,rax
    0x2cc8b33: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8b38: jmp    2cc8b94
    0x2cc8b3a: lea    rsi,[rip+0x2b845b]        # 2f80f9c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x7dc>
    0x2cc8b41: lea    rdi,[rsp+0x28]
    0x2cc8b46: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8b4b: mov    rdi,r12
    0x2cc8b4e: call   1e13f90 <GameCore::Definition::Feature::GetRemoveTechReference() const@plt>
    0x2cc8b53: mov    rdi,rax
    0x2cc8b56: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2cc8b5b: lea    rdi,[rsp+0x28]
    0x2cc8b60: mov    rsi,rax
    0x2cc8b63: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8b68: mov    rdi,r12
    0x2cc8b6b: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2cc8b70: lea    rdi,[rsp+0x28]
    0x2cc8b75: mov    rsi,rax
    0x2cc8b78: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8b7d: lea    rdi,[rsp+0x28]
    0x2cc8b82: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8b87: lea    rdi,[rsp+0x8]
    0x2cc8b8c: mov    rsi,rax
    0x2cc8b8f: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8b94: lea    rdi,[rsp+0x28]
    0x2cc8b99: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8b9e: mov    rdi,r15
    0x2cc8ba1: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2cc8ba6: mov    rbx,rax
    0x2cc8ba9: mov    rdi,r13
    0x2cc8bac: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2cc8bb1: mov    rdi,rbx
    0x2cc8bb4: mov    esi,eax
    0x2cc8bb6: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x2cc8bbb: mov    ebx,eax
    0x2cc8bbd: cmp    ebx,0xffffffff
    0x2cc8bc0: je     2cc8c8b
    0x2cc8bc6: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2cc8bcb: mov    rdi,rax
    0x2cc8bce: mov    esi,ebx
    0x2cc8bd0: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2cc8bd5: mov    rbx,rax
    0x2cc8bd8: test   rbx,rbx
    0x2cc8bdb: je     2cc8c8b
    0x2cc8be1: mov    rdi,rbx
    0x2cc8be4: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x2cc8be9: mov    rdi,rax
    0x2cc8bec: call   1e2dcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const@plt>
    0x2cc8bf1: test   eax,eax
    0x2cc8bf3: je     2cc8c8b
    0x2cc8bf9: mov    rdi,rbx
    0x2cc8bfc: call   1e19020 <GameCore::Definition::Resource::GetHarvests() const@plt>
    0x2cc8c01: xor    esi,esi
    0x2cc8c03: mov    rdi,rax
    0x2cc8c06: call   1f2c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::At(unsigned int) const@plt>
    0x2cc8c0b: mov    rdi,rax
    0x2cc8c0e: call   1f338a0 <GameCore::Definition::Resource_Harvest::GetPrereqTechReference() const@plt>
    0x2cc8c13: mov    r12,rax
    0x2cc8c16: test   r12,r12
    0x2cc8c19: je     2cc8c44
    0x2cc8c1b: mov    rdi,r12
    0x2cc8c1e: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2cc8c23: mov    ebp,eax
    0x2cc8c25: cmp    ebp,0xffffffff
    0x2cc8c28: je     2cc8c44
    0x2cc8c2a: mov    rdi,r15
    0x2cc8c2d: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2cc8c32: mov    rdi,rax
    0x2cc8c35: mov    esi,ebp
    0x2cc8c37: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2cc8c3c: test   al,al
    0x2cc8c3e: je     2cc8d00
    0x2cc8c44: lea    rsi,[rip+0x2b83b4]        # 2f80fff <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x83f>
    0x2cc8c4b: lea    rdi,[rsp+0x28]
    0x2cc8c50: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8c55: mov    rdi,rbx
    0x2cc8c58: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2cc8c5d: lea    rdi,[rsp+0x28]
    0x2cc8c62: mov    rsi,rax
    0x2cc8c65: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8c6a: lea    rdi,[rsp+0x28]
    0x2cc8c6f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8c74: lea    rdi,[rsp+0x8]
    0x2cc8c79: mov    rsi,rax
    0x2cc8c7c: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8c81: lea    rdi,[rsp+0x28]
    0x2cc8c86: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8c8b: lea    rdi,[rsp+0x10]
    0x2cc8c90: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cc8c95: mov    rbx,rax
    0x2cc8c98: lea    rdi,[rsp+0x10]
    0x2cc8c9d: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2cc8ca2: mov    rdi,r14
    0x2cc8ca5: mov    rsi,rbx
    0x2cc8ca8: mov    rdx,rax
    0x2cc8cab: call   1e7f690 <lua_pushlstring(lua_State*, char const*, unsigned long)@plt>
    0x2cc8cb0: lea    rdi,[rsp+0x8]
    0x2cc8cb5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cc8cba: mov    rbx,rax
    0x2cc8cbd: lea    rdi,[rsp+0x8]
    0x2cc8cc2: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2cc8cc7: mov    rdi,r14
    0x2cc8cca: mov    rsi,rbx
    0x2cc8ccd: mov    rdx,rax
    0x2cc8cd0: call   1e7f690 <lua_pushlstring(lua_State*, char const*, unsigned long)@plt>
    0x2cc8cd5: lea    rdi,[rsp+0x8]
    0x2cc8cda: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8cdf: lea    rdi,[rsp+0x10]
    0x2cc8ce4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8ce9: mov    eax,0x2
    0x2cc8cee: add    rsp,0xa8
    0x2cc8cf5: pop    rbx
    0x2cc8cf6: pop    r12
    0x2cc8cf8: pop    r13
    0x2cc8cfa: pop    r14
    0x2cc8cfc: pop    r15
    0x2cc8cfe: pop    rbp
    0x2cc8cff: ret
    0x2cc8d00: lea    rsi,[rip+0x2b82d6]        # 2f80fdd <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x81d>
    0x2cc8d07: lea    rdi,[rsp+0x28]
    0x2cc8d0c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2cc8d11: mov    rdi,r12
    0x2cc8d14: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2cc8d19: lea    rdi,[rsp+0x28]
    0x2cc8d1e: mov    rsi,rax
    0x2cc8d21: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8d26: mov    rdi,rbx
    0x2cc8d29: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2cc8d2e: lea    rdi,[rsp+0x28]
    0x2cc8d33: mov    rsi,rax
    0x2cc8d36: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2cc8d3b: lea    rdi,[rsp+0x28]
    0x2cc8d40: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8d45: lea    rdi,[rsp+0x8]
    0x2cc8d4a: mov    rsi,rax
    0x2cc8d4d: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2cc8d52: jmp    2cc8c81
    0x2cc8d57: jmp    2cc8d89
    0x2cc8d59: jmp    2cc8d89
    0x2cc8d5b: jmp    2cc8d89
    0x2cc8d5d: jmp    2cc8d89
    0x2cc8d5f: jmp    2cc8d89
    0x2cc8d61: jmp    2cc8d89
    0x2cc8d63: jmp    2cc8d89
    0x2cc8d65: jmp    2cc8d7a
    0x2cc8d67: jmp    2cc8d7a
    0x2cc8d69: jmp    2cc8d7a
    0x2cc8d6b: jmp    2cc8d89
    0x2cc8d6d: jmp    2cc8d89
    0x2cc8d6f: jmp    2cc8d7a
    0x2cc8d71: jmp    2cc8d89
    0x2cc8d73: mov    rbx,rax
    0x2cc8d76: jmp    2cc8d96
    0x2cc8d78: jmp    2cc8d89
    0x2cc8d7a: mov    rbx,rax
    0x2cc8d7d: lea    rdi,[rsp+0x28]
    0x2cc8d82: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8d87: jmp    2cc8d8c
    0x2cc8d89: mov    rbx,rax
    0x2cc8d8c: lea    rdi,[rsp+0x8]
    0x2cc8d91: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8d96: lea    rdi,[rsp+0x10]
    0x2cc8d9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2cc8da0: mov    rdi,rbx
    0x2cc8da3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cc8960";
}
// XP2 pending 0x2cc8680
int32 GameCore::Lua::IMapPlot::lGetAdjacencyYield(lua_State * L) {
    /* XP2 assembly
    0x2cc8680: push   rbp
    0x2cc8681: push   r15
    0x2cc8683: push   r14
    0x2cc8685: push   r12
    0x2cc8687: push   rbx
    0x2cc8688: mov    rbx,rdi
    0x2cc868b: mov    esi,0x1
    0x2cc8690: mov    edx,0x1
    0x2cc8695: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc869a: mov    r14,rax
    0x2cc869d: xor    ebp,ebp
    0x2cc869f: test   r14,r14
    0x2cc86a2: je     2cc8702
    0x2cc86a4: mov    rdi,rbx
    0x2cc86a7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc86ac: cmp    eax,0x5
    0x2cc86af: jl     2cc8702
    0x2cc86b1: mov    esi,0x2
    0x2cc86b6: mov    rdi,rbx
    0x2cc86b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86be: mov    r15d,eax
    0x2cc86c1: mov    esi,0x3
    0x2cc86c6: mov    rdi,rbx
    0x2cc86c9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86ce: mov    r12d,eax
    0x2cc86d1: mov    esi,0x4
    0x2cc86d6: mov    rdi,rbx
    0x2cc86d9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86de: mov    ebp,eax
    0x2cc86e0: mov    esi,0x5
    0x2cc86e5: mov    rdi,rbx
    0x2cc86e8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc86ed: mov    rdi,r14
    0x2cc86f0: mov    esi,r15d
    0x2cc86f3: mov    edx,r12d
    0x2cc86f6: mov    ecx,ebp
    0x2cc86f8: mov    r8d,eax
    0x2cc86fb: call   1e31370 <GameCore::Map::Plot::Instance::GetAdjacencyYield(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes) const@plt>
    0x2cc8700: mov    ebp,eax
    0x2cc8702: mov    rdi,rbx
    0x2cc8705: mov    esi,ebp
    0x2cc8707: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc870c: mov    eax,0x1
    0x2cc8711: pop    rbx
    0x2cc8712: pop    r12
    0x2cc8714: pop    r14
    0x2cc8716: pop    r15
    0x2cc8718: pop    rbp
    0x2cc8719: ret
    */
    throw "TODO: reconstruct 0x2cc8680";
}
// XP2 pending 0x2cc8db0
int32 GameCore::Lua::IMapPlot::lIsNationalPark(lua_State * L) {
    /* XP2 assembly
    0x2cc8db0: push   r15
    0x2cc8db2: push   r14
    0x2cc8db4: push   r12
    0x2cc8db6: push   rbx
    0x2cc8db7: sub    rsp,0x18
    0x2cc8dbb: mov    r14,rdi
    0x2cc8dbe: mov    esi,0x1
    0x2cc8dc3: mov    edx,0x1
    0x2cc8dc8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8dcd: mov    rbx,rax
    0x2cc8dd0: test   rbx,rbx
    0x2cc8dd3: je     2cc8e14
    0x2cc8dd5: mov    rax,QWORD PTR [rbx]
    0x2cc8dd8: mov    esi,0x49ec56a8
    0x2cc8ddd: mov    rdi,rbx
    0x2cc8de0: call   QWORD PTR [rax+0x18]
    0x2cc8de3: test   al,al
    0x2cc8de5: je     2cc8e18
    0x2cc8de7: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x2cc8dec: mov    rdi,rax
    0x2cc8def: call   1ea3530 <GameCore::Cache::Game::Instance::GetNationalParks() const@plt>
    0x2cc8df4: mov    r15,rax
    0x2cc8df7: lea    r12,[rsp+0x10]
    0x2cc8dfc: mov    rdi,r12
    0x2cc8dff: mov    rsi,rbx
    0x2cc8e02: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8e07: mov    rdi,r15
    0x2cc8e0a: mov    rsi,r12
    0x2cc8e0d: call   1e03fa0 <GameCore::Cache::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x2cc8e12: jmp    2cc8e3b
    0x2cc8e14: xor    eax,eax
    0x2cc8e16: jmp    2cc8e3b
    0x2cc8e18: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2cc8e1d: mov    r15,rax
    0x2cc8e20: lea    r12,[rsp+0x8]
    0x2cc8e25: mov    rdi,r12
    0x2cc8e28: mov    rsi,rbx
    0x2cc8e2b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8e30: mov    rdi,r15
    0x2cc8e33: mov    rsi,r12
    0x2cc8e36: call   1f528e0 <GameCore::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x2cc8e3b: movzx  esi,al
    0x2cc8e3e: mov    rdi,r14
    0x2cc8e41: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc8e46: mov    eax,0x1
    0x2cc8e4b: add    rsp,0x18
    0x2cc8e4f: pop    rbx
    0x2cc8e50: pop    r12
    0x2cc8e52: pop    r14
    0x2cc8e54: pop    r15
    0x2cc8e56: ret
    */
    throw "TODO: reconstruct 0x2cc8db0";
}
// XP2 pending 0x2cc8e60
int32 GameCore::Lua::IMapPlot::lGetNationalParkName(lua_State * L) {
    /* XP2 assembly
    0x2cc8e60: push   r15
    0x2cc8e62: push   r14
    0x2cc8e64: push   rbx
    0x2cc8e65: sub    rsp,0x110
    0x2cc8e6c: mov    r14,rdi
    0x2cc8e6f: mov    esi,0x1
    0x2cc8e74: mov    edx,0x1
    0x2cc8e79: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8e7e: mov    rbx,rax
    0x2cc8e81: lea    rdi,[rsp+0x90]
    0x2cc8e89: call   1eeb740 <Localization::String::String()@plt>
    0x2cc8e8e: test   rbx,rbx
    0x2cc8e91: je     2cc8f2b
    0x2cc8e97: mov    rax,QWORD PTR [rbx]
    0x2cc8e9a: mov    esi,0x49ec56a8
    0x2cc8e9f: mov    rdi,rbx
    0x2cc8ea2: call   QWORD PTR [rax+0x18]
    0x2cc8ea5: test   al,al
    0x2cc8ea7: je     2cc8eec
    0x2cc8ea9: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x2cc8eae: mov    rdi,rax
    0x2cc8eb1: call   1ea3530 <GameCore::Cache::Game::Instance::GetNationalParks() const@plt>
    0x2cc8eb6: mov    r15,rax
    0x2cc8eb9: lea    rdi,[rsp+0x8]
    0x2cc8ebe: mov    rsi,rbx
    0x2cc8ec1: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8ec6: lea    rdi,[rsp+0x10]
    0x2cc8ecb: lea    rdx,[rsp+0x8]
    0x2cc8ed0: mov    rsi,r15
    0x2cc8ed3: call   1e87220 <GameCore::Cache::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord) const@plt>
    0x2cc8ed8: lea    rdi,[rsp+0x90]
    0x2cc8ee0: lea    rsi,[rsp+0x10]
    0x2cc8ee5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2cc8eea: jmp    2cc8f21
    0x2cc8eec: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x2cc8ef1: mov    r15,rax
    0x2cc8ef4: mov    rdi,rsp
    0x2cc8ef7: mov    rsi,rbx
    0x2cc8efa: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc8eff: lea    rdi,[rsp+0x10]
    0x2cc8f04: mov    rdx,rsp
    0x2cc8f07: mov    rsi,r15
    0x2cc8f0a: call   1ea1b60 <GameCore::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord) const@plt>
    0x2cc8f0f: lea    rdi,[rsp+0x90]
    0x2cc8f17: lea    rsi,[rsp+0x10]
    0x2cc8f1c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2cc8f21: lea    rdi,[rsp+0x10]
    0x2cc8f26: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f2b: lea    rdi,[rsp+0x90]
    0x2cc8f33: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2cc8f38: mov    rdi,r14
    0x2cc8f3b: mov    rsi,rax
    0x2cc8f3e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc8f43: lea    rdi,[rsp+0x90]
    0x2cc8f4b: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f50: mov    eax,0x1
    0x2cc8f55: add    rsp,0x110
    0x2cc8f5c: pop    rbx
    0x2cc8f5d: pop    r14
    0x2cc8f5f: pop    r15
    0x2cc8f61: ret
    0x2cc8f62: jmp    2cc8f64
    0x2cc8f64: mov    rbx,rax
    0x2cc8f67: lea    rdi,[rsp+0x10]
    0x2cc8f6c: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f71: jmp    2cc8f7a
    0x2cc8f73: jmp    2cc8f77
    0x2cc8f75: jmp    2cc8f77
    0x2cc8f77: mov    rbx,rax
    0x2cc8f7a: lea    rdi,[rsp+0x90]
    0x2cc8f82: call   1e2f960 <Localization::String::~String()@plt>
    0x2cc8f87: mov    rdi,rbx
    0x2cc8f8a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cc8e60";
}
// XP2 pending 0x2cc8720
int32 GameCore::Lua::IMapPlot::lCanHaveDistrict(lua_State * L) {
    /* XP2 assembly
    0x2cc8720: push   rbp
    0x2cc8721: push   r15
    0x2cc8723: push   r14
    0x2cc8725: push   r13
    0x2cc8727: push   r12
    0x2cc8729: push   rbx
    0x2cc872a: push   rax
    0x2cc872b: mov    rbx,rdi
    0x2cc872e: mov    esi,0x1
    0x2cc8733: mov    edx,0x1
    0x2cc8738: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc873d: mov    r14,rax
    0x2cc8740: test   r14,r14
    0x2cc8743: je     2cc8794
    0x2cc8745: mov    esi,0x2
    0x2cc874a: mov    rdi,rbx
    0x2cc874d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8752: mov    r15d,eax
    0x2cc8755: mov    esi,0x3
    0x2cc875a: mov    rdi,rbx
    0x2cc875d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8762: mov    r12d,eax
    0x2cc8765: mov    esi,0x4
    0x2cc876a: mov    rdi,rbx
    0x2cc876d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8772: mov    r13d,eax
    0x2cc8775: call   1f6cf70 <GameCore::Rules::Cities::Get()@plt>
    0x2cc877a: mov    rbp,QWORD PTR [rax]
    0x2cc877d: mov    rdi,rax
    0x2cc8780: mov    rsi,r14
    0x2cc8783: mov    edx,r15d
    0x2cc8786: mov    ecx,r12d
    0x2cc8789: mov    r8d,r13d
    0x2cc878c: call   QWORD PTR [rbp+0x60]
    0x2cc878f: movzx  esi,al
    0x2cc8792: jmp    2cc8796
    0x2cc8794: xor    esi,esi
    0x2cc8796: mov    rdi,rbx
    0x2cc8799: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc879e: mov    eax,0x1
    0x2cc87a3: add    rsp,0x8
    0x2cc87a7: pop    rbx
    0x2cc87a8: pop    r12
    0x2cc87aa: pop    r13
    0x2cc87ac: pop    r14
    0x2cc87ae: pop    r15
    0x2cc87b0: pop    rbp
    0x2cc87b1: ret
    */
    throw "TODO: reconstruct 0x2cc8720";
}
// XP2 pending 0x2cc87c0
int32 GameCore::Lua::IMapPlot::lCanHaveWonder(lua_State * L) {
    /* XP2 assembly
    0x2cc87c0: push   rbp
    0x2cc87c1: push   r15
    0x2cc87c3: push   r14
    0x2cc87c5: push   r13
    0x2cc87c7: push   r12
    0x2cc87c9: push   rbx
    0x2cc87ca: push   rax
    0x2cc87cb: mov    rbx,rdi
    0x2cc87ce: mov    esi,0x1
    0x2cc87d3: mov    edx,0x1
    0x2cc87d8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc87dd: mov    r14,rax
    0x2cc87e0: test   r14,r14
    0x2cc87e3: je     2cc8834
    0x2cc87e5: mov    esi,0x2
    0x2cc87ea: mov    rdi,rbx
    0x2cc87ed: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc87f2: mov    r15d,eax
    0x2cc87f5: mov    esi,0x3
    0x2cc87fa: mov    rdi,rbx
    0x2cc87fd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8802: mov    r12d,eax
    0x2cc8805: mov    esi,0x4
    0x2cc880a: mov    rdi,rbx
    0x2cc880d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc8812: mov    r13d,eax
    0x2cc8815: call   1f6cf70 <GameCore::Rules::Cities::Get()@plt>
    0x2cc881a: mov    rbp,QWORD PTR [rax]
    0x2cc881d: mov    rdi,rax
    0x2cc8820: mov    rsi,r14
    0x2cc8823: mov    edx,r15d
    0x2cc8826: mov    ecx,r12d
    0x2cc8829: mov    r8d,r13d
    0x2cc882c: call   QWORD PTR [rbp+0x68]
    0x2cc882f: movzx  esi,al
    0x2cc8832: jmp    2cc8836
    0x2cc8834: xor    esi,esi
    0x2cc8836: mov    rdi,rbx
    0x2cc8839: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc883e: mov    eax,0x1
    0x2cc8843: add    rsp,0x8
    0x2cc8847: pop    rbx
    0x2cc8848: pop    r12
    0x2cc884a: pop    r13
    0x2cc884c: pop    r14
    0x2cc884e: pop    r15
    0x2cc8850: pop    rbp
    0x2cc8851: ret
    */
    throw "TODO: reconstruct 0x2cc87c0";
}
// XP2 pending 0x2cc8f90
int32 GameCore::Lua::IMapPlot::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cc8f90: push   rbx
    0x2cc8f91: mov    rbx,rdi
    0x2cc8f94: mov    esi,0x1
    0x2cc8f99: mov    edx,0x1
    0x2cc8f9e: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8fa3: mov    rcx,QWORD PTR [rax]
    0x2cc8fa6: mov    rdi,rax
    0x2cc8fa9: call   QWORD PTR [rcx+0x50]
    0x2cc8fac: mov    esi,0x2
    0x2cc8fb1: mov    rdi,rbx
    0x2cc8fb4: mov    rdx,rax
    0x2cc8fb7: pop    rbx
    0x2cc8fb8: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    throw "TODO: reconstruct 0x2cc8f90";
}
// XP2 pending 0x2cc8fd0
int32 GameCore::Lua::IMapPlot::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2cc8fd0: push   r15
    0x2cc8fd2: push   r14
    0x2cc8fd4: push   r12
    0x2cc8fd6: push   rbx
    0x2cc8fd7: sub    rsp,0x28
    0x2cc8fdb: mov    rbx,rdi
    0x2cc8fde: mov    esi,0x1
    0x2cc8fe3: mov    edx,0x1
    0x2cc8fe8: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc8fed: mov    r15,rax
    0x2cc8ff0: mov    rax,QWORD PTR [r15]
    0x2cc8ff3: mov    rdi,r15
    0x2cc8ff6: call   QWORD PTR [rax+0x60]
    0x2cc8ff9: lea    rcx,[rsp+0xc]
    0x2cc8ffe: mov    esi,0x2
    0x2cc9003: mov    rdi,rbx
    0x2cc9006: mov    rdx,rax
    0x2cc9009: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2cc900e: mov    r14d,eax
    0x2cc9011: lea    eax,[r14-0x3]
    0x2cc9015: cmp    eax,0x1
    0x2cc9018: ja     2cc9080
    0x2cc901a: lea    rdi,[rsp+0x10]
    0x2cc901f: mov    esi,0x6195d70f
    0x2cc9024: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2cc9029: lea    rbx,[rsp+0x20]
    0x2cc902e: mov    rdi,rbx
    0x2cc9031: mov    rsi,r15
    0x2cc9034: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc9039: mov    edx,DWORD PTR [rsp+0xc]
    0x2cc903d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2cc9042: mov    rsi,rbx
    0x2cc9045: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2cc904a: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2cc904f: mov    rdi,rax
    0x2cc9052: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2cc9057: lea    rbx,[rax+0x1140]
    0x2cc905e: lea    r12,[rsp+0x18]
    0x2cc9063: mov    rdi,r12
    0x2cc9066: mov    rsi,r15
    0x2cc9069: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2cc906e: mov    edx,DWORD PTR [rsp+0xc]
    0x2cc9072: mov    rdi,rbx
    0x2cc9075: mov    rsi,r12
    0x2cc9078: mov    ecx,r14d
    0x2cc907b: call   1f99cc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::PlotCoord, unsigned int, int)@plt>
    0x2cc9080: xor    eax,eax
    0x2cc9082: add    rsp,0x28
    0x2cc9086: pop    rbx
    0x2cc9087: pop    r12
    0x2cc9089: pop    r14
    0x2cc908b: pop    r15
    0x2cc908d: ret
    */
    throw "TODO: reconstruct 0x2cc8fd0";
}
#endif // XP2 scaffold
