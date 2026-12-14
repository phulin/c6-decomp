
#if 0 // XP2 scaffold
// GameCore::Lua::IMapStartPositioner
// XP2 pending 0x2ce93e0
const char * GameCore::Lua::IMapStartPositioner::GetInstanceName() {
    /* XP2 assembly
    0x2ce93e0: lea    rax,[rip+0x299bba]        # 2f82fa1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6a1>
    0x2ce93e7: ret
    */
    throw "TODO: reconstruct 0x2ce93e0";
}
// XP2 pending 0x2ccca40
GameCore::Map::StartPositioner * GameCore::Lua::IMapStartPositioner::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccca40: push   rax
    0x2ccca41: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccca46: mov    rdi,rax
    0x2ccca49: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccca4e: pop    rcx
    0x2ccca4f: ret
    */
    throw "TODO: reconstruct 0x2ccca40";
}
// XP2 pending 0x2ccca50
void GameCore::Lua::IMapStartPositioner::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2ccca50: push   rbx
    0x2ccca51: mov    rbx,rdi
    0x2ccca54: mov    rsi,QWORD PTR [rip+0xe5394d]        # 3b203a8 <GameCore::Lua::IMapStartPositioner::lDivideMapIntoMajorRegions(lua_State*)+0xe53838>
    0x2ccca5b: lea    rdx,[rip+0x2b47e1]        # 2f81243 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa83>
    0x2ccca62: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccca67: mov    rsi,QWORD PTR [rip+0xe4193a]        # 3b0e3a8 <GameCore::Lua::IMapStartPositioner::lDivideMapIntoMinorRegions(lua_State*)+0xe417b8>
    0x2ccca6e: lea    rdx,[rip+0x2b47e8]        # 2f8125d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa9d>
    0x2ccca75: mov    rdi,rbx
    0x2ccca78: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccca7d: mov    rsi,QWORD PTR [rip+0xe42ea4]        # 3b0f928 <GameCore::Lua::IMapStartPositioner::lMarkMajorRegionUsed(lua_State*)+0xe42d08>
    0x2ccca84: lea    rdx,[rip+0x2b47ec]        # 2f81277 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xab7>
    0x2ccca8b: mov    rdi,rbx
    0x2ccca8e: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccca93: mov    rsi,QWORD PTR [rip+0xe45916]        # 3b123b0 <GameCore::Lua::IMapStartPositioner::lGetNumMajorCivStarts(lua_State*)+0xe45760>
    0x2ccca9a: lea    rdx,[rip+0x2b47ea]        # 2f8128b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xacb>
    0x2cccaa1: mov    rdi,rbx
    0x2cccaa4: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccaa9: mov    rsi,QWORD PTR [rip+0xe4d1b0]        # 3b19c60 <GameCore::Lua::IMapStartPositioner::lGetNumMinorCivStarts(lua_State*)+0xe4cfd0>
    0x2cccab0: lea    rdx,[rip+0x2b47e9]        # 2f812a0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xae0>
    0x2cccab7: mov    rdi,rbx
    0x2cccaba: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccabf: mov    rsi,QWORD PTR [rip+0xe50a32]        # 3b1d4f8 <GameCore::Lua::IMapStartPositioner::lGetMajorCivStartInfo(lua_State*)+0xe50828>
    0x2cccac6: lea    rdx,[rip+0x2b47e8]        # 2f812b5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xaf5>
    0x2cccacd: mov    rdi,rbx
    0x2cccad0: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccad5: mov    rsi,QWORD PTR [rip+0xe3a67c]        # 3b07158 <GameCore::Lua::IMapStartPositioner::lGetMinorCivStartInfo(lua_State*)+0xe3a278>
    0x2cccadc: lea    rdx,[rip+0x2b47e7]        # 2f812ca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb0a>
    0x2cccae3: mov    rdi,rbx
    0x2cccae6: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccaeb: mov    rsi,QWORD PTR [rip+0xe445de]        # 3b110d0 <GameCore::Lua::IMapStartPositioner::lGetMajorCivStartPlots(lua_State*)+0xe43fe0>
    0x2cccaf2: lea    rdx,[rip+0x2b47e6]        # 2f812df <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb1f>
    0x2cccaf9: mov    rdi,rbx
    0x2cccafc: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccb01: mov    rsi,QWORD PTR [rip+0xe404c0]        # 3b0cfc8 <GameCore::Lua::IMapStartPositioner::lGetMinorCivStartPlots(lua_State*)+0xe3fd48>
    0x2cccb08: lea    rdx,[rip+0x2b47e6]        # 2f812f5 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb35>
    0x2cccb0f: mov    rdi,rbx
    0x2cccb12: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccb17: mov    rsi,QWORD PTR [rip+0xe39312]        # 3b05e30 <GameCore::Lua::IMapStartPositioner::lGetPlotFertility(lua_State*)+0xe38a20>
    0x2cccb1e: lea    rdx,[rip+0x2b47e6]        # 2f8130b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb4b>
    0x2cccb25: mov    rdi,rbx
    0x2cccb28: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccb2d: mov    rsi,QWORD PTR [rip+0xe5275c]        # 3b1f290 <GameCore::Lua::IMapStartPositioner::lGetTotalOceanStartCandidates(lua_State*)+0xe51e00>
    0x2cccb34: lea    rdx,[rip+0x2b47e1]        # 2f8131c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb5c>
    0x2cccb3b: mov    rdi,rbx
    0x2cccb3e: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccb43: mov    rsi,QWORD PTR [rip+0xe4fcd6]        # 3b1c820 <GameCore::Lua::IMapStartPositioner::lPlaceOceanStartCivs(lua_State*)+0xe4f340>
    0x2cccb4a: lea    rdx,[rip+0x2b47e8]        # 2f81339 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb79>
    0x2cccb51: mov    rdi,rbx
    0x2cccb54: call   1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cccb59: mov    rsi,QWORD PTR [rip+0xe40e10]        # 3b0d970 <GameCore::Lua::IMapStartPositioner::lGetOceanStartTile(lua_State*)+0xe40360>
    0x2cccb60: lea    rdx,[rip+0x2b47e6]        # 2f8134d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb8d>
    0x2cccb67: mov    rdi,rbx
    0x2cccb6a: pop    rbx
    0x2cccb6b: jmp    1e77930 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ccca50";
}
// XP2 pending 0x2cccb70
int32 GameCore::Lua::IMapStartPositioner::lDivideMapIntoMajorRegions(lua_State * L) {
    /* XP2 assembly
    0x2cccb70: push   rbp
    0x2cccb71: push   r15
    0x2cccb73: push   r14
    0x2cccb75: push   rbx
    0x2cccb76: push   rax
    0x2cccb77: mov    rbx,rdi
    0x2cccb7a: mov    esi,0x1
    0x2cccb7f: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cccb84: mov    r14d,eax
    0x2cccb87: mov    esi,0x2
    0x2cccb8c: mov    rdi,rbx
    0x2cccb8f: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cccb94: mov    r15d,eax
    0x2cccb97: mov    esi,0x3
    0x2cccb9c: mov    rdi,rbx
    0x2cccb9f: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cccba4: mov    ebp,eax
    0x2cccba6: mov    esi,0x4
    0x2cccbab: mov    rdi,rbx
    0x2cccbae: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cccbb3: mov    ebx,eax
    0x2cccbb5: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cccbba: mov    rdi,rax
    0x2cccbbd: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2cccbc2: movzx  r8d,bl
    0x2cccbc6: mov    rdi,rax
    0x2cccbc9: mov    esi,r14d
    0x2cccbcc: mov    edx,r15d
    0x2cccbcf: mov    ecx,ebp
    0x2cccbd1: call   1e44890 <GameCore::Map::StartPositioner::DivideMapIntoMajorRegions(int, unsigned int, unsigned int, bool)@plt>
    0x2cccbd6: xor    eax,eax
    0x2cccbd8: add    rsp,0x8
    0x2cccbdc: pop    rbx
    0x2cccbdd: pop    r14
    0x2cccbdf: pop    r15
    0x2cccbe1: pop    rbp
    0x2cccbe2: ret
    */
    throw "TODO: reconstruct 0x2cccb70";
}
// XP2 pending 0x2cccbf0
int32 GameCore::Lua::IMapStartPositioner::lDivideMapIntoMinorRegions(lua_State * L) {
    /* XP2 assembly
    0x2cccbf0: push   rbx
    0x2cccbf1: mov    esi,0x1
    0x2cccbf6: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cccbfb: mov    ebx,eax
    0x2cccbfd: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cccc02: mov    rdi,rax
    0x2cccc05: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2cccc0a: mov    rdi,rax
    0x2cccc0d: mov    esi,ebx
    0x2cccc0f: call   1e614e0 <GameCore::Map::StartPositioner::DivideMapIntoMinorRegions(int)@plt>
    0x2cccc14: xor    eax,eax
    0x2cccc16: pop    rbx
    0x2cccc17: ret
    */
    throw "TODO: reconstruct 0x2cccbf0";
}
// XP2 pending 0x2cccc20
int32 GameCore::Lua::IMapStartPositioner::lMarkMajorRegionUsed(lua_State * L) {
    /* XP2 assembly
    0x2cccc20: push   rbx
    0x2cccc21: mov    esi,0x1
    0x2cccc26: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cccc2b: mov    ebx,eax
    0x2cccc2d: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cccc32: mov    rdi,rax
    0x2cccc35: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2cccc3a: mov    rdi,rax
    0x2cccc3d: mov    esi,ebx
    0x2cccc3f: call   1f64180 <GameCore::Map::StartPositioner::MarkMajorRegionUsed(int)@plt>
    0x2cccc44: xor    eax,eax
    0x2cccc46: pop    rbx
    0x2cccc47: ret
    */
    throw "TODO: reconstruct 0x2cccc20";
}
// XP2 pending 0x2cccc50
int32 GameCore::Lua::IMapStartPositioner::lGetNumMajorCivStarts(lua_State * L) {
    /* XP2 assembly
    0x2cccc50: push   rbx
    0x2cccc51: mov    rbx,rdi
    0x2cccc54: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cccc59: mov    rdi,rax
    0x2cccc5c: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2cccc61: mov    rdi,rax
    0x2cccc64: call   1f15450 <GameCore::Map::StartPositioner::GetMajorStartRegions()@plt>
    0x2cccc69: mov    rdi,rax
    0x2cccc6c: call   1f2e2d0 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::size() const@plt>
    0x2cccc71: mov    rdi,rbx
    0x2cccc74: mov    esi,eax
    0x2cccc76: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccc7b: mov    eax,0x1
    0x2cccc80: pop    rbx
    0x2cccc81: ret
    */
    throw "TODO: reconstruct 0x2cccc50";
}
// XP2 pending 0x2cccc90
int32 GameCore::Lua::IMapStartPositioner::lGetNumMinorCivStarts(lua_State * L) {
    /* XP2 assembly
    0x2cccc90: push   rbx
    0x2cccc91: mov    rbx,rdi
    0x2cccc94: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cccc99: mov    rdi,rax
    0x2cccc9c: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2cccca1: mov    rdi,rax
    0x2cccca4: call   1e2a5e0 <GameCore::Map::StartPositioner::GetMinorStartRegions()@plt>
    0x2cccca9: mov    rdi,rax
    0x2ccccac: call   1f2e2d0 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::size() const@plt>
    0x2ccccb1: mov    rdi,rbx
    0x2ccccb4: mov    esi,eax
    0x2ccccb6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccccbb: mov    eax,0x1
    0x2ccccc0: pop    rbx
    0x2ccccc1: ret
    */
    throw "TODO: reconstruct 0x2cccc90";
}
// XP2 pending 0x2ccccd0
int32 GameCore::Lua::IMapStartPositioner::lGetMajorCivStartInfo(lua_State * L) {
    /* XP2 assembly
    0x2ccccd0: push   rbp
    0x2ccccd1: push   r15
    0x2ccccd3: push   r14
    0x2ccccd5: push   r13
    0x2ccccd7: push   r12
    0x2ccccd9: push   rbx
    0x2ccccda: sub    rsp,0x18
    0x2ccccde: mov    rbx,rdi
    0x2cccce1: mov    esi,0x1
    0x2cccce6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cccceb: mov    r14d,eax
    0x2ccccee: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccccf3: mov    rdi,rax
    0x2ccccf6: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccccfb: mov    rdi,rax
    0x2ccccfe: call   1f15450 <GameCore::Map::StartPositioner::GetMajorStartRegions()@plt>
    0x2cccd03: mov    rbp,rax
    0x2cccd06: mov    rdi,rbp
    0x2cccd09: call   1f2e2d0 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::size() const@plt>
    0x2cccd0e: mov    ecx,eax
    0x2cccd10: xor    eax,eax
    0x2cccd12: cmp    r14d,ecx
    0x2cccd15: jge    2ccced0
    0x2cccd1b: mov    rdi,rbp
    0x2cccd1e: mov    esi,r14d
    0x2cccd21: call   1e37a90 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cccd26: mov    rbp,rax
    0x2cccd29: mov    rdi,rbp
    0x2cccd2c: call   1e31e40 <GameCore::Map::StartRegion::Instance::GetBoundaries() const@plt>
    0x2cccd31: mov    r14d,DWORD PTR [rax]
    0x2cccd34: mov    QWORD PTR [rsp+0x10],r14
    0x2cccd39: mov    r13d,DWORD PTR [rax+0x4]
    0x2cccd3d: mov    r15d,DWORD PTR [rax+0x8]
    0x2cccd41: mov    r12d,DWORD PTR [rax+0xc]
    0x2cccd45: mov    rdi,rbp
    0x2cccd48: call   1f2c7a0 <GameCore::Map::StartRegion::Instance::GetContinentType() const@plt>
    0x2cccd4d: mov    DWORD PTR [rsp+0x4],eax
    0x2cccd51: mov    rdi,rbp
    0x2cccd54: call   1ed1bc0 <GameCore::Map::StartRegion::Instance::GetLandmassID() const@plt>
    0x2cccd59: mov    DWORD PTR [rsp+0x8],eax
    0x2cccd5d: mov    rdi,rbp
    0x2cccd60: call   1faf010 <GameCore::Map::StartRegion::Instance::GetFertility() const@plt>
    0x2cccd65: mov    DWORD PTR [rsp+0xc],eax
    0x2cccd69: lea    eax,[r14+0x1]
    0x2cccd6d: sub    eax,r13d
    0x2cccd70: mov    r14d,r13d
    0x2cccd73: lea    ebp,[r15+0x1]
    0x2cccd77: mov    r13,r15
    0x2cccd7a: sub    ebp,r12d
    0x2cccd7d: imul   ebp,eax
    0x2cccd80: xor    esi,esi
    0x2cccd82: mov    edx,0x3
    0x2cccd87: mov    rdi,rbx
    0x2cccd8a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cccd8f: lea    rsi,[rip+0x2b4128]        # 2f80ebe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6fe>
    0x2cccd96: mov    rdi,rbx
    0x2cccd99: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cccd9e: mov    rdi,rbx
    0x2cccda1: mov    esi,DWORD PTR [rsp+0x4]
    0x2cccda5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccdaa: mov    esi,0xfffffffd
    0x2cccdaf: mov    rdi,rbx
    0x2cccdb2: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cccdb7: lea    rsi,[rip+0x2b45a1]        # 2f8135f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb9f>
    0x2cccdbe: mov    rdi,rbx
    0x2cccdc1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cccdc6: mov    rdi,rbx
    0x2cccdc9: mov    esi,DWORD PTR [rsp+0x8]
    0x2cccdcd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccdd2: mov    esi,0xfffffffd
    0x2cccdd7: mov    rdi,rbx
    0x2cccdda: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cccddf: lea    rsi,[rip+0x269c50]        # 2f36a36 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1f6>
    0x2cccde6: mov    rdi,rbx
    0x2cccde9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cccdee: mov    rdi,rbx
    0x2cccdf1: mov    esi,DWORD PTR [rsp+0xc]
    0x2cccdf5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccdfa: mov    esi,0xfffffffd
    0x2cccdff: mov    rdi,rbx
    0x2ccce02: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccce07: lea    rsi,[rip+0x2b455c]        # 2f8136a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xbaa>
    0x2ccce0e: mov    rdi,rbx
    0x2ccce11: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccce16: mov    rdi,rbx
    0x2ccce19: mov    esi,ebp
    0x2ccce1b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccce20: mov    esi,0xfffffffd
    0x2ccce25: mov    rdi,rbx
    0x2ccce28: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccce2d: lea    rsi,[rip+0x2b3ab3]        # 2f808e7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x127>
    0x2ccce34: mov    rdi,rbx
    0x2ccce37: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccce3c: mov    rdi,rbx
    0x2ccce3f: mov    esi,r12d
    0x2ccce42: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccce47: mov    esi,0xfffffffd
    0x2ccce4c: mov    rdi,rbx
    0x2ccce4f: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccce54: lea    rsi,[rip+0x2b3a83]        # 2f808de <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x11e>
    0x2ccce5b: mov    rdi,rbx
    0x2ccce5e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccce63: mov    rdi,rbx
    0x2ccce66: mov    esi,r13d
    0x2ccce69: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccce6e: mov    esi,0xfffffffd
    0x2ccce73: mov    rdi,rbx
    0x2ccce76: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccce7b: lea    rsi,[rip+0x2b3a48]        # 2f808ca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10a>
    0x2ccce82: mov    rdi,rbx
    0x2ccce85: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccce8a: mov    rdi,rbx
    0x2ccce8d: mov    rsi,QWORD PTR [rsp+0x10]
    0x2ccce92: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccce97: mov    esi,0xfffffffd
    0x2ccce9c: mov    rdi,rbx
    0x2ccce9f: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cccea4: lea    rsi,[rip+0x2b3a29]        # 2f808d4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x114>
    0x2ccceab: mov    rdi,rbx
    0x2ccceae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccceb3: mov    rdi,rbx
    0x2ccceb6: mov    esi,r14d
    0x2ccceb9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccebe: mov    esi,0xfffffffd
    0x2cccec3: mov    rdi,rbx
    0x2cccec6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cccecb: mov    eax,0x1
    0x2ccced0: add    rsp,0x18
    0x2ccced4: pop    rbx
    0x2ccced5: pop    r12
    0x2ccced7: pop    r13
    0x2ccced9: pop    r14
    0x2cccedb: pop    r15
    0x2cccedd: pop    rbp
    0x2cccede: ret
    */
    throw "TODO: reconstruct 0x2ccccd0";
}
// XP2 pending 0x2cccee0
int32 GameCore::Lua::IMapStartPositioner::lGetMinorCivStartInfo(lua_State * L) {
    /* XP2 assembly
    0x2cccee0: push   rbp
    0x2cccee1: push   r15
    0x2cccee3: push   r14
    0x2cccee5: push   r13
    0x2cccee7: push   r12
    0x2cccee9: push   rbx
    0x2ccceea: sub    rsp,0x18
    0x2ccceee: mov    rbx,rdi
    0x2cccef1: mov    esi,0x1
    0x2cccef6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cccefb: mov    r14d,eax
    0x2cccefe: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cccf03: mov    rdi,rax
    0x2cccf06: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2cccf0b: mov    rdi,rax
    0x2cccf0e: call   1e2a5e0 <GameCore::Map::StartPositioner::GetMinorStartRegions()@plt>
    0x2cccf13: mov    rbp,rax
    0x2cccf16: mov    rdi,rbp
    0x2cccf19: call   1f2e2d0 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::size() const@plt>
    0x2cccf1e: mov    ecx,eax
    0x2cccf20: xor    eax,eax
    0x2cccf22: cmp    r14d,ecx
    0x2cccf25: jge    2ccd0e0
    0x2cccf2b: mov    rdi,rbp
    0x2cccf2e: mov    esi,r14d
    0x2cccf31: call   1e37a90 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cccf36: mov    rbp,rax
    0x2cccf39: mov    rdi,rbp
    0x2cccf3c: call   1e31e40 <GameCore::Map::StartRegion::Instance::GetBoundaries() const@plt>
    0x2cccf41: mov    r14d,DWORD PTR [rax]
    0x2cccf44: mov    QWORD PTR [rsp+0x10],r14
    0x2cccf49: mov    r13d,DWORD PTR [rax+0x4]
    0x2cccf4d: mov    r15d,DWORD PTR [rax+0x8]
    0x2cccf51: mov    r12d,DWORD PTR [rax+0xc]
    0x2cccf55: mov    rdi,rbp
    0x2cccf58: call   1f2c7a0 <GameCore::Map::StartRegion::Instance::GetContinentType() const@plt>
    0x2cccf5d: mov    DWORD PTR [rsp+0x4],eax
    0x2cccf61: mov    rdi,rbp
    0x2cccf64: call   1ed1bc0 <GameCore::Map::StartRegion::Instance::GetLandmassID() const@plt>
    0x2cccf69: mov    DWORD PTR [rsp+0x8],eax
    0x2cccf6d: mov    rdi,rbp
    0x2cccf70: call   1faf010 <GameCore::Map::StartRegion::Instance::GetFertility() const@plt>
    0x2cccf75: mov    DWORD PTR [rsp+0xc],eax
    0x2cccf79: lea    eax,[r14+0x1]
    0x2cccf7d: sub    eax,r13d
    0x2cccf80: mov    r14d,r13d
    0x2cccf83: lea    ebp,[r15+0x1]
    0x2cccf87: mov    r13,r15
    0x2cccf8a: sub    ebp,r12d
    0x2cccf8d: imul   ebp,eax
    0x2cccf90: xor    esi,esi
    0x2cccf92: mov    edx,0x3
    0x2cccf97: mov    rdi,rbx
    0x2cccf9a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cccf9f: lea    rsi,[rip+0x2b3f18]        # 2f80ebe <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6fe>
    0x2cccfa6: mov    rdi,rbx
    0x2cccfa9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cccfae: mov    rdi,rbx
    0x2cccfb1: mov    esi,DWORD PTR [rsp+0x4]
    0x2cccfb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccfba: mov    esi,0xfffffffd
    0x2cccfbf: mov    rdi,rbx
    0x2cccfc2: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cccfc7: lea    rsi,[rip+0x2b4391]        # 2f8135f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb9f>
    0x2cccfce: mov    rdi,rbx
    0x2cccfd1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cccfd6: mov    rdi,rbx
    0x2cccfd9: mov    esi,DWORD PTR [rsp+0x8]
    0x2cccfdd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cccfe2: mov    esi,0xfffffffd
    0x2cccfe7: mov    rdi,rbx
    0x2cccfea: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cccfef: lea    rsi,[rip+0x269a40]        # 2f36a36 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x1f6>
    0x2cccff6: mov    rdi,rbx
    0x2cccff9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cccffe: mov    rdi,rbx
    0x2ccd001: mov    esi,DWORD PTR [rsp+0xc]
    0x2ccd005: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd00a: mov    esi,0xfffffffd
    0x2ccd00f: mov    rdi,rbx
    0x2ccd012: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccd017: lea    rsi,[rip+0x2b434c]        # 2f8136a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xbaa>
    0x2ccd01e: mov    rdi,rbx
    0x2ccd021: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccd026: mov    rdi,rbx
    0x2ccd029: mov    esi,ebp
    0x2ccd02b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd030: mov    esi,0xfffffffd
    0x2ccd035: mov    rdi,rbx
    0x2ccd038: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccd03d: lea    rsi,[rip+0x2b38a3]        # 2f808e7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x127>
    0x2ccd044: mov    rdi,rbx
    0x2ccd047: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccd04c: mov    rdi,rbx
    0x2ccd04f: mov    esi,r12d
    0x2ccd052: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd057: mov    esi,0xfffffffd
    0x2ccd05c: mov    rdi,rbx
    0x2ccd05f: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccd064: lea    rsi,[rip+0x2b3873]        # 2f808de <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x11e>
    0x2ccd06b: mov    rdi,rbx
    0x2ccd06e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccd073: mov    rdi,rbx
    0x2ccd076: mov    esi,r13d
    0x2ccd079: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd07e: mov    esi,0xfffffffd
    0x2ccd083: mov    rdi,rbx
    0x2ccd086: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccd08b: lea    rsi,[rip+0x2b3838]        # 2f808ca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10a>
    0x2ccd092: mov    rdi,rbx
    0x2ccd095: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccd09a: mov    rdi,rbx
    0x2ccd09d: mov    rsi,QWORD PTR [rsp+0x10]
    0x2ccd0a2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd0a7: mov    esi,0xfffffffd
    0x2ccd0ac: mov    rdi,rbx
    0x2ccd0af: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccd0b4: lea    rsi,[rip+0x2b3819]        # 2f808d4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x114>
    0x2ccd0bb: mov    rdi,rbx
    0x2ccd0be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccd0c3: mov    rdi,rbx
    0x2ccd0c6: mov    esi,r14d
    0x2ccd0c9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd0ce: mov    esi,0xfffffffd
    0x2ccd0d3: mov    rdi,rbx
    0x2ccd0d6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2ccd0db: mov    eax,0x1
    0x2ccd0e0: add    rsp,0x18
    0x2ccd0e4: pop    rbx
    0x2ccd0e5: pop    r12
    0x2ccd0e7: pop    r13
    0x2ccd0e9: pop    r14
    0x2ccd0eb: pop    r15
    0x2ccd0ed: pop    rbp
    0x2ccd0ee: ret
    */
    throw "TODO: reconstruct 0x2cccee0";
}
// XP2 pending 0x2ccd0f0
int32 GameCore::Lua::IMapStartPositioner::lGetMajorCivStartPlots(lua_State * L) {
    /* XP2 assembly
    0x2ccd0f0: push   rbp
    0x2ccd0f1: push   r15
    0x2ccd0f3: push   r14
    0x2ccd0f5: push   r13
    0x2ccd0f7: push   r12
    0x2ccd0f9: push   rbx
    0x2ccd0fa: sub    rsp,0x28
    0x2ccd0fe: mov    r14,rdi
    0x2ccd101: mov    esi,0x1
    0x2ccd106: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccd10b: mov    ebx,eax
    0x2ccd10d: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd112: mov    rdi,rax
    0x2ccd115: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccd11a: mov    rdi,rax
    0x2ccd11d: call   1f15450 <GameCore::Map::StartPositioner::GetMajorStartRegions()@plt>
    0x2ccd122: mov    rbp,rax
    0x2ccd125: mov    rdi,rbp
    0x2ccd128: call   1f2e2d0 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::size() const@plt>
    0x2ccd12d: mov    ecx,eax
    0x2ccd12f: xor    eax,eax
    0x2ccd131: cmp    ebx,ecx
    0x2ccd133: jge    2ccd262
    0x2ccd139: mov    rdi,rbp
    0x2ccd13c: mov    esi,ebx
    0x2ccd13e: call   1e37a90 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x2ccd143: mov    rbp,rax
    0x2ccd146: mov    rdi,rbp
    0x2ccd149: call   1e31e40 <GameCore::Map::StartRegion::Instance::GetBoundaries() const@plt>
    0x2ccd14e: mov    r15d,DWORD PTR [rax]
    0x2ccd151: mov    r12d,DWORD PTR [rax+0x4]
    0x2ccd155: mov    r13d,DWORD PTR [rax+0x8]
    0x2ccd159: mov    ebx,DWORD PTR [rax+0xc]
    0x2ccd15c: mov    rdi,rbp
    0x2ccd15f: call   1f2c7a0 <GameCore::Map::StartRegion::Instance::GetContinentType() const@plt>
    0x2ccd164: mov    DWORD PTR [rsp+0x4],eax
    0x2ccd168: mov    rdi,rbp
    0x2ccd16b: call   1ed1bc0 <GameCore::Map::StartRegion::Instance::GetLandmassID() const@plt>
    0x2ccd170: mov    DWORD PTR [rsp+0xc],eax
    0x2ccd174: lea    eax,[r15+0x1]
    0x2ccd178: sub    eax,r12d
    0x2ccd17b: lea    esi,[r13+0x1]
    0x2ccd17f: mov    DWORD PTR [rsp+0x8],ebx
    0x2ccd183: sub    esi,ebx
    0x2ccd185: imul   esi,eax
    0x2ccd188: xor    edx,edx
    0x2ccd18a: mov    rdi,r14
    0x2ccd18d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccd192: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ccd197: mov    rbp,rax
    0x2ccd19a: mov    eax,0x1
    0x2ccd19f: mov    QWORD PTR [rsp+0x18],r15
    0x2ccd1a4: cmp    r12d,r15d
    0x2ccd1a7: jg     2ccd262
    0x2ccd1ad: mov    QWORD PTR [rsp+0x20],r14
    0x2ccd1b2: mov    eax,0x1
    0x2ccd1b7: mov    QWORD PTR [rsp+0x10],rax
    0x2ccd1bc: mov    ebx,DWORD PTR [rsp+0x4]
    0x2ccd1c0: mov    eax,DWORD PTR [rsp+0x8]
    0x2ccd1c4: mov    r14d,eax
    0x2ccd1c7: cmp    eax,r13d
    0x2ccd1ca: jg     2ccd24a
    0x2ccd1cc: nop    DWORD PTR [rax+0x0]
    0x2ccd1d0: mov    rax,QWORD PTR [rbp+0x0]
    0x2ccd1d4: mov    rdi,rbp
    0x2ccd1d7: mov    esi,r14d
    0x2ccd1da: mov    edx,r12d
    0x2ccd1dd: call   QWORD PTR [rax+0x68]
    0x2ccd1e0: mov    r15,rax
    0x2ccd1e3: mov    rdi,r15
    0x2ccd1e6: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2ccd1eb: cmp    eax,ebx
    0x2ccd1ed: jne    2ccd23e
    0x2ccd1ef: mov    rdi,r15
    0x2ccd1f2: call   1f5cb80 <GameCore::Map::Plot::Instance::GetLandmass() const@plt>
    0x2ccd1f7: mov    rdi,rax
    0x2ccd1fa: call   1ef4780 <GameCore::Map::Landmass::Instance::GetID() const@plt>
    0x2ccd1ff: cmp    eax,DWORD PTR [rsp+0xc]
    0x2ccd203: jne    2ccd23e
    0x2ccd205: mov    rdi,r15
    0x2ccd208: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2ccd20d: mov    rbx,QWORD PTR [rsp+0x20]
    0x2ccd212: mov    rdi,rbx
    0x2ccd215: mov    esi,eax
    0x2ccd217: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd21c: mov    rdx,QWORD PTR [rsp+0x10]
    0x2ccd221: lea    r15d,[rdx+0x1]
    0x2ccd225: mov    esi,0xfffffffe
    0x2ccd22a: mov    rdi,rbx
    0x2ccd22d: mov    ebx,DWORD PTR [rsp+0x4]
    0x2ccd231: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ccd236: mov    eax,r15d
    0x2ccd239: mov    QWORD PTR [rsp+0x10],rax
    0x2ccd23e: lea    eax,[r14+0x1]
    0x2ccd242: cmp    r14d,r13d
    0x2ccd245: mov    r14d,eax
    0x2ccd248: jl     2ccd1d0
    0x2ccd24a: lea    eax,[r12+0x1]
    0x2ccd24f: cmp    r12d,DWORD PTR [rsp+0x18]
    0x2ccd254: mov    r12d,eax
    0x2ccd257: jl     2ccd1c0
    0x2ccd25d: mov    eax,0x1
    0x2ccd262: add    rsp,0x28
    0x2ccd266: pop    rbx
    0x2ccd267: pop    r12
    0x2ccd269: pop    r13
    0x2ccd26b: pop    r14
    0x2ccd26d: pop    r15
    0x2ccd26f: pop    rbp
    0x2ccd270: ret
    */
    throw "TODO: reconstruct 0x2ccd0f0";
}
// XP2 pending 0x2ccd280
int32 GameCore::Lua::IMapStartPositioner::lGetMinorCivStartPlots(lua_State * L) {
    /* XP2 assembly
    0x2ccd280: push   rbp
    0x2ccd281: push   r15
    0x2ccd283: push   r14
    0x2ccd285: push   r13
    0x2ccd287: push   r12
    0x2ccd289: push   rbx
    0x2ccd28a: sub    rsp,0x28
    0x2ccd28e: mov    r14,rdi
    0x2ccd291: mov    esi,0x1
    0x2ccd296: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccd29b: mov    ebx,eax
    0x2ccd29d: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd2a2: mov    rdi,rax
    0x2ccd2a5: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccd2aa: mov    rdi,rax
    0x2ccd2ad: call   1e2a5e0 <GameCore::Map::StartPositioner::GetMinorStartRegions()@plt>
    0x2ccd2b2: mov    rbp,rax
    0x2ccd2b5: mov    rdi,rbp
    0x2ccd2b8: call   1f2e2d0 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::size() const@plt>
    0x2ccd2bd: mov    ecx,eax
    0x2ccd2bf: xor    eax,eax
    0x2ccd2c1: cmp    ebx,ecx
    0x2ccd2c3: jge    2ccd3f2
    0x2ccd2c9: mov    rdi,rbp
    0x2ccd2cc: mov    esi,ebx
    0x2ccd2ce: call   1e37a90 <eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>::operator[](unsigned int)@plt>
    0x2ccd2d3: mov    rbp,rax
    0x2ccd2d6: mov    rdi,rbp
    0x2ccd2d9: call   1e31e40 <GameCore::Map::StartRegion::Instance::GetBoundaries() const@plt>
    0x2ccd2de: mov    r15d,DWORD PTR [rax]
    0x2ccd2e1: mov    r12d,DWORD PTR [rax+0x4]
    0x2ccd2e5: mov    r13d,DWORD PTR [rax+0x8]
    0x2ccd2e9: mov    ebx,DWORD PTR [rax+0xc]
    0x2ccd2ec: mov    rdi,rbp
    0x2ccd2ef: call   1f2c7a0 <GameCore::Map::StartRegion::Instance::GetContinentType() const@plt>
    0x2ccd2f4: mov    DWORD PTR [rsp+0x4],eax
    0x2ccd2f8: mov    rdi,rbp
    0x2ccd2fb: call   1ed1bc0 <GameCore::Map::StartRegion::Instance::GetLandmassID() const@plt>
    0x2ccd300: mov    DWORD PTR [rsp+0xc],eax
    0x2ccd304: lea    eax,[r15+0x1]
    0x2ccd308: sub    eax,r12d
    0x2ccd30b: lea    esi,[r13+0x1]
    0x2ccd30f: mov    DWORD PTR [rsp+0x8],ebx
    0x2ccd313: sub    esi,ebx
    0x2ccd315: imul   esi,eax
    0x2ccd318: xor    edx,edx
    0x2ccd31a: mov    rdi,r14
    0x2ccd31d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ccd322: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ccd327: mov    rbp,rax
    0x2ccd32a: mov    eax,0x1
    0x2ccd32f: mov    QWORD PTR [rsp+0x18],r15
    0x2ccd334: cmp    r12d,r15d
    0x2ccd337: jg     2ccd3f2
    0x2ccd33d: mov    QWORD PTR [rsp+0x20],r14
    0x2ccd342: mov    eax,0x1
    0x2ccd347: mov    QWORD PTR [rsp+0x10],rax
    0x2ccd34c: mov    ebx,DWORD PTR [rsp+0x4]
    0x2ccd350: mov    eax,DWORD PTR [rsp+0x8]
    0x2ccd354: mov    r14d,eax
    0x2ccd357: cmp    eax,r13d
    0x2ccd35a: jg     2ccd3da
    0x2ccd35c: nop    DWORD PTR [rax+0x0]
    0x2ccd360: mov    rax,QWORD PTR [rbp+0x0]
    0x2ccd364: mov    rdi,rbp
    0x2ccd367: mov    esi,r14d
    0x2ccd36a: mov    edx,r12d
    0x2ccd36d: call   QWORD PTR [rax+0x68]
    0x2ccd370: mov    r15,rax
    0x2ccd373: mov    rdi,r15
    0x2ccd376: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2ccd37b: cmp    eax,ebx
    0x2ccd37d: jne    2ccd3ce
    0x2ccd37f: mov    rdi,r15
    0x2ccd382: call   1f5cb80 <GameCore::Map::Plot::Instance::GetLandmass() const@plt>
    0x2ccd387: mov    rdi,rax
    0x2ccd38a: call   1ef4780 <GameCore::Map::Landmass::Instance::GetID() const@plt>
    0x2ccd38f: cmp    eax,DWORD PTR [rsp+0xc]
    0x2ccd393: jne    2ccd3ce
    0x2ccd395: mov    rdi,r15
    0x2ccd398: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2ccd39d: mov    rbx,QWORD PTR [rsp+0x20]
    0x2ccd3a2: mov    rdi,rbx
    0x2ccd3a5: mov    esi,eax
    0x2ccd3a7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd3ac: mov    rdx,QWORD PTR [rsp+0x10]
    0x2ccd3b1: lea    r15d,[rdx+0x1]
    0x2ccd3b5: mov    esi,0xfffffffe
    0x2ccd3ba: mov    rdi,rbx
    0x2ccd3bd: mov    ebx,DWORD PTR [rsp+0x4]
    0x2ccd3c1: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ccd3c6: mov    eax,r15d
    0x2ccd3c9: mov    QWORD PTR [rsp+0x10],rax
    0x2ccd3ce: lea    eax,[r14+0x1]
    0x2ccd3d2: cmp    r14d,r13d
    0x2ccd3d5: mov    r14d,eax
    0x2ccd3d8: jl     2ccd360
    0x2ccd3da: lea    eax,[r12+0x1]
    0x2ccd3df: cmp    r12d,DWORD PTR [rsp+0x18]
    0x2ccd3e4: mov    r12d,eax
    0x2ccd3e7: jl     2ccd350
    0x2ccd3ed: mov    eax,0x1
    0x2ccd3f2: add    rsp,0x28
    0x2ccd3f6: pop    rbx
    0x2ccd3f7: pop    r12
    0x2ccd3f9: pop    r13
    0x2ccd3fb: pop    r14
    0x2ccd3fd: pop    r15
    0x2ccd3ff: pop    rbp
    0x2ccd400: ret
    */
    throw "TODO: reconstruct 0x2ccd280";
}
// XP2 pending 0x2ccd410
int32 GameCore::Lua::IMapStartPositioner::lGetPlotFertility(lua_State * L) {
    /* XP2 assembly
    0x2ccd410: push   rbp
    0x2ccd411: push   r15
    0x2ccd413: push   r14
    0x2ccd415: push   rbx
    0x2ccd416: push   rax
    0x2ccd417: mov    rbx,rdi
    0x2ccd41a: mov    esi,0x1
    0x2ccd41f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccd424: mov    ebp,eax
    0x2ccd426: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ccd42b: mov    rcx,QWORD PTR [rax]
    0x2ccd42e: mov    rdi,rax
    0x2ccd431: mov    esi,ebp
    0x2ccd433: call   QWORD PTR [rcx+0x48]
    0x2ccd436: mov    r14,rax
    0x2ccd439: mov    esi,0x2
    0x2ccd43e: mov    rdi,rbx
    0x2ccd441: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ccd446: mov    ebp,eax
    0x2ccd448: mov    esi,0x3
    0x2ccd44d: mov    rdi,rbx
    0x2ccd450: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ccd455: mov    r15d,eax
    0x2ccd458: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2ccd45d: mov    rdi,rax
    0x2ccd460: call   1ec1cd0 <GameCore::Map::Instance::GetStartPositioner() const@plt>
    0x2ccd465: movzx  ecx,r15b
    0x2ccd469: mov    rdi,rax
    0x2ccd46c: mov    rsi,r14
    0x2ccd46f: mov    edx,ebp
    0x2ccd471: call   1e8c4b0 <GameCore::Map::StartPositioner::GetPlotFertility(GameCore::Map::Plot::Instance const*, int, bool) const@plt>
    0x2ccd476: mov    rdi,rbx
    0x2ccd479: mov    esi,eax
    0x2ccd47b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd480: mov    eax,0x1
    0x2ccd485: add    rsp,0x8
    0x2ccd489: pop    rbx
    0x2ccd48a: pop    r14
    0x2ccd48c: pop    r15
    0x2ccd48e: pop    rbp
    0x2ccd48f: ret
    */
    throw "TODO: reconstruct 0x2ccd410";
}
// XP2 pending 0x2ccd490
int32 GameCore::Lua::IMapStartPositioner::lGetTotalOceanStartCandidates(lua_State * L) {
    /* XP2 assembly
    0x2ccd490: push   rbp
    0x2ccd491: push   rbx
    0x2ccd492: push   rax
    0x2ccd493: mov    rbx,rdi
    0x2ccd496: mov    esi,0x1
    0x2ccd49b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ccd4a0: mov    ebp,eax
    0x2ccd4a2: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd4a7: mov    rdi,rax
    0x2ccd4aa: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccd4af: movzx  esi,bpl
    0x2ccd4b3: mov    rdi,rax
    0x2ccd4b6: call   1f84360 <GameCore::Map::StartPositioner::GetTotalOceanStartCandidates(bool) const@plt>
    0x2ccd4bb: mov    rdi,rbx
    0x2ccd4be: mov    esi,eax
    0x2ccd4c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd4c5: mov    eax,0x1
    0x2ccd4ca: add    rsp,0x8
    0x2ccd4ce: pop    rbx
    0x2ccd4cf: pop    rbp
    0x2ccd4d0: ret
    */
    throw "TODO: reconstruct 0x2ccd490";
}
// XP2 pending 0x2ccd4e0
int32 GameCore::Lua::IMapStartPositioner::lPlaceOceanStartCivs(lua_State * L) {
    /* XP2 assembly
    0x2ccd4e0: push   rbp
    0x2ccd4e1: push   r15
    0x2ccd4e3: push   r14
    0x2ccd4e5: push   r13
    0x2ccd4e7: push   r12
    0x2ccd4e9: push   rbx
    0x2ccd4ea: sub    rsp,0x28
    0x2ccd4ee: mov    rbx,rdi
    0x2ccd4f1: lea    rdi,[rsp+0x8]
    0x2ccd4f6: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2ccd4fb: mov    esi,0x1
    0x2ccd500: mov    rdi,rbx
    0x2ccd503: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ccd508: mov    ebp,eax
    0x2ccd50a: mov    esi,0x2
    0x2ccd50f: mov    rdi,rbx
    0x2ccd512: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ccd517: mov    r15d,eax
    0x2ccd51a: test   r15d,r15d
    0x2ccd51d: jle    2ccd5d3
    0x2ccd523: mov    esi,0x3
    0x2ccd528: mov    rdi,rbx
    0x2ccd52b: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2ccd530: mov    BYTE PTR [rsp+0x3],bpl
    0x2ccd535: test   eax,eax
    0x2ccd537: je     2ccd5a0
    0x2ccd539: mov    esi,0x3
    0x2ccd53e: mov    rdi,rbx
    0x2ccd541: call   1f72400 <lua_objlen(lua_State*, int)@plt>
    0x2ccd546: mov    r12,rax
    0x2ccd549: test   r12,r12
    0x2ccd54c: je     2ccd5a0
    0x2ccd54e: mov    ebp,0x1
    0x2ccd553: lea    r13,[rsp+0x8]
    0x2ccd558: lea    r14,[rsp+0x4]
    0x2ccd55d: nop    DWORD PTR [rax]
    0x2ccd560: mov    esi,0x3
    0x2ccd565: mov    rdi,rbx
    0x2ccd568: mov    edx,ebp
    0x2ccd56a: call   1efc9c0 <lua_rawgeti(lua_State*, int, int)@plt>
    0x2ccd56f: mov    esi,0xffffffff
    0x2ccd574: mov    rdi,rbx
    0x2ccd577: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccd57c: mov    DWORD PTR [rsp+0x4],eax
    0x2ccd580: mov    rdi,r13
    0x2ccd583: mov    rsi,r14
    0x2ccd586: call   1f79c30 <eastl::vector<int, eastl::allocator>::push_back(int const&)@plt>
    0x2ccd58b: mov    esi,0x1
    0x2ccd590: mov    rdi,rbx
    0x2ccd593: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ccd598: add    ebp,0x1
    0x2ccd59b: cmp    r12,rbp
    0x2ccd59e: jae    2ccd560
    0x2ccd5a0: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd5a5: mov    rdi,rax
    0x2ccd5a8: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccd5ad: movzx  esi,BYTE PTR [rsp+0x3]
    0x2ccd5b2: lea    rcx,[rsp+0x8]
    0x2ccd5b7: mov    rdi,rax
    0x2ccd5ba: mov    edx,r15d
    0x2ccd5bd: call   1e3b5c0 <GameCore::Map::StartPositioner::PlaceOceanStartCivs(bool, int, eastl::vector<int, eastl::allocator>&)@plt>
    0x2ccd5c2: mov    ebp,0x1
    0x2ccd5c7: mov    rdi,rbx
    0x2ccd5ca: mov    esi,eax
    0x2ccd5cc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd5d1: jmp    2ccd5d5
    0x2ccd5d3: xor    ebp,ebp
    0x2ccd5d5: lea    rdi,[rsp+0x8]
    0x2ccd5da: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ccd5df: mov    eax,ebp
    0x2ccd5e1: add    rsp,0x28
    0x2ccd5e5: pop    rbx
    0x2ccd5e6: pop    r12
    0x2ccd5e8: pop    r13
    0x2ccd5ea: pop    r14
    0x2ccd5ec: pop    r15
    0x2ccd5ee: pop    rbp
    0x2ccd5ef: ret
    0x2ccd5f0: jmp    2ccd5fa
    0x2ccd5f2: jmp    2ccd5fa
    0x2ccd5f4: jmp    2ccd5fa
    0x2ccd5f6: jmp    2ccd5fa
    0x2ccd5f8: jmp    2ccd5fa
    0x2ccd5fa: mov    rbx,rax
    0x2ccd5fd: lea    rdi,[rsp+0x8]
    0x2ccd602: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2ccd607: mov    rdi,rbx
    0x2ccd60a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccd4e0";
}
// XP2 pending 0x2ccd610
int32 GameCore::Lua::IMapStartPositioner::lGetOceanStartTile(lua_State * L) {
    /* XP2 assembly
    0x2ccd610: push   rbp
    0x2ccd611: push   rbx
    0x2ccd612: push   rax
    0x2ccd613: mov    rbx,rdi
    0x2ccd616: mov    esi,0x1
    0x2ccd61b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2ccd620: mov    ebp,eax
    0x2ccd622: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd627: mov    rdi,rax
    0x2ccd62a: call   1e7dfc0 <GameCore::Map::Instance::GetStartPositioner()@plt>
    0x2ccd62f: mov    rdi,rax
    0x2ccd632: mov    esi,ebp
    0x2ccd634: call   1f339f0 <GameCore::Map::StartPositioner::GetOceanStartTile(int) const@plt>
    0x2ccd639: mov    rdi,rbx
    0x2ccd63c: mov    esi,eax
    0x2ccd63e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccd643: mov    eax,0x1
    0x2ccd648: add    rsp,0x8
    0x2ccd64c: pop    rbx
    0x2ccd64d: pop    rbp
    0x2ccd64e: ret
    */
    throw "TODO: reconstruct 0x2ccd610";
}
#endif // XP2 scaffold
