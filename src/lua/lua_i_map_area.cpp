
#if 0 // XP2 scaffold
// GameCore::Lua::IMapArea
// XP2 pending 0x2cc4d60
void GameCore::Lua::IMapArea::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cc4d60: push   rbp
    0x2cc4d61: push   rbx
    0x2cc4d62: push   rax
    0x2cc4d63: mov    ebp,esi
    0x2cc4d65: mov    rbx,rdi
    0x2cc4d68: mov    rsi,QWORD PTR [rip+0xe462d9]        # 3b0b048 <GameCore::Lua::IMapArea::lIsNone(lua_State*)+0xe46068>
    0x2cc4d6f: lea    rcx,[rip+0x2bba83]        # 2f807f9 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x39>
    0x2cc4d76: xor    edx,edx
    0x2cc4d78: xor    r8d,r8d
    0x2cc4d7b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4d80: lea    rdx,[rip+0x2bba73]        # 2f807fa <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3a>
    0x2cc4d87: mov    rdi,rbx
    0x2cc4d8a: mov    esi,ebp
    0x2cc4d8c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4d91: mov    rsi,QWORD PTR [rip+0xe4b530]        # 3b102c8 <GameCore::Lua::IMapArea::lGetID(lua_State*)+0xe4b2b8>
    0x2cc4d98: lea    rcx,[rip+0x24502b]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2cc4d9f: xor    edx,edx
    0x2cc4da1: xor    r8d,r8d
    0x2cc4da4: mov    rdi,rbx
    0x2cc4da7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4dac: lea    rdx,[rip+0x245018]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2cc4db3: mov    rdi,rbx
    0x2cc4db6: mov    esi,ebp
    0x2cc4db8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4dbd: mov    rsi,QWORD PTR [rip+0xe49c8c]        # 3b0ea50 <GameCore::Lua::IMapArea::lGetPlotCount(lua_State*)+0xe49a10>
    0x2cc4dc4: lea    rcx,[rip+0x2bba36]        # 2f80801 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x41>
    0x2cc4dcb: xor    edx,edx
    0x2cc4dcd: xor    r8d,r8d
    0x2cc4dd0: mov    rdi,rbx
    0x2cc4dd3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4dd8: lea    rdx,[rip+0x2bba23]        # 2f80802 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x42>
    0x2cc4ddf: mov    rdi,rbx
    0x2cc4de2: mov    esi,ebp
    0x2cc4de4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4de9: mov    rsi,QWORD PTR [rip+0xe43688]        # 3b08478 <GameCore::Lua::IMapArea::lGetRiverEdgeCount(lua_State*)+0xe43408>
    0x2cc4df0: lea    rcx,[rip+0x2bba18]        # 2f8080f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x4f>
    0x2cc4df7: xor    edx,edx
    0x2cc4df9: xor    r8d,r8d
    0x2cc4dfc: mov    rdi,rbx
    0x2cc4dff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4e04: lea    rdx,[rip+0x2bba05]        # 2f80810 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x50>
    0x2cc4e0b: mov    rdi,rbx
    0x2cc4e0e: mov    esi,ebp
    0x2cc4e10: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4e15: mov    rsi,QWORD PTR [rip+0xe5118c]        # 3b15fa8 <GameCore::Lua::IMapArea::lIsWater(lua_State*)+0xe50f08>
    0x2cc4e1c: lea    rcx,[rip+0x2bb9ff]        # 2f80822 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x62>
    0x2cc4e23: xor    edx,edx
    0x2cc4e25: xor    r8d,r8d
    0x2cc4e28: mov    rdi,rbx
    0x2cc4e2b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4e30: lea    rdx,[rip+0x2bb9ec]        # 2f80823 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x63>
    0x2cc4e37: mov    rdi,rbx
    0x2cc4e3a: mov    esi,ebp
    0x2cc4e3c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4e41: mov    rsi,QWORD PTR [rip+0xe57428]        # 3b1c270 <GameCore::Lua::IMapArea::lIsMountains(lua_State*)+0xe571a0>
    0x2cc4e48: lea    rcx,[rip+0x2bb9dc]        # 2f8082b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6b>
    0x2cc4e4f: xor    edx,edx
    0x2cc4e51: xor    r8d,r8d
    0x2cc4e54: mov    rdi,rbx
    0x2cc4e57: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4e5c: lea    rdx,[rip+0x2bb9c9]        # 2f8082c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6c>
    0x2cc4e63: mov    rdi,rbx
    0x2cc4e66: mov    esi,ebp
    0x2cc4e68: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4e6d: mov    rsi,QWORD PTR [rip+0xe457bc]        # 3b0a630 <GameCore::Lua::IMapArea::lIsCanyons(lua_State*)+0xe45530>
    0x2cc4e74: lea    rcx,[rip+0x2bb9bd]        # 2f80838 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x78>
    0x2cc4e7b: xor    edx,edx
    0x2cc4e7d: xor    r8d,r8d
    0x2cc4e80: mov    rdi,rbx
    0x2cc4e83: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4e88: lea    rdx,[rip+0x2bb9aa]        # 2f80839 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x79>
    0x2cc4e8f: mov    rdi,rbx
    0x2cc4e92: mov    esi,ebp
    0x2cc4e94: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4e99: mov    rsi,QWORD PTR [rip+0xe54fb8]        # 3b19e58 <GameCore::Lua::IMapArea::lHasNoFlatCoast(lua_State*)+0xe54d28>
    0x2cc4ea0: lea    rcx,[rip+0x2bb99c]        # 2f80843 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x83>
    0x2cc4ea7: xor    edx,edx
    0x2cc4ea9: xor    r8d,r8d
    0x2cc4eac: mov    rdi,rbx
    0x2cc4eaf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4eb4: lea    rdx,[rip+0x2bb989]        # 2f80844 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x84>
    0x2cc4ebb: mov    rdi,rbx
    0x2cc4ebe: mov    esi,ebp
    0x2cc4ec0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4ec5: mov    rsi,QWORD PTR [rip+0xe58be4]        # 3b1dab0 <GameCore::Lua::IMapArea::lGetResourceCount(lua_State*)+0xe58950>
    0x2cc4ecc: lea    rcx,[rip+0x2bb980]        # 2f80853 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x93>
    0x2cc4ed3: xor    edx,edx
    0x2cc4ed5: xor    r8d,r8d
    0x2cc4ed8: mov    rdi,rbx
    0x2cc4edb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4ee0: lea    rdx,[rip+0x2bb96d]        # 2f80854 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x94>
    0x2cc4ee7: mov    rdi,rbx
    0x2cc4eea: mov    esi,ebp
    0x2cc4eec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4ef1: mov    rsi,QWORD PTR [rip+0xe445f0]        # 3b094e8 <GameCore::Lua::IMapArea::lGetTotalResources(lua_State*)+0xe44338>
    0x2cc4ef8: lea    rcx,[rip+0x2bb966]        # 2f80865 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa5>
    0x2cc4eff: xor    edx,edx
    0x2cc4f01: xor    r8d,r8d
    0x2cc4f04: mov    rdi,rbx
    0x2cc4f07: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4f0c: lea    rdx,[rip+0x2bb953]        # 2f80866 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xa6>
    0x2cc4f13: mov    rdi,rbx
    0x2cc4f16: mov    esi,ebp
    0x2cc4f18: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4f1d: mov    rsi,QWORD PTR [rip+0xe55af4]        # 3b1aa18 <GameCore::Lua::IMapArea::lGetImprovementCount(lua_State*)+0xe55838>
    0x2cc4f24: lea    rcx,[rip+0x2bb94d]        # 2f80878 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb8>
    0x2cc4f2b: xor    edx,edx
    0x2cc4f2d: xor    r8d,r8d
    0x2cc4f30: mov    rdi,rbx
    0x2cc4f33: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4f38: lea    rdx,[rip+0x2bb93a]        # 2f80879 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xb9>
    0x2cc4f3f: mov    rdi,rbx
    0x2cc4f42: mov    esi,ebp
    0x2cc4f44: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4f49: mov    rsi,QWORD PTR [rip+0xe4f768]        # 3b146b8 <GameCore::Lua::IMapArea::lGetTotalImprovements(lua_State*)+0xe4f488>
    0x2cc4f50: lea    rcx,[rip+0x2bb936]        # 2f8088d <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xcd>
    0x2cc4f57: xor    edx,edx
    0x2cc4f59: xor    r8d,r8d
    0x2cc4f5c: mov    rdi,rbx
    0x2cc4f5f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4f64: lea    rdx,[rip+0x2bb923]        # 2f8088e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xce>
    0x2cc4f6b: mov    rdi,rbx
    0x2cc4f6e: mov    esi,ebp
    0x2cc4f70: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4f75: mov    rsi,QWORD PTR [rip+0xe52d7c]        # 3b17cf8 <GameCore::Lua::IMapArea::lGetTotalNaturalWonders(lua_State*)+0xe52a98>
    0x2cc4f7c: lea    rcx,[rip+0x2bb920]        # 2f808a3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe3>
    0x2cc4f83: xor    edx,edx
    0x2cc4f85: xor    r8d,r8d
    0x2cc4f88: mov    rdi,rbx
    0x2cc4f8b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4f90: lea    rdx,[rip+0x2bb90d]        # 2f808a4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xe4>
    0x2cc4f97: mov    rdi,rbx
    0x2cc4f9a: mov    esi,ebp
    0x2cc4f9c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc4fa1: mov    rsi,QWORD PTR [rip+0xe591b0]        # 3b1e158 <GameCore::Lua::IMapArea::lGetBoundaries(lua_State*)+0xe58ec8>
    0x2cc4fa8: lea    rcx,[rip+0x2bb90c]        # 2f808bb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfb>
    0x2cc4faf: xor    edx,edx
    0x2cc4fb1: xor    r8d,r8d
    0x2cc4fb4: mov    rdi,rbx
    0x2cc4fb7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4fbc: lea    rdx,[rip+0x2bb8f9]        # 2f808bc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xfc>
    0x2cc4fc3: mov    rdi,rbx
    0x2cc4fc6: mov    esi,ebp
    0x2cc4fc8: add    rsp,0x8
    0x2cc4fcc: pop    rbx
    0x2cc4fcd: pop    rbp
    0x2cc4fce: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cc4d60";
}
// XP2 pending 0x2cc5360
void GameCore::Lua::IMapArea::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cc5360: jmp    1f85740 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cc5360";
}
// XP2 pending 0x2cc5530
const char * GameCore::Lua::IMapArea::GetTypeName() {
    /* XP2 assembly
    0x2cc5530: lea    rax,[rip+0x2bb947]        # 2f80e7e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x6be>
    0x2cc5537: ret
    */
    throw "TODO: reconstruct 0x2cc5530";
}
// XP2 pending 0x2cc4fe0
int32 GameCore::Lua::IMapArea::lIsNone(lua_State * L) {
    /* XP2 assembly
    0x2cc4fe0: push   rbx
    0x2cc4fe1: mov    rbx,rdi
    0x2cc4fe4: xor    esi,esi
    0x2cc4fe6: mov    edx,0x1
    0x2cc4feb: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc4ff0: xor    esi,esi
    0x2cc4ff2: test   rax,rax
    0x2cc4ff5: setne  sil
    0x2cc4ff9: mov    rdi,rbx
    0x2cc4ffc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5001: mov    eax,0x1
    0x2cc5006: pop    rbx
    0x2cc5007: ret
    */
    throw "TODO: reconstruct 0x2cc4fe0";
}
// XP2 pending 0x2cc5010
int32 GameCore::Lua::IMapArea::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2cc5010: push   rbx
    0x2cc5011: mov    rbx,rdi
    0x2cc5014: mov    esi,0x1
    0x2cc5019: mov    edx,0x1
    0x2cc501e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5023: mov    rdi,rax
    0x2cc5026: call   1f7c790 <GameCore::Map::Area::Instance::GetID() const@plt>
    0x2cc502b: mov    rdi,rbx
    0x2cc502e: mov    esi,eax
    0x2cc5030: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5035: mov    eax,0x1
    0x2cc503a: pop    rbx
    0x2cc503b: ret
    */
    throw "TODO: reconstruct 0x2cc5010";
}
// XP2 pending 0x2cc5040
int32 GameCore::Lua::IMapArea::lGetPlotCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5040: push   rbx
    0x2cc5041: mov    rbx,rdi
    0x2cc5044: mov    esi,0x1
    0x2cc5049: mov    edx,0x1
    0x2cc504e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5053: mov    rdi,rax
    0x2cc5056: call   1f62040 <GameCore::Map::Area::Instance::GetPlotCount() const@plt>
    0x2cc505b: mov    rdi,rbx
    0x2cc505e: mov    esi,eax
    0x2cc5060: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5065: mov    eax,0x1
    0x2cc506a: pop    rbx
    0x2cc506b: ret
    */
    throw "TODO: reconstruct 0x2cc5040";
}
// XP2 pending 0x2cc5160
int32 GameCore::Lua::IMapArea::lGetResourceCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5160: push   r14
    0x2cc5162: push   rbx
    0x2cc5163: push   rax
    0x2cc5164: mov    rbx,rdi
    0x2cc5167: mov    esi,0x1
    0x2cc516c: mov    edx,0x1
    0x2cc5171: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5176: mov    r14,rax
    0x2cc5179: mov    esi,0x2
    0x2cc517e: mov    rdi,rbx
    0x2cc5181: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc5186: mov    rdi,r14
    0x2cc5189: mov    esi,eax
    0x2cc518b: call   1f43e70 <GameCore::Map::Area::Instance::GetResourceCount(GameCore::ResourceTypes) const@plt>
    0x2cc5190: mov    rdi,rbx
    0x2cc5193: mov    esi,eax
    0x2cc5195: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc519a: mov    eax,0x1
    0x2cc519f: add    rsp,0x8
    0x2cc51a3: pop    rbx
    0x2cc51a4: pop    r14
    0x2cc51a6: ret
    */
    throw "TODO: reconstruct 0x2cc5160";
}
// XP2 pending 0x2cc51b0
int32 GameCore::Lua::IMapArea::lGetTotalResources(lua_State * L) {
    /* XP2 assembly
    0x2cc51b0: push   rbx
    0x2cc51b1: mov    rbx,rdi
    0x2cc51b4: mov    esi,0x1
    0x2cc51b9: mov    edx,0x1
    0x2cc51be: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc51c3: mov    rdi,rax
    0x2cc51c6: call   1ea8900 <GameCore::Map::Area::Instance::GetTotalResources() const@plt>
    0x2cc51cb: mov    rdi,rbx
    0x2cc51ce: mov    esi,eax
    0x2cc51d0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc51d5: mov    eax,0x1
    0x2cc51da: pop    rbx
    0x2cc51db: ret
    */
    throw "TODO: reconstruct 0x2cc51b0";
}
// XP2 pending 0x2cc51e0
int32 GameCore::Lua::IMapArea::lGetImprovementCount(lua_State * L) {
    /* XP2 assembly
    0x2cc51e0: push   r14
    0x2cc51e2: push   rbx
    0x2cc51e3: push   rax
    0x2cc51e4: mov    rbx,rdi
    0x2cc51e7: mov    esi,0x1
    0x2cc51ec: mov    edx,0x1
    0x2cc51f1: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc51f6: mov    r14,rax
    0x2cc51f9: mov    esi,0x2
    0x2cc51fe: mov    rdi,rbx
    0x2cc5201: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc5206: mov    rdi,r14
    0x2cc5209: mov    esi,eax
    0x2cc520b: call   1e9e1a0 <GameCore::Map::Area::Instance::GetImprovementCount(GameCore::ImprovementTypes) const@plt>
    0x2cc5210: mov    rdi,rbx
    0x2cc5213: mov    esi,eax
    0x2cc5215: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc521a: mov    eax,0x1
    0x2cc521f: add    rsp,0x8
    0x2cc5223: pop    rbx
    0x2cc5224: pop    r14
    0x2cc5226: ret
    */
    throw "TODO: reconstruct 0x2cc51e0";
}
// XP2 pending 0x2cc5230
int32 GameCore::Lua::IMapArea::lGetTotalImprovements(lua_State * L) {
    /* XP2 assembly
    0x2cc5230: push   rbx
    0x2cc5231: mov    rbx,rdi
    0x2cc5234: mov    esi,0x1
    0x2cc5239: mov    edx,0x1
    0x2cc523e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5243: mov    rdi,rax
    0x2cc5246: call   1e34eb0 <GameCore::Map::Area::Instance::GetTotalImprovements() const@plt>
    0x2cc524b: mov    rdi,rbx
    0x2cc524e: mov    esi,eax
    0x2cc5250: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5255: mov    eax,0x1
    0x2cc525a: pop    rbx
    0x2cc525b: ret
    */
    throw "TODO: reconstruct 0x2cc5230";
}
// XP2 pending 0x2cc5070
int32 GameCore::Lua::IMapArea::lGetRiverEdgeCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5070: push   rbx
    0x2cc5071: mov    rbx,rdi
    0x2cc5074: mov    esi,0x1
    0x2cc5079: mov    edx,0x1
    0x2cc507e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5083: mov    rdi,rax
    0x2cc5086: call   1f80b90 <GameCore::Map::Area::Instance::GetRiverEdgeCount() const@plt>
    0x2cc508b: mov    rdi,rbx
    0x2cc508e: mov    esi,eax
    0x2cc5090: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5095: mov    eax,0x1
    0x2cc509a: pop    rbx
    0x2cc509b: ret
    */
    throw "TODO: reconstruct 0x2cc5070";
}
// XP2 pending 0x2cc5260
int32 GameCore::Lua::IMapArea::lGetTotalNaturalWonders(lua_State * L) {
    /* XP2 assembly
    0x2cc5260: push   rbx
    0x2cc5261: mov    rbx,rdi
    0x2cc5264: mov    esi,0x1
    0x2cc5269: mov    edx,0x1
    0x2cc526e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5273: mov    rdi,rax
    0x2cc5276: call   1f25740 <GameCore::Map::Area::Instance::GetTotalNaturalWonders() const@plt>
    0x2cc527b: mov    rdi,rbx
    0x2cc527e: mov    esi,eax
    0x2cc5280: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5285: mov    eax,0x1
    0x2cc528a: pop    rbx
    0x2cc528b: ret
    */
    throw "TODO: reconstruct 0x2cc5260";
}
// XP2 pending 0x2cc50a0
int32 GameCore::Lua::IMapArea::lIsWater(lua_State * L) {
    /* XP2 assembly
    0x2cc50a0: push   rbx
    0x2cc50a1: mov    rbx,rdi
    0x2cc50a4: mov    esi,0x1
    0x2cc50a9: mov    edx,0x1
    0x2cc50ae: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc50b3: mov    rdi,rax
    0x2cc50b6: call   1e09db0 <GameCore::Map::Area::Instance::IsWater() const@plt>
    0x2cc50bb: movzx  esi,al
    0x2cc50be: mov    rdi,rbx
    0x2cc50c1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc50c6: mov    eax,0x1
    0x2cc50cb: pop    rbx
    0x2cc50cc: ret
    */
    throw "TODO: reconstruct 0x2cc50a0";
}
// XP2 pending 0x2cc50d0
int32 GameCore::Lua::IMapArea::lIsMountains(lua_State * L) {
    /* XP2 assembly
    0x2cc50d0: push   rbx
    0x2cc50d1: mov    rbx,rdi
    0x2cc50d4: mov    esi,0x1
    0x2cc50d9: mov    edx,0x1
    0x2cc50de: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc50e3: mov    rdi,rax
    0x2cc50e6: call   1edb140 <GameCore::Map::Area::Instance::IsMountains() const@plt>
    0x2cc50eb: movzx  esi,al
    0x2cc50ee: mov    rdi,rbx
    0x2cc50f1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc50f6: mov    eax,0x1
    0x2cc50fb: pop    rbx
    0x2cc50fc: ret
    */
    throw "TODO: reconstruct 0x2cc50d0";
}
// XP2 pending 0x2cc5100
int32 GameCore::Lua::IMapArea::lIsCanyons(lua_State * L) {
    /* XP2 assembly
    0x2cc5100: push   rbx
    0x2cc5101: mov    rbx,rdi
    0x2cc5104: mov    esi,0x1
    0x2cc5109: mov    edx,0x1
    0x2cc510e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5113: mov    rdi,rax
    0x2cc5116: call   1efa910 <GameCore::Map::Area::Instance::IsCanyons() const@plt>
    0x2cc511b: movzx  esi,al
    0x2cc511e: mov    rdi,rbx
    0x2cc5121: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5126: mov    eax,0x1
    0x2cc512b: pop    rbx
    0x2cc512c: ret
    */
    throw "TODO: reconstruct 0x2cc5100";
}
// XP2 pending 0x2cc5130
int32 GameCore::Lua::IMapArea::lHasNoFlatCoast(lua_State * L) {
    /* XP2 assembly
    0x2cc5130: push   rbx
    0x2cc5131: mov    rbx,rdi
    0x2cc5134: mov    esi,0x1
    0x2cc5139: mov    edx,0x1
    0x2cc513e: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5143: mov    rdi,rax
    0x2cc5146: call   1f75ea0 <GameCore::Map::Area::Instance::HasNoFlatCoast() const@plt>
    0x2cc514b: movzx  esi,al
    0x2cc514e: mov    rdi,rbx
    0x2cc5151: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc5156: mov    eax,0x1
    0x2cc515b: pop    rbx
    0x2cc515c: ret
    */
    throw "TODO: reconstruct 0x2cc5130";
}
// XP2 pending 0x2cc5290
int32 GameCore::Lua::IMapArea::lGetBoundaries(lua_State * L) {
    /* XP2 assembly
    0x2cc5290: push   rbp
    0x2cc5291: push   r15
    0x2cc5293: push   r14
    0x2cc5295: push   r12
    0x2cc5297: push   rbx
    0x2cc5298: mov    rbx,rdi
    0x2cc529b: mov    esi,0x1
    0x2cc52a0: mov    edx,0x1
    0x2cc52a5: call   1e9b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc52aa: mov    rdi,rax
    0x2cc52ad: call   1ea58b0 <GameCore::Map::Area::Instance::GetBoundaries() const@plt>
    0x2cc52b2: mov    ebp,DWORD PTR [rax]
    0x2cc52b4: mov    r12d,DWORD PTR [rax+0x4]
    0x2cc52b8: mov    r15d,DWORD PTR [rax+0x8]
    0x2cc52bc: mov    r14d,DWORD PTR [rax+0xc]
    0x2cc52c0: xor    esi,esi
    0x2cc52c2: mov    edx,0x4
    0x2cc52c7: mov    rdi,rbx
    0x2cc52ca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc52cf: mov    rdi,rbx
    0x2cc52d2: mov    esi,ebp
    0x2cc52d4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc52d9: lea    rdx,[rip+0x2bb5ea]        # 2f808ca <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x10a>
    0x2cc52e0: mov    esi,0xfffffffe
    0x2cc52e5: mov    rdi,rbx
    0x2cc52e8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc52ed: mov    rdi,rbx
    0x2cc52f0: mov    esi,r12d
    0x2cc52f3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc52f8: lea    rdx,[rip+0x2bb5d5]        # 2f808d4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x114>
    0x2cc52ff: mov    esi,0xfffffffe
    0x2cc5304: mov    rdi,rbx
    0x2cc5307: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc530c: mov    rdi,rbx
    0x2cc530f: mov    esi,r15d
    0x2cc5312: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5317: lea    rdx,[rip+0x2bb5c0]        # 2f808de <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x11e>
    0x2cc531e: mov    esi,0xfffffffe
    0x2cc5323: mov    rdi,rbx
    0x2cc5326: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc532b: mov    rdi,rbx
    0x2cc532e: mov    esi,r14d
    0x2cc5331: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5336: lea    rdx,[rip+0x2bb5aa]        # 2f808e7 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x127>
    0x2cc533d: mov    esi,0xfffffffe
    0x2cc5342: mov    rdi,rbx
    0x2cc5345: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc534a: mov    eax,0x1
    0x2cc534f: pop    rbx
    0x2cc5350: pop    r12
    0x2cc5352: pop    r14
    0x2cc5354: pop    r15
    0x2cc5356: pop    rbp
    0x2cc5357: ret
    */
    throw "TODO: reconstruct 0x2cc5290";
}
#endif // XP2 scaffold
