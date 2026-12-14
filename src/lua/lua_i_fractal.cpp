
#if 0 // XP2 scaffold
// GameCore::Lua::IFractal
// XP2 pending 0x2cb1cd0
void GameCore::Lua::IFractal::Register(lua_State * L) {
    /* XP2 assembly
    0x2cb1cd0: mov    rsi,QWORD PTR [rip+0xe6dd31]        # 3b1fa08 <GameCore::Lua::IFractal::pRegister(lua_State*)+0xe6dd28>
    0x2cb1cd7: xor    edx,edx
    0x2cb1cd9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cb1cd0";
}
// XP2 pending 0x2cb1ce0
int GameCore::Lua::IFractal::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cb1ce0: push   rbx
    0x2cb1ce1: mov    rbx,rdi
    0x2cb1ce4: lea    rsi,[rip+0x2cd089]        # 2f7ed74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x54>
    0x2cb1ceb: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb1cf0: mov    esi,0xffffffff
    0x2cb1cf5: mov    rdi,rbx
    0x2cb1cf8: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb1cfd: test   eax,eax
    0x2cb1cff: je     2cb1d39
    0x2cb1d01: mov    esi,0x1
    0x2cb1d06: mov    rdi,rbx
    0x2cb1d09: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb1d0e: xor    esi,esi
    0x2cb1d10: mov    edx,0x3
    0x2cb1d15: mov    rdi,rbx
    0x2cb1d18: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb1d1d: mov    esi,0xffffffff
    0x2cb1d22: mov    rdi,rbx
    0x2cb1d25: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb1d2a: lea    rsi,[rip+0x2cd043]        # 2f7ed74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x54>
    0x2cb1d31: mov    rdi,rbx
    0x2cb1d34: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb1d39: mov    rsi,QWORD PTR [rip+0xe59068]        # 3b0ada8 <GameCore::Lua::IFractal::lCreate(lua_State*)+0xe59008>
    0x2cb1d40: lea    rcx,[rip+0x2cd035]        # 2f7ed7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5c>
    0x2cb1d47: xor    edx,edx
    0x2cb1d49: xor    r8d,r8d
    0x2cb1d4c: mov    rdi,rbx
    0x2cb1d4f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb1d54: lea    rdx,[rip+0x2cd022]        # 2f7ed7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5d>
    0x2cb1d5b: mov    esi,0xfffffffe
    0x2cb1d60: mov    rdi,rbx
    0x2cb1d63: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb1d68: mov    rsi,QWORD PTR [rip+0xe5d009]        # 3b0ed78 <GameCore::Lua::IFractal::lCreateRifts(lua_State*)+0xe5ced8>
    0x2cb1d6f: lea    rcx,[rip+0x2cd00e]        # 2f7ed84 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x64>
    0x2cb1d76: xor    edx,edx
    0x2cb1d78: xor    r8d,r8d
    0x2cb1d7b: mov    rdi,rbx
    0x2cb1d7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb1d83: lea    rdx,[rip+0x2ccffb]        # 2f7ed85 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x65>
    0x2cb1d8a: mov    esi,0xfffffffe
    0x2cb1d8f: mov    rdi,rbx
    0x2cb1d92: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb1d97: xor    eax,eax
    0x2cb1d99: pop    rbx
    0x2cb1d9a: ret
    */
    throw "TODO: reconstruct 0x2cb1ce0";
}
// XP2 pending 0x2cb1da0
int32 GameCore::Lua::IFractal::lCreate(lua_State * L) {
    /* XP2 assembly
    0x2cb1da0: push   rbp
    0x2cb1da1: push   r15
    0x2cb1da3: push   r14
    0x2cb1da5: push   r13
    0x2cb1da7: push   r12
    0x2cb1da9: push   rbx
    0x2cb1daa: sub    rsp,0x18
    0x2cb1dae: mov    rbx,rdi
    0x2cb1db1: call   1ee3460 <GameCore::Lua::IFractal::CreateFractal(lua_State*)@plt>
    0x2cb1db6: mov    QWORD PTR [rsp+0x10],rax
    0x2cb1dbb: mov    esi,0x1
    0x2cb1dc0: mov    rdi,rbx
    0x2cb1dc3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1dc8: mov    DWORD PTR [rsp+0xc],eax
    0x2cb1dcc: mov    esi,0x2
    0x2cb1dd1: mov    rdi,rbx
    0x2cb1dd4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1dd9: mov    DWORD PTR [rsp+0x8],eax
    0x2cb1ddd: mov    esi,0x3
    0x2cb1de2: mov    rdi,rbx
    0x2cb1de5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1dea: mov    r13d,eax
    0x2cb1ded: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cb1df2: mov    rdi,rax
    0x2cb1df5: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cb1dfa: mov    rdi,rax
    0x2cb1dfd: call   1e6d6c0 <GameCore::Map::Terrain::Builder::GetRandom()@plt>
    0x2cb1e02: mov    rbp,rax
    0x2cb1e05: mov    esi,0x4
    0x2cb1e0a: mov    rdi,rbx
    0x2cb1e0d: call   2cb2040 <GameCore::Lua::GetFractalFlags(lua_State*, int)>
    0x2cb1e12: mov    r14d,eax
    0x2cb1e15: mov    esi,0x5
    0x2cb1e1a: mov    rdi,rbx
    0x2cb1e1d: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb1e22: mov    r15d,0x7
    0x2cb1e28: test   eax,eax
    0x2cb1e2a: jne    2cb1e3c
    0x2cb1e2c: mov    esi,0x5
    0x2cb1e31: mov    rdi,rbx
    0x2cb1e34: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1e39: mov    r15d,eax
    0x2cb1e3c: mov    r12d,0x6
    0x2cb1e42: mov    esi,0x6
    0x2cb1e47: mov    rdi,rbx
    0x2cb1e4a: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb1e4f: test   eax,eax
    0x2cb1e51: jne    2cb1e63
    0x2cb1e53: mov    esi,0x6
    0x2cb1e58: mov    rdi,rbx
    0x2cb1e5b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1e60: mov    r12d,eax
    0x2cb1e63: sub    rsp,0x8
    0x2cb1e67: mov    rdi,QWORD PTR [rsp+0x18]
    0x2cb1e6c: mov    esi,DWORD PTR [rsp+0x14]
    0x2cb1e70: mov    edx,DWORD PTR [rsp+0x10]
    0x2cb1e74: mov    ecx,r13d
    0x2cb1e77: mov    r8,rbp
    0x2cb1e7a: mov    r9d,r14d
    0x2cb1e7d: push   r12
    0x2cb1e7f: push   r15
    0x2cb1e81: push   0x0
    0x2cb1e83: call   1f385a0 <GameCore::Fractal::Instance::Initialize(int, int, int, GameCore::Random&, int, GameCore::Fractal::Instance*, int, int)@plt>
    0x2cb1e88: add    rsp,0x20
    0x2cb1e8c: mov    eax,0x1
    0x2cb1e91: add    rsp,0x18
    0x2cb1e95: pop    rbx
    0x2cb1e96: pop    r12
    0x2cb1e98: pop    r13
    0x2cb1e9a: pop    r14
    0x2cb1e9c: pop    r15
    0x2cb1e9e: pop    rbp
    0x2cb1e9f: ret
    */
    throw "TODO: reconstruct 0x2cb1da0";
}
// XP2 pending 0x2cb1ea0
int32 GameCore::Lua::IFractal::lCreateRifts(lua_State * L) {
    /* XP2 assembly
    0x2cb1ea0: push   rbp
    0x2cb1ea1: push   r15
    0x2cb1ea3: push   r14
    0x2cb1ea5: push   r13
    0x2cb1ea7: push   r12
    0x2cb1ea9: push   rbx
    0x2cb1eaa: sub    rsp,0x18
    0x2cb1eae: mov    rbx,rdi
    0x2cb1eb1: call   1ee3460 <GameCore::Lua::IFractal::CreateFractal(lua_State*)@plt>
    0x2cb1eb6: mov    QWORD PTR [rsp+0x10],rax
    0x2cb1ebb: mov    esi,0x1
    0x2cb1ec0: mov    rdi,rbx
    0x2cb1ec3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1ec8: mov    DWORD PTR [rsp+0xc],eax
    0x2cb1ecc: mov    esi,0x2
    0x2cb1ed1: mov    rdi,rbx
    0x2cb1ed4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1ed9: mov    DWORD PTR [rsp+0x8],eax
    0x2cb1edd: mov    esi,0x3
    0x2cb1ee2: mov    rdi,rbx
    0x2cb1ee5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1eea: mov    r13d,eax
    0x2cb1eed: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cb1ef2: mov    rdi,rax
    0x2cb1ef5: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cb1efa: mov    rdi,rax
    0x2cb1efd: call   1e6d6c0 <GameCore::Map::Terrain::Builder::GetRandom()@plt>
    0x2cb1f02: mov    rbp,rax
    0x2cb1f05: mov    esi,0x4
    0x2cb1f0a: mov    rdi,rbx
    0x2cb1f0d: call   2cb2040 <GameCore::Lua::GetFractalFlags(lua_State*, int)>
    0x2cb1f12: mov    r14d,eax
    0x2cb1f15: mov    esi,0x5
    0x2cb1f1a: mov    rdi,rbx
    0x2cb1f1d: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb1f22: mov    r15,rax
    0x2cb1f25: mov    esi,0x6
    0x2cb1f2a: mov    edx,0x7
    0x2cb1f2f: mov    rdi,rbx
    0x2cb1f32: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cb1f37: mov    r12d,eax
    0x2cb1f3a: mov    esi,0x7
    0x2cb1f3f: mov    edx,0x6
    0x2cb1f44: mov    rdi,rbx
    0x2cb1f47: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cb1f4c: sub    rsp,0x8
    0x2cb1f50: mov    rdi,QWORD PTR [rsp+0x18]
    0x2cb1f55: mov    esi,DWORD PTR [rsp+0x14]
    0x2cb1f59: mov    edx,DWORD PTR [rsp+0x10]
    0x2cb1f5d: mov    ecx,r13d
    0x2cb1f60: mov    r8,rbp
    0x2cb1f63: mov    r9d,r14d
    0x2cb1f66: push   rax
    0x2cb1f67: push   r12
    0x2cb1f69: push   r15
    0x2cb1f6b: call   1f385a0 <GameCore::Fractal::Instance::Initialize(int, int, int, GameCore::Random&, int, GameCore::Fractal::Instance*, int, int)@plt>
    0x2cb1f70: add    rsp,0x20
    0x2cb1f74: mov    eax,0x1
    0x2cb1f79: add    rsp,0x18
    0x2cb1f7d: pop    rbx
    0x2cb1f7e: pop    r12
    0x2cb1f80: pop    r13
    0x2cb1f82: pop    r14
    0x2cb1f84: pop    r15
    0x2cb1f86: pop    rbp
    0x2cb1f87: ret
    */
    throw "TODO: reconstruct 0x2cb1ea0";
}
// XP2 pending 0x2cb1f90
int32 GameCore::Lua::IFractal::lBuildRidges(lua_State * L) {
    /* XP2 assembly
    0x2cb1f90: push   rbp
    0x2cb1f91: push   r15
    0x2cb1f93: push   r14
    0x2cb1f95: push   r13
    0x2cb1f97: push   r12
    0x2cb1f99: push   rbx
    0x2cb1f9a: push   rax
    0x2cb1f9b: mov    rbx,rdi
    0x2cb1f9e: mov    esi,0x1
    0x2cb1fa3: mov    edx,0x7
    0x2cb1fa8: call   1f76280 <luaL_checktype(lua_State*, int, int)@plt>
    0x2cb1fad: mov    esi,0x1
    0x2cb1fb2: mov    rdi,rbx
    0x2cb1fb5: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb1fba: mov    r14,rax
    0x2cb1fbd: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cb1fc2: mov    rdi,rax
    0x2cb1fc5: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cb1fca: mov    rdi,rax
    0x2cb1fcd: call   1e6d6c0 <GameCore::Map::Terrain::Builder::GetRandom()@plt>
    0x2cb1fd2: mov    r15,rax
    0x2cb1fd5: mov    esi,0x2
    0x2cb1fda: mov    rdi,rbx
    0x2cb1fdd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1fe2: mov    r12d,eax
    0x2cb1fe5: mov    esi,0x3
    0x2cb1fea: mov    rdi,rbx
    0x2cb1fed: call   2cb2040 <GameCore::Lua::GetFractalFlags(lua_State*, int)>
    0x2cb1ff2: mov    r13d,eax
    0x2cb1ff5: mov    esi,0x4
    0x2cb1ffa: mov    rdi,rbx
    0x2cb1ffd: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2002: mov    ebp,eax
    0x2cb2004: mov    esi,0x5
    0x2cb2009: mov    rdi,rbx
    0x2cb200c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2011: mov    rdi,r14
    0x2cb2014: mov    rsi,r15
    0x2cb2017: mov    edx,r12d
    0x2cb201a: mov    ecx,r13d
    0x2cb201d: mov    r8d,ebp
    0x2cb2020: mov    r9d,eax
    0x2cb2023: call   1eff880 <GameCore::Fractal::Instance::RidgeBuilder(GameCore::Random&, int, int, int, int)@plt>
    0x2cb2028: xor    eax,eax
    0x2cb202a: add    rsp,0x8
    0x2cb202e: pop    rbx
    0x2cb202f: pop    r12
    0x2cb2031: pop    r13
    0x2cb2033: pop    r14
    0x2cb2035: pop    r15
    0x2cb2037: pop    rbp
    0x2cb2038: ret
    */
    throw "TODO: reconstruct 0x2cb1f90";
}
// XP2 pending 0x2cb22e0
int32 GameCore::Lua::IFractal::lDestroy(lua_State * L) {
    /* XP2 assembly
    0x2cb22e0: push   rbx
    0x2cb22e1: mov    rbx,rdi
    0x2cb22e4: mov    esi,0x1
    0x2cb22e9: mov    edx,0x7
    0x2cb22ee: call   1f76280 <luaL_checktype(lua_State*, int, int)@plt>
    0x2cb22f3: mov    esi,0x1
    0x2cb22f8: mov    rdi,rbx
    0x2cb22fb: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb2300: mov    rdi,rax
    0x2cb2303: call   1ec76b0 <GameCore::Fractal::Instance::~Instance()@plt>
    0x2cb2308: xor    eax,eax
    0x2cb230a: pop    rbx
    0x2cb230b: ret
    */
    throw "TODO: reconstruct 0x2cb22e0";
}
// XP2 pending 0x2cb2240
int32 GameCore::Lua::IFractal::lGetHeight(lua_State * L) {
    /* XP2 assembly
    0x2cb2240: push   rbp
    0x2cb2241: push   r14
    0x2cb2243: push   rbx
    0x2cb2244: mov    rbx,rdi
    0x2cb2247: mov    esi,0x1
    0x2cb224c: mov    edx,0x7
    0x2cb2251: call   1f76280 <luaL_checktype(lua_State*, int, int)@plt>
    0x2cb2256: mov    esi,0x1
    0x2cb225b: mov    rdi,rbx
    0x2cb225e: call   1f13490 <lua_touserdata(lua_State*, int)@plt>
    0x2cb2263: mov    r14,rax
    0x2cb2266: mov    rdi,rbx
    0x2cb2269: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb226e: cmp    eax,0x3
    0x2cb2271: je     2cb2291
    0x2cb2273: cmp    eax,0x2
    0x2cb2276: jne    2cb22c5
    0x2cb2278: mov    esi,0x2
    0x2cb227d: mov    rdi,rbx
    0x2cb2280: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb2285: mov    rdi,r14
    0x2cb2288: mov    esi,eax
    0x2cb228a: call   1e93e80 <GameCore::Fractal::Instance::GetHeightFromPercent(int)@plt>
    0x2cb228f: jmp    2cb22b9
    0x2cb2291: mov    esi,0x2
    0x2cb2296: mov    rdi,rbx
    0x2cb2299: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb229e: mov    ebp,eax
    0x2cb22a0: mov    esi,0x3
    0x2cb22a5: mov    rdi,rbx
    0x2cb22a8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb22ad: mov    rdi,r14
    0x2cb22b0: mov    esi,ebp
    0x2cb22b2: mov    edx,eax
    0x2cb22b4: call   1e6d5d0 <GameCore::Fractal::Instance::GetHeight(int, int)@plt>
    0x2cb22b9: mov    rdi,rbx
    0x2cb22bc: mov    esi,eax
    0x2cb22be: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb22c3: jmp    2cb22d6
    0x2cb22c5: lea    rsi,[rip+0x2ccaeb]        # 2f7edb7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x97>
    0x2cb22cc: xor    eax,eax
    0x2cb22ce: mov    rdi,rbx
    0x2cb22d1: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb22d6: mov    eax,0x1
    0x2cb22db: pop    rbx
    0x2cb22dc: pop    r14
    0x2cb22de: pop    rbp
    0x2cb22df: ret
    */
    throw "TODO: reconstruct 0x2cb2240";
}
// XP2 pending 0x2cb2130
GameCore::Fractal::Instance * GameCore::Lua::IFractal::CreateFractal(lua_State * L) {
    /* XP2 assembly
    0x2cb2130: push   r14
    0x2cb2132: push   rbx
    0x2cb2133: push   rax
    0x2cb2134: mov    rbx,rdi
    0x2cb2137: mov    esi,0x40024
    0x2cb213c: call   1eea270 <lua_newuserdata(lua_State*, unsigned long)@plt>
    0x2cb2141: mov    r14,rax
    0x2cb2144: mov    rdi,r14
    0x2cb2147: call   1e12780 <GameCore::Fractal::Instance::Instance()@plt>
    0x2cb214c: xor    esi,esi
    0x2cb214e: xor    edx,edx
    0x2cb2150: mov    rdi,rbx
    0x2cb2153: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb2158: xor    esi,esi
    0x2cb215a: xor    edx,edx
    0x2cb215c: mov    rdi,rbx
    0x2cb215f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb2164: mov    esi,0xfffffffd
    0x2cb2169: mov    rdi,rbx
    0x2cb216c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb2171: mov    rsi,QWORD PTR [rip+0xe66708]        # 3b18880 <GameCore::Lua::IFractal::lGetHeight(lua_State*)+0xe66640>
    0x2cb2178: lea    rcx,[rip+0x2ccc12]        # 2f7ed91 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x71>
    0x2cb217f: mov    edx,0x1
    0x2cb2184: xor    r8d,r8d
    0x2cb2187: mov    rdi,rbx
    0x2cb218a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb218f: lea    rdx,[rip+0x2ccbfc]        # 2f7ed92 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x72>
    0x2cb2196: mov    esi,0xfffffffe
    0x2cb219b: mov    rdi,rbx
    0x2cb219e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb21a3: mov    esi,0xfffffffd
    0x2cb21a8: mov    rdi,rbx
    0x2cb21ab: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb21b0: mov    rsi,QWORD PTR [rip+0xe6c229]        # 3b1e3e0 <GameCore::Lua::IFractal::lBuildRidges(lua_State*)+0xe6c450>
    0x2cb21b7: lea    rcx,[rip+0x2ccbde]        # 2f7ed9c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x7c>
    0x2cb21be: mov    edx,0x1
    0x2cb21c3: xor    r8d,r8d
    0x2cb21c6: mov    rdi,rbx
    0x2cb21c9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb21ce: lea    rdx,[rip+0x2ccbc8]        # 2f7ed9d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x7d>
    0x2cb21d5: mov    esi,0xfffffffe
    0x2cb21da: mov    rdi,rbx
    0x2cb21dd: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb21e2: lea    rdx,[rip+0x2578bd]        # 2f09aa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x246>
    0x2cb21e9: mov    esi,0xfffffffe
    0x2cb21ee: mov    rdi,rbx
    0x2cb21f1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb21f6: mov    rsi,QWORD PTR [rip+0xe5c31b]        # 3b0e518 <GameCore::Lua::IFractal::lDestroy(lua_State*)+0xe5c238>
    0x2cb21fd: lea    rcx,[rip+0x2ccba5]        # 2f7eda9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x89>
    0x2cb2204: xor    edx,edx
    0x2cb2206: xor    r8d,r8d
    0x2cb2209: mov    rdi,rbx
    0x2cb220c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb2211: lea    rdx,[rip+0x2ccb9a]        # 2f7edb2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x92>
    0x2cb2218: mov    esi,0xfffffffe
    0x2cb221d: mov    rdi,rbx
    0x2cb2220: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb2225: mov    esi,0xfffffffe
    0x2cb222a: mov    rdi,rbx
    0x2cb222d: call   1f382d0 <lua_setmetatable(lua_State*, int)@plt>
    0x2cb2232: mov    rax,r14
    0x2cb2235: add    rsp,0x8
    0x2cb2239: pop    rbx
    0x2cb223a: pop    r14
    0x2cb223c: ret
    */
    throw "TODO: reconstruct 0x2cb2130";
}
#endif // XP2 scaffold
