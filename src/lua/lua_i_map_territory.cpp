
#if 0 // XP2 scaffold
// GameCore::Lua::IMapTerritory
// XP2 pending 0x2ccef90
void GameCore::Lua::IMapTerritory::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ccef90: push   rbp
    0x2ccef91: push   rbx
    0x2ccef92: push   rax
    0x2ccef93: mov    ebp,esi
    0x2ccef95: mov    rbx,rdi
    0x2ccef98: mov    rsi,QWORD PTR [rip+0xe50be9]        # 3b1fb88 <GameCore::Lua::IMapTerritory::lIsNone(lua_State*)+0xe50968>
    0x2ccef9f: lea    rcx,[rip+0x2b1853]        # 2f807f9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x39>
    0x2ccefa6: xor    edx,edx
    0x2ccefa8: xor    r8d,r8d
    0x2ccefab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccefb0: lea    rdx,[rip+0x2b1843]        # 2f807fa <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3a>
    0x2ccefb7: mov    rdi,rbx
    0x2ccefba: mov    esi,ebp
    0x2ccefbc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccefc1: mov    rsi,QWORD PTR [rip+0xe47f00]        # 3b16ec8 <GameCore::Lua::IMapTerritory::lGetID(lua_State*)+0xe47c78>
    0x2ccefc8: lea    rcx,[rip+0x23adfb]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2ccefcf: xor    edx,edx
    0x2ccefd1: xor    r8d,r8d
    0x2ccefd4: mov    rdi,rbx
    0x2ccefd7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccefdc: lea    rdx,[rip+0x23ade8]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2ccefe3: mov    rdi,rbx
    0x2ccefe6: mov    esi,ebp
    0x2ccefe8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccefed: mov    rsi,QWORD PTR [rip+0xe3b804]        # 3b0a7f8 <GameCore::Lua::IMapTerritory::lGetTerrainClass(lua_State*)+0xe3b578>
    0x2cceff4: lea    rcx,[rip+0x2b253d]        # 2f81538 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd78>
    0x2cceffb: xor    edx,edx
    0x2cceffd: xor    r8d,r8d
    0x2ccf000: mov    rdi,rbx
    0x2ccf003: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf008: lea    rdx,[rip+0x2b252a]        # 2f81539 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd79>
    0x2ccf00f: mov    rdi,rbx
    0x2ccf012: mov    esi,ebp
    0x2ccf014: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf019: mov    rsi,QWORD PTR [rip+0xe423b0]        # 3b113d0 <GameCore::Lua::IMapTerritory::lGetPlotCount(lua_State*)+0xe42120>
    0x2ccf020: lea    rcx,[rip+0x2b17da]        # 2f80801 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x41>
    0x2ccf027: xor    edx,edx
    0x2ccf029: xor    r8d,r8d
    0x2ccf02c: mov    rdi,rbx
    0x2ccf02f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf034: lea    rdx,[rip+0x2b17c7]        # 2f80802 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x42>
    0x2ccf03b: mov    rdi,rbx
    0x2ccf03e: mov    esi,ebp
    0x2ccf040: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf045: mov    rsi,QWORD PTR [rip+0xe4245c]        # 3b114a8 <GameCore::Lua::IMapTerritory::lGetFeatureCount(lua_State*)+0xe421c8>
    0x2ccf04c: lea    rcx,[rip+0x2b24f6]        # 2f81549 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd89>
    0x2ccf053: xor    edx,edx
    0x2ccf055: xor    r8d,r8d
    0x2ccf058: mov    rdi,rbx
    0x2ccf05b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf060: lea    rdx,[rip+0x2b24e3]        # 2f8154a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd8a>
    0x2ccf067: mov    rdi,rbx
    0x2ccf06a: mov    esi,ebp
    0x2ccf06c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf071: mov    rsi,QWORD PTR [rip+0xe4c140]        # 3b1b1b8 <GameCore::Lua::IMapTerritory::lGetTotalFeatures(lua_State*)+0xe4be88>
    0x2ccf078: lea    rcx,[rip+0x2b24db]        # 2f8155a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd9a>
    0x2ccf07f: xor    edx,edx
    0x2ccf081: xor    r8d,r8d
    0x2ccf084: mov    rdi,rbx
    0x2ccf087: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf08c: lea    rdx,[rip+0x2b24c8]        # 2f8155b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd9b>
    0x2ccf093: mov    rdi,rbx
    0x2ccf096: mov    esi,ebp
    0x2ccf098: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf09d: mov    rsi,QWORD PTR [rip+0xe4394c]        # 3b129f0 <GameCore::Lua::IMapTerritory::lGetRiverEdgeCount(lua_State*)+0xe43690>
    0x2ccf0a4: lea    rcx,[rip+0x2b1764]        # 2f8080f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4f>
    0x2ccf0ab: xor    edx,edx
    0x2ccf0ad: xor    r8d,r8d
    0x2ccf0b0: mov    rdi,rbx
    0x2ccf0b3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf0b8: lea    rdx,[rip+0x2b1751]        # 2f80810 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x50>
    0x2ccf0bf: mov    rdi,rbx
    0x2ccf0c2: mov    esi,ebp
    0x2ccf0c4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf0c9: mov    rsi,QWORD PTR [rip+0xe4d588]        # 3b1c658 <GameCore::Lua::IMapTerritory::lGetTotalNaturalWonders(lua_State*)+0xe4d2c8>
    0x2ccf0d0: lea    rcx,[rip+0x2b17cc]        # 2f808a3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe3>
    0x2ccf0d7: xor    edx,edx
    0x2ccf0d9: xor    r8d,r8d
    0x2ccf0dc: mov    rdi,rbx
    0x2ccf0df: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf0e4: lea    rdx,[rip+0x2b17b9]        # 2f808a4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe4>
    0x2ccf0eb: mov    rdi,rbx
    0x2ccf0ee: mov    esi,ebp
    0x2ccf0f0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf0f5: mov    rsi,QWORD PTR [rip+0xe460dc]        # 3b151d8 <GameCore::Lua::IMapTerritory::lIsLake(lua_State*)+0xe45e18>
    0x2ccf0fc: lea    rcx,[rip+0x2b1a46]        # 2f80b49 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x389>
    0x2ccf103: xor    edx,edx
    0x2ccf105: xor    r8d,r8d
    0x2ccf108: mov    rdi,rbx
    0x2ccf10b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf110: lea    rdx,[rip+0x2b1a33]        # 2f80b4a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x38a>
    0x2ccf117: mov    rdi,rbx
    0x2ccf11a: mov    esi,ebp
    0x2ccf11c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf121: mov    rsi,QWORD PTR [rip+0xe4bdd0]        # 3b1aef8 <GameCore::Lua::IMapTerritory::lIsSea(lua_State*)+0xe4bb08>
    0x2ccf128: lea    rcx,[rip+0x2b243d]        # 2f8156c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdac>
    0x2ccf12f: xor    edx,edx
    0x2ccf131: xor    r8d,r8d
    0x2ccf134: mov    rdi,rbx
    0x2ccf137: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf13c: lea    rdx,[rip+0x2b242a]        # 2f8156d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdad>
    0x2ccf143: mov    rdi,rbx
    0x2ccf146: mov    esi,ebp
    0x2ccf148: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf14d: mov    rsi,QWORD PTR [rip+0xe3febc]        # 3b0f010 <GameCore::Lua::IMapTerritory::lGetBoundaries(lua_State*)+0xe3fbf0>
    0x2ccf154: lea    rcx,[rip+0x2b1760]        # 2f808bb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfb>
    0x2ccf15b: xor    edx,edx
    0x2ccf15d: xor    r8d,r8d
    0x2ccf160: mov    rdi,rbx
    0x2ccf163: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf168: lea    rdx,[rip+0x2b174d]        # 2f808bc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfc>
    0x2ccf16f: mov    rdi,rbx
    0x2ccf172: mov    esi,ebp
    0x2ccf174: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf179: mov    rsi,QWORD PTR [rip+0xe45e78]        # 3b14ff8 <GameCore::Lua::IMapTerritory::lGetCentroid(lua_State*)+0xe45b68>
    0x2ccf180: lea    rcx,[rip+0x2b23ec]        # 2f81573 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdb3>
    0x2ccf187: xor    edx,edx
    0x2ccf189: xor    r8d,r8d
    0x2ccf18c: mov    rdi,rbx
    0x2ccf18f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf194: lea    rdx,[rip+0x2b23d9]        # 2f81574 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xdb4>
    0x2ccf19b: mov    rdi,rbx
    0x2ccf19e: mov    esi,ebp
    0x2ccf1a0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf1a5: mov    rsi,QWORD PTR [rip+0xe36aa4]        # 3b05c50 <GameCore::Lua::IMapTerritory::lGetName(lua_State*)+0xe36770>
    0x2ccf1ac: lea    rcx,[rip+0x23ac72]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x2ccf1b3: xor    edx,edx
    0x2ccf1b5: xor    r8d,r8d
    0x2ccf1b8: mov    rdi,rbx
    0x2ccf1bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf1c0: lea    rdx,[rip+0x23ac5f]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x2ccf1c7: mov    rdi,rbx
    0x2ccf1ca: mov    esi,ebp
    0x2ccf1cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf1d1: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2ccf1d6: mov    rdi,rax
    0x2ccf1d9: mov    rsi,rbx
    0x2ccf1dc: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2ccf1e1: test   al,al
    0x2ccf1e3: je     2ccf217
    0x2ccf1e5: mov    rsi,QWORD PTR [rip+0xe36e0c]        # 3b05ff8 <GameCore::Lua::IMapTerritory::lSetName(lua_State*)+0xe36a88>
    0x2ccf1ec: lea    rcx,[rip+0x2abf3f]        # 2f7b132 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x362>
    0x2ccf1f3: xor    edx,edx
    0x2ccf1f5: xor    r8d,r8d
    0x2ccf1f8: mov    rdi,rbx
    0x2ccf1fb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccf200: lea    rdx,[rip+0x2b11f7]        # 2f803fe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x5e>
    0x2ccf207: mov    rdi,rbx
    0x2ccf20a: mov    esi,ebp
    0x2ccf20c: add    rsp,0x8
    0x2ccf210: pop    rbx
    0x2ccf211: pop    rbp
    0x2ccf212: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ccf217: add    rsp,0x8
    0x2ccf21b: pop    rbx
    0x2ccf21c: pop    rbp
    0x2ccf21d: ret
    */
    throw "TODO: reconstruct 0x2ccef90";
}
// XP2 pending 0x2ccf5f0
void GameCore::Lua::IMapTerritory::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ccf5f0: jmp    1e3d9f0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ccf5f0";
}
// XP2 pending 0x2ccef80
const char * GameCore::Lua::IMapTerritory::GetTypeName() {
    /* XP2 assembly
    0x2ccef80: lea    rax,[rip+0x1c8110]        # 2e97097 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1967>
    0x2ccef87: ret
    */
    throw "TODO: reconstruct 0x2ccef80";
}
// XP2 pending 0x2ccf220
int32 GameCore::Lua::IMapTerritory::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2ccf220: push   rbx
    0x2ccf221: mov    rbx,rdi
    0x2ccf224: xor    esi,esi
    0x2ccf226: mov    edx,0x1
    0x2ccf22b: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf230: xor    esi,esi
    0x2ccf232: test   rax,rax
    0x2ccf235: setne  sil
    0x2ccf239: mov    rdi,rbx
    0x2ccf23c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccf241: mov    eax,0x1
    0x2ccf246: pop    rbx
    0x2ccf247: ret
    */
    throw "TODO: reconstruct 0x2ccf220";
}
// XP2 pending 0x2ccf250
int32 GameCore::Lua::IMapTerritory::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ccf250: push   rbx
    0x2ccf251: mov    rbx,rdi
    0x2ccf254: mov    esi,0x1
    0x2ccf259: mov    edx,0x1
    0x2ccf25e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf263: mov    rdi,rax
    0x2ccf266: call   1f572f0 <GameCore::Map::Territory::Instance::GetID() const@plt>
    0x2ccf26b: mov    rdi,rbx
    0x2ccf26e: mov    esi,eax
    0x2ccf270: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf275: mov    eax,0x1
    0x2ccf27a: pop    rbx
    0x2ccf27b: ret
    */
    throw "TODO: reconstruct 0x2ccf250";
}
// XP2 pending 0x2ccf280
int32 GameCore::Lua::IMapTerritory::lGetTerrainClass(lua_State * L) {
    /* XP2 assembly
    0x2ccf280: push   rbx
    0x2ccf281: mov    rbx,rdi
    0x2ccf284: mov    esi,0x1
    0x2ccf289: mov    edx,0x1
    0x2ccf28e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf293: mov    rdi,rax
    0x2ccf296: call   1f4f940 <GameCore::Map::Territory::Instance::GetPrimaryTerrainClass() const@plt>
    0x2ccf29b: mov    rdi,rbx
    0x2ccf29e: mov    esi,eax
    0x2ccf2a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf2a5: mov    eax,0x1
    0x2ccf2aa: pop    rbx
    0x2ccf2ab: ret
    */
    throw "TODO: reconstruct 0x2ccf280";
}
// XP2 pending 0x2ccf2b0
int32 GameCore::Lua::IMapTerritory::lGetPlotCount(lua_State * L) {
    /* XP2 assembly
    0x2ccf2b0: push   rbx
    0x2ccf2b1: mov    rbx,rdi
    0x2ccf2b4: mov    esi,0x1
    0x2ccf2b9: mov    edx,0x1
    0x2ccf2be: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf2c3: mov    rdi,rax
    0x2ccf2c6: call   1f75850 <GameCore::Map::Territory::Instance::GetPlotCount() const@plt>
    0x2ccf2cb: mov    rdi,rbx
    0x2ccf2ce: mov    esi,eax
    0x2ccf2d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf2d5: mov    eax,0x1
    0x2ccf2da: pop    rbx
    0x2ccf2db: ret
    */
    throw "TODO: reconstruct 0x2ccf2b0";
}
// XP2 pending 0x2ccf2e0
int32 GameCore::Lua::IMapTerritory::lGetFeatureCount(lua_State * L) {
    /* XP2 assembly
    0x2ccf2e0: push   r14
    0x2ccf2e2: push   rbx
    0x2ccf2e3: push   rax
    0x2ccf2e4: mov    rbx,rdi
    0x2ccf2e7: mov    esi,0x1
    0x2ccf2ec: mov    edx,0x1
    0x2ccf2f1: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf2f6: mov    r14,rax
    0x2ccf2f9: mov    esi,0x1
    0x2ccf2fe: mov    rdi,rbx
    0x2ccf301: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ccf306: mov    rdi,r14
    0x2ccf309: mov    esi,eax
    0x2ccf30b: call   1f30c10 <GameCore::Map::Territory::Instance::GetFeatureCount(GameCore::FeatureTypes) const@plt>
    0x2ccf310: mov    rdi,rbx
    0x2ccf313: mov    esi,eax
    0x2ccf315: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf31a: mov    eax,0x1
    0x2ccf31f: add    rsp,0x8
    0x2ccf323: pop    rbx
    0x2ccf324: pop    r14
    0x2ccf326: ret
    */
    throw "TODO: reconstruct 0x2ccf2e0";
}
// XP2 pending 0x2ccf330
int32 GameCore::Lua::IMapTerritory::lGetTotalFeatures(lua_State * L) {
    /* XP2 assembly
    0x2ccf330: push   rbx
    0x2ccf331: mov    rbx,rdi
    0x2ccf334: mov    esi,0x1
    0x2ccf339: mov    edx,0x1
    0x2ccf33e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf343: mov    rdi,rax
    0x2ccf346: call   1fa5460 <GameCore::Map::Territory::Instance::GetTotalFeatures() const@plt>
    0x2ccf34b: mov    rdi,rbx
    0x2ccf34e: mov    esi,eax
    0x2ccf350: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf355: mov    eax,0x1
    0x2ccf35a: pop    rbx
    0x2ccf35b: ret
    */
    throw "TODO: reconstruct 0x2ccf330";
}
// XP2 pending 0x2ccf360
int32 GameCore::Lua::IMapTerritory::lGetRiverEdgeCount(lua_State * L) {
    /* XP2 assembly
    0x2ccf360: push   rbx
    0x2ccf361: mov    rbx,rdi
    0x2ccf364: mov    esi,0x1
    0x2ccf369: mov    edx,0x1
    0x2ccf36e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf373: mov    rdi,rax
    0x2ccf376: call   1e254a0 <GameCore::Map::Territory::Instance::GetRiverEdgeCount() const@plt>
    0x2ccf37b: mov    rdi,rbx
    0x2ccf37e: mov    esi,eax
    0x2ccf380: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf385: mov    eax,0x1
    0x2ccf38a: pop    rbx
    0x2ccf38b: ret
    */
    throw "TODO: reconstruct 0x2ccf360";
}
// XP2 pending 0x2ccf390
int32 GameCore::Lua::IMapTerritory::lGetTotalNaturalWonders(lua_State * L) {
    /* XP2 assembly
    0x2ccf390: push   rbx
    0x2ccf391: mov    rbx,rdi
    0x2ccf394: mov    esi,0x1
    0x2ccf399: mov    edx,0x1
    0x2ccf39e: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf3a3: mov    rdi,rax
    0x2ccf3a6: call   1e8bfa0 <GameCore::Map::Territory::Instance::GetTotalNaturalWonders() const@plt>
    0x2ccf3ab: mov    rdi,rbx
    0x2ccf3ae: mov    esi,eax
    0x2ccf3b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf3b5: mov    eax,0x1
    0x2ccf3ba: pop    rbx
    0x2ccf3bb: ret
    */
    throw "TODO: reconstruct 0x2ccf390";
}
// XP2 pending 0x2ccf3c0
int32 GameCore::Lua::IMapTerritory::lIsLake(lua_State * L) {
    /* XP2 assembly
    0x2ccf3c0: push   rbx
    0x2ccf3c1: mov    rbx,rdi
    0x2ccf3c4: mov    esi,0x1
    0x2ccf3c9: mov    edx,0x1
    0x2ccf3ce: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf3d3: mov    rdi,rax
    0x2ccf3d6: call   1ede2c0 <GameCore::Map::Territory::Instance::IsLake() const@plt>
    0x2ccf3db: movzx  esi,al
    0x2ccf3de: mov    rdi,rbx
    0x2ccf3e1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccf3e6: mov    eax,0x1
    0x2ccf3eb: pop    rbx
    0x2ccf3ec: ret
    */
    throw "TODO: reconstruct 0x2ccf3c0";
}
// XP2 pending 0x2ccf3f0
int32 GameCore::Lua::IMapTerritory::lIsSea(lua_State * L) {
    /* XP2 assembly
    0x2ccf3f0: push   rbx
    0x2ccf3f1: mov    rbx,rdi
    0x2ccf3f4: mov    esi,0x1
    0x2ccf3f9: mov    edx,0x1
    0x2ccf3fe: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf403: mov    rdi,rax
    0x2ccf406: call   1e693f0 <GameCore::Map::Territory::Instance::IsSea() const@plt>
    0x2ccf40b: movzx  esi,al
    0x2ccf40e: mov    rdi,rbx
    0x2ccf411: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccf416: mov    eax,0x1
    0x2ccf41b: pop    rbx
    0x2ccf41c: ret
    */
    throw "TODO: reconstruct 0x2ccf3f0";
}
// XP2 pending 0x2ccf420
int32 GameCore::Lua::IMapTerritory::lGetBoundaries(lua_State * L) {
    /* XP2 assembly
    0x2ccf420: push   rbp
    0x2ccf421: push   r15
    0x2ccf423: push   r14
    0x2ccf425: push   rbx
    0x2ccf426: push   rax
    0x2ccf427: mov    rbx,rdi
    0x2ccf42a: mov    esi,0x1
    0x2ccf42f: mov    edx,0x1
    0x2ccf434: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf439: mov    rdi,rax
    0x2ccf43c: call   1f72690 <GameCore::Map::Territory::Instance::GetBoundaries() const@plt>
    0x2ccf441: mov    esi,DWORD PTR [rax]
    0x2ccf443: mov    r14d,DWORD PTR [rax+0x4]
    0x2ccf447: mov    ebp,DWORD PTR [rax+0x8]
    0x2ccf44a: mov    r15d,DWORD PTR [rax+0xc]
    0x2ccf44e: mov    rdi,rbx
    0x2ccf451: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf456: mov    rdi,rbx
    0x2ccf459: mov    esi,ebp
    0x2ccf45b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf460: mov    rdi,rbx
    0x2ccf463: mov    esi,r14d
    0x2ccf466: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf46b: mov    rdi,rbx
    0x2ccf46e: mov    esi,r15d
    0x2ccf471: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf476: mov    eax,0x4
    0x2ccf47b: add    rsp,0x8
    0x2ccf47f: pop    rbx
    0x2ccf480: pop    r14
    0x2ccf482: pop    r15
    0x2ccf484: pop    rbp
    0x2ccf485: ret
    */
    throw "TODO: reconstruct 0x2ccf420";
}
// XP2 pending 0x2ccf490
int32 GameCore::Lua::IMapTerritory::lGetCentroid(lua_State * L) {
    /* XP2 assembly
    0x2ccf490: push   rbx
    0x2ccf491: sub    rsp,0x10
    0x2ccf495: mov    rbx,rdi
    0x2ccf498: mov    esi,0x1
    0x2ccf49d: mov    edx,0x1
    0x2ccf4a2: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf4a7: mov    rdi,rax
    0x2ccf4aa: call   1e980d0 <GameCore::Map::Territory::Instance::GetCentroid() const@plt>
    0x2ccf4af: lea    rdi,[rsp+0x8]
    0x2ccf4b4: mov    rsi,rax
    0x2ccf4b7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2ccf4bc: mov    esi,DWORD PTR [rsp+0x8]
    0x2ccf4c0: mov    rdi,rbx
    0x2ccf4c3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf4c8: mov    esi,DWORD PTR [rsp+0xc]
    0x2ccf4cc: mov    rdi,rbx
    0x2ccf4cf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccf4d4: mov    eax,0x2
    0x2ccf4d9: add    rsp,0x10
    0x2ccf4dd: pop    rbx
    0x2ccf4de: ret
    */
    throw "TODO: reconstruct 0x2ccf490";
}
// XP2 pending 0x2ccf4e0
int32 GameCore::Lua::IMapTerritory::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2ccf4e0: push   rbp
    0x2ccf4e1: push   rbx
    0x2ccf4e2: sub    rsp,0x88
    0x2ccf4e9: mov    rbx,rdi
    0x2ccf4ec: mov    esi,0x1
    0x2ccf4f1: mov    edx,0x1
    0x2ccf4f6: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf4fb: mov    rdi,rax
    0x2ccf4fe: call   1f81820 <GameCore::Map::Territory::Instance::GetName() const@plt>
    0x2ccf503: lea    rbp,[rsp+0x8]
    0x2ccf508: mov    rdi,rbp
    0x2ccf50b: mov    rsi,rax
    0x2ccf50e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2ccf513: mov    rdi,rbp
    0x2ccf516: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2ccf51b: xor    ebp,ebp
    0x2ccf51d: test   al,al
    0x2ccf51f: jne    2ccf53b
    0x2ccf521: lea    rdi,[rsp+0x8]
    0x2ccf526: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccf52b: mov    ebp,0x1
    0x2ccf530: mov    rdi,rbx
    0x2ccf533: mov    rsi,rax
    0x2ccf536: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccf53b: lea    rdi,[rsp+0x8]
    0x2ccf540: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf545: mov    eax,ebp
    0x2ccf547: add    rsp,0x88
    0x2ccf54e: pop    rbx
    0x2ccf54f: pop    rbp
    0x2ccf550: ret
    0x2ccf551: jmp    2ccf553
    0x2ccf553: mov    rbx,rax
    0x2ccf556: lea    rdi,[rsp+0x8]
    0x2ccf55b: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf560: mov    rdi,rbx
    0x2ccf563: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccf4e0";
}
// XP2 pending 0x2ccf570
int32 GameCore::Lua::IMapTerritory::lSetName(lua_State * L) {
    /* XP2 assembly
    0x2ccf570: push   r14
    0x2ccf572: push   rbx
    0x2ccf573: sub    rsp,0x88
    0x2ccf57a: mov    rbx,rdi
    0x2ccf57d: mov    esi,0x1
    0x2ccf582: mov    edx,0x1
    0x2ccf587: call   1e2f4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccf58c: mov    r14,rax
    0x2ccf58f: mov    esi,0x1
    0x2ccf594: mov    rdi,rbx
    0x2ccf597: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ccf59c: test   rax,rax
    0x2ccf59f: je     2ccf5c6
    0x2ccf5a1: lea    rbx,[rsp+0x8]
    0x2ccf5a6: mov    rdi,rbx
    0x2ccf5a9: mov    rsi,rax
    0x2ccf5ac: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2ccf5b1: mov    rdi,r14
    0x2ccf5b4: mov    rsi,rbx
    0x2ccf5b7: call   1e7b590 <GameCore::Map::Territory::Instance::SetName(Localization::String const&)@plt>
    0x2ccf5bc: lea    rdi,[rsp+0x8]
    0x2ccf5c1: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf5c6: xor    eax,eax
    0x2ccf5c8: add    rsp,0x88
    0x2ccf5cf: pop    rbx
    0x2ccf5d0: pop    r14
    0x2ccf5d2: ret
    0x2ccf5d3: mov    rbx,rax
    0x2ccf5d6: lea    rdi,[rsp+0x8]
    0x2ccf5db: call   1e2f960 <Localization::String::~String()@plt>
    0x2ccf5e0: mov    rdi,rbx
    0x2ccf5e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ccf570";
}
#endif // XP2 scaffold
