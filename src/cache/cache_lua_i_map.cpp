
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IMap
// XP2 pending 0x2798d60
GameCore::Cache::Lua::IMap::IMap() {
    /* XP2 assembly
    0x2798d60: mov    rax,QWORD PTR [rip+0x1381999]        # 3b1a700 <vtable for GameCore::Cache::Lua::IMap+0x63a10>
    0x2798d67: add    rax,0x10
    0x2798d6b: mov    QWORD PTR [rdi],rax
    0x2798d6e: ret
    */
    throw "TODO: reconstruct 0x2798d60";
}
// XP2 pending 0x2797930
void GameCore::Cache::Lua::IMap::Register(lua_State * L) {
    /* XP2 assembly
    0x2797930: push   r15
    0x2797932: push   r14
    0x2797934: push   rbx
    0x2797935: mov    r14,rdi
    0x2797938: mov    r15,QWORD PTR [rip+0x13889d1]        # 3b20310 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::ms_pkInitializer-0xe2890>
    0x279793f: cmp    QWORD PTR [r15],0x0
    0x2797943: jne    279798d
    0x2797945: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279794a: lea    rdx,[rip+0x778043]        # 2f0f994 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x54>
    0x2797951: mov    edi,0x8
    0x2797956: mov    ecx,0x23
    0x279795b: mov    r8d,0x33
    0x2797961: xor    r9d,r9d
    0x2797964: mov    esi,eax
    0x2797966: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279796b: mov    rbx,rax
    0x279796e: mov    QWORD PTR [rbx],0x0
    0x2797975: mov    rdi,rbx
    0x2797978: call   1ee50b0 <GameCore::Cache::Lua::IMap::IMap()@plt>
    0x279797d: mov    rdi,QWORD PTR [r15]
    0x2797980: mov    QWORD PTR [r15],rbx
    0x2797983: test   rdi,rdi
    0x2797986: je     279798d
    0x2797988: call   1e79f60 <operator delete(void*)@plt>
    0x279798d: mov    rdi,r14
    0x2797990: pop    rbx
    0x2797991: pop    r14
    0x2797993: pop    r15
    0x2797995: jmp    1f63410 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2797930";
}
// XP2 pending 0x27997a0
const char * GameCore::Cache::Lua::IMap::GetInstanceName() {
    /* XP2 assembly
    0x27997a0: lea    rax,[rip+0x6915c9]        # 2e2ad70 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xc0>
    0x27997a7: ret
    */
    throw "TODO: reconstruct 0x27997a0";
}
// XP2 pending 0x27979a0
GameCore::Cache::Map::Instance * GameCore::Cache::Lua::IMap::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27979a0: push   rax
    0x27979a1: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27979a6: pop    rcx
    0x27979a7: ret
    */
    throw "TODO: reconstruct 0x27979a0";
}
// XP2 pending 0x27979b0
void GameCore::Cache::Lua::IMap::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27979b0: push   rbx
    0x27979b1: mov    rbx,rsi
    0x27979b4: mov    rsi,QWORD PTR [rip+0x137454d]        # 3b0bf08 <GameCore::Cache::Lua::IMap::lGetGridSize(lua_State*)+0x13742e8>
    0x27979bb: lea    rdx,[rip+0x778023]        # 2f0f9e5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xa5>
    0x27979c2: mov    rdi,rbx
    0x27979c5: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27979ca: mov    rsi,QWORD PTR [rip+0x13897c7]        # 3b21198 <GameCore::Cache::Lua::IMap::lGetPlotCount(lua_State*)+0x1389528>
    0x27979d1: lea    rdx,[rip+0x7e8e2a]        # 2f80802 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x42>
    0x27979d8: mov    rdi,rbx
    0x27979db: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27979e0: mov    rsi,QWORD PTR [rip+0x13723d9]        # 3b09dc0 <GameCore::Cache::Lua::IMap::lGetResourceCount(lua_State*)+0x1372120>
    0x27979e7: lea    rdx,[rip+0x7e8e66]        # 2f80854 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x94>
    0x27979ee: mov    rdi,rbx
    0x27979f1: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27979f6: mov    rsi,QWORD PTR [rip+0x1384d33]        # 3b1c730 <GameCore::Cache::Lua::IMap::lGetLandResourceCount(lua_State*)+0x1384a50>
    0x27979fd: lea    rdx,[rip+0x777fed]        # 2f0f9f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xb1>
    0x2797a04: mov    rdi,rbx
    0x2797a07: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a0c: mov    rsi,QWORD PTR [rip+0x137e0fd]        # 3b15b10 <GameCore::Cache::Lua::IMap::lGetFeatureCount(lua_State*)+0x137ddf0>
    0x2797a13: lea    rdx,[rip+0x7e9b30]        # 2f8154a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd8a>
    0x2797a1a: mov    rdi,rbx
    0x2797a1d: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a22: mov    rsi,QWORD PTR [rip+0x1388e87]        # 3b208b0 <GameCore::Cache::Lua::IMap::lGetPlot(lua_State*)+0x1388b50>
    0x2797a29: lea    rdx,[rip+0x7e36e8]        # 2f7b118 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x348>
    0x2797a30: mov    rdi,rbx
    0x2797a33: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a38: mov    rsi,QWORD PTR [rip+0x1374f59]        # 3b0c998 <GameCore::Cache::Lua::IMap::lGetPlotByIndex(lua_State*)+0x1374ba8>
    0x2797a3f: lea    rdx,[rip+0x777fc0]        # 2f0fa06 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xc6>
    0x2797a46: mov    rdi,rbx
    0x2797a49: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a4e: mov    rsi,QWORD PTR [rip+0x1372743]        # 3b0a198 <GameCore::Cache::Lua::IMap::lGetPlotXY(lua_State*)+0x1372358>
    0x2797a55: lea    rdx,[rip+0x777fb9]        # 2f0fa15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xd5>
    0x2797a5c: mov    rdi,rbx
    0x2797a5f: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a64: mov    rsi,QWORD PTR [rip+0x138517d]        # 3b1cbe8 <GameCore::Cache::Lua::IMap::lGetPlotIndex(lua_State*)+0x1384cd8>
    0x2797a6b: lea    rdx,[rip+0x777fad]        # 2f0fa1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xdf>
    0x2797a72: mov    rdi,rbx
    0x2797a75: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a7a: mov    rsi,QWORD PTR [rip+0x1378cb7]        # 3b10738 <GameCore::Cache::Lua::IMap::lGetPlotLocation(lua_State*)+0x13787e8>
    0x2797a81: lea    rdx,[rip+0x777fa4]        # 2f0fa2c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xec>
    0x2797a88: mov    rdi,rbx
    0x2797a8b: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797a90: mov    rsi,QWORD PTR [rip+0x13725c1]        # 3b0a058 <GameCore::Cache::Lua::IMap::lGetLandPlotCount(lua_State*)+0x1371298>
    0x2797a97: lea    rdx,[rip+0x777f9e]        # 2f0fa3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0xfc>
    0x2797a9e: mov    rdi,rbx
    0x2797aa1: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797aa6: mov    rsi,QWORD PTR [rip+0x136fe83]        # 3b07930 <GameCore::Cache::Lua::IMap::lGetMapSize(lua_State*)+0x136f980>
    0x2797aad: lea    rdx,[rip+0x777f99]        # 2f0fa4d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x10d>
    0x2797ab4: mov    rdi,rbx
    0x2797ab7: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797abc: mov    rsi,QWORD PTR [rip+0x13849b5]        # 3b1c478 <GameCore::Cache::Lua::IMap::lIsPlot(lua_State*)+0x1384498>
    0x2797ac3: lea    rdx,[rip+0x777f8e]        # 2f0fa58 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x118>
    0x2797aca: mov    rdi,rbx
    0x2797acd: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797ad2: mov    rsi,QWORD PTR [rip+0x136e13f]        # 3b05c18 <GameCore::Cache::Lua::IMap::lIsWrapX(lua_State*)+0x136dbb8>
    0x2797ad9: lea    rdx,[rip+0x777f7f]        # 2f0fa5f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x11f>
    0x2797ae0: mov    rdi,rbx
    0x2797ae3: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797ae8: mov    rsi,QWORD PTR [rip+0x13886e1]        # 3b201d0 <GameCore::Cache::Lua::IMap::lIsWrapY(lua_State*)+0x1388140>
    0x2797aef: lea    rdx,[rip+0x777f71]        # 2f0fa67 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x127>
    0x2797af6: mov    rdi,rbx
    0x2797af9: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797afe: mov    rsi,QWORD PTR [rip+0x137a773]        # 3b12278 <GameCore::Cache::Lua::IMap::lGetMaxPlotDistance(lua_State*)+0x137a1b8>
    0x2797b05: lea    rdx,[rip+0x777f63]        # 2f0fa6f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x12f>
    0x2797b0c: mov    rdi,rbx
    0x2797b0f: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b14: mov    rsi,QWORD PTR [rip+0x1388c3d]        # 3b20758 <GameCore::Cache::Lua::IMap::lGetPlotDistance(lua_State*)+0x1388668>
    0x2797b1b: lea    rdx,[rip+0x777f60]        # 2f0fa82 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x142>
    0x2797b22: mov    rdi,rbx
    0x2797b25: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b2a: mov    rsi,QWORD PTR [rip+0x137a84f]        # 3b12380 <GameCore::Cache::Lua::IMap::lGetPlotXYWithRangeCheck(lua_State*)+0x137a210>
    0x2797b31: lea    rdx,[rip+0x777f5a]        # 2f0fa92 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x152>
    0x2797b38: mov    rdi,rbx
    0x2797b3b: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b40: mov    rsi,QWORD PTR [rip+0x1382bc1]        # 3b1a708 <GameCore::Cache::Lua::IMap::lGetAdjacentPlot(lua_State*)+0x13824d8>
    0x2797b47: lea    rdx,[rip+0x777f5c]        # 2f0faaa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x16a>
    0x2797b4e: mov    rdi,rbx
    0x2797b51: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b56: mov    rsi,QWORD PTR [rip+0x1383053]        # 3b1abb0 <GameCore::Cache::Lua::IMap::lGetAdjacentPlots(lua_State*)+0x1382910>
    0x2797b5d: lea    rdx,[rip+0x777f56]        # 2f0faba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x17a>
    0x2797b64: mov    rdi,rbx
    0x2797b67: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b6c: mov    rsi,QWORD PTR [rip+0x1381645]        # 3b191b8 <GameCore::Cache::Lua::IMap::lGetNeighborPlots(lua_State*)+0x1380e78>
    0x2797b73: lea    rdx,[rip+0x777f51]        # 2f0facb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x18b>
    0x2797b7a: mov    rdi,rbx
    0x2797b7d: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b82: mov    rsi,QWORD PTR [rip+0x13887d7]        # 3b20360 <GameCore::Cache::Lua::IMap::lGetCityPlots(lua_State*)+0x1387f60>
    0x2797b89: lea    rdx,[rip+0x777f4c]        # 2f0fadc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x19c>
    0x2797b90: mov    rdi,rbx
    0x2797b93: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797b98: mov    rsi,QWORD PTR [rip+0x137af91]        # 3b12b30 <GameCore::Cache::Lua::IMap::lGetContinentsInUse(lua_State*)+0x137a700>
    0x2797b9f: lea    rdx,[rip+0x777f43]        # 2f0fae9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x1a9>
    0x2797ba6: mov    rdi,rbx
    0x2797ba9: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797bae: mov    rsi,QWORD PTR [rip+0x1388543]        # 3b200f8 <GameCore::Cache::Lua::IMap::lGetContinentPlots(lua_State*)+0x1387bf8>
    0x2797bb5: lea    rdx,[rip+0x7f0211]        # 2f87dcd <GameSummaryRepository_CurrentVersion+0x75d>
    0x2797bbc: mov    rdi,rbx
    0x2797bbf: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797bc4: mov    rsi,QWORD PTR [rip+0x13838e5]        # 3b1b4b0 <GameCore::Cache::Lua::IMap::lGetContinentPlotsWaterAvailability(lua_State*)+0x1382f00>
    0x2797bcb: lea    rdx,[rip+0x777f2a]        # 2f0fafc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x1bc>
    0x2797bd2: mov    rdi,rbx
    0x2797bd5: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797bda: mov    rsi,QWORD PTR [rip+0x137835f]        # 3b0ff40 <GameCore::Cache::Lua::IMap::lGetContinentPlotsAppeal(lua_State*)+0x1377720>
    0x2797be1: lea    rdx,[rip+0x777f37]        # 2f0fb1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x1df>
    0x2797be8: mov    rdi,rbx
    0x2797beb: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797bf0: mov    rsi,QWORD PTR [rip+0x13819f9]        # 3b195f0 <GameCore::Cache::Lua::IMap::lGetVisibleContinentPlots(lua_State*)+0x1380b70>
    0x2797bf7: lea    rdx,[rip+0x777f39]        # 2f0fb37 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x1f7>
    0x2797bfe: mov    rdi,rbx
    0x2797c01: call   1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2797c06: mov    rsi,QWORD PTR [rip+0x13827db]        # 3b1a3e8 <GameCore::Cache::Lua::IMap::lGetUnitsAt(lua_State*)+0x1381828>
    0x2797c0d: lea    rdx,[rip+0x777f3c]        # 2f0fb50 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>+0x210>
    0x2797c14: mov    rdi,rbx
    0x2797c17: pop    rbx
    0x2797c18: jmp    1fb7a50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27979b0";
}
// XP2 pending 0x2797c70
int32 GameCore::Cache::Lua::IMap::lGetPlotCount(lua_State * L) {
    /* XP2 assembly
    0x2797c70: push   rbx
    0x2797c71: mov    rbx,rdi
    0x2797c74: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797c79: mov    rdi,rax
    0x2797c7c: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2797c81: mov    rdi,rbx
    0x2797c84: mov    esi,eax
    0x2797c86: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797c8b: mov    eax,0x1
    0x2797c90: pop    rbx
    0x2797c91: ret
    */
    throw "TODO: reconstruct 0x2797c70";
}
// XP2 pending 0x2797ca0
int32 GameCore::Cache::Lua::IMap::lGetResourceCount(lua_State * L) {
    /* XP2 assembly
    0x2797ca0: push   rbp
    0x2797ca1: push   rbx
    0x2797ca2: push   rax
    0x2797ca3: mov    rbx,rdi
    0x2797ca6: mov    esi,0x1
    0x2797cab: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2797cb0: mov    ebp,eax
    0x2797cb2: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797cb7: mov    rcx,QWORD PTR [rax]
    0x2797cba: mov    rdi,rax
    0x2797cbd: mov    esi,ebp
    0x2797cbf: call   QWORD PTR [rcx+0x130]
    0x2797cc5: mov    rdi,rbx
    0x2797cc8: mov    esi,eax
    0x2797cca: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797ccf: mov    eax,0x1
    0x2797cd4: add    rsp,0x8
    0x2797cd8: pop    rbx
    0x2797cd9: pop    rbp
    0x2797cda: ret
    */
    throw "TODO: reconstruct 0x2797ca0";
}
// XP2 pending 0x2797ce0
int32 GameCore::Cache::Lua::IMap::lGetLandResourceCount(lua_State * L) {
    /* XP2 assembly
    0x2797ce0: push   rbp
    0x2797ce1: push   rbx
    0x2797ce2: push   rax
    0x2797ce3: mov    rbx,rdi
    0x2797ce6: mov    esi,0x1
    0x2797ceb: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2797cf0: mov    ebp,eax
    0x2797cf2: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797cf7: mov    rcx,QWORD PTR [rax]
    0x2797cfa: mov    rdi,rax
    0x2797cfd: mov    esi,ebp
    0x2797cff: call   QWORD PTR [rcx+0x138]
    0x2797d05: mov    rdi,rbx
    0x2797d08: mov    esi,eax
    0x2797d0a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797d0f: mov    eax,0x1
    0x2797d14: add    rsp,0x8
    0x2797d18: pop    rbx
    0x2797d19: pop    rbp
    0x2797d1a: ret
    */
    throw "TODO: reconstruct 0x2797ce0";
}
// XP2 pending 0x2797d20
int32 GameCore::Cache::Lua::IMap::lGetFeatureCount(lua_State * L) {
    /* XP2 assembly
    0x2797d20: push   rbp
    0x2797d21: push   rbx
    0x2797d22: push   rax
    0x2797d23: mov    rbx,rdi
    0x2797d26: mov    esi,0x1
    0x2797d2b: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2797d30: mov    ebp,eax
    0x2797d32: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797d37: mov    rcx,QWORD PTR [rax]
    0x2797d3a: mov    rdi,rax
    0x2797d3d: mov    esi,ebp
    0x2797d3f: call   QWORD PTR [rcx+0x140]
    0x2797d45: mov    rdi,rbx
    0x2797d48: mov    esi,eax
    0x2797d4a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797d4f: mov    eax,0x1
    0x2797d54: add    rsp,0x8
    0x2797d58: pop    rbx
    0x2797d59: pop    rbp
    0x2797d5a: ret
    */
    throw "TODO: reconstruct 0x2797d20";
}
// XP2 pending 0x2797d60
int32 GameCore::Cache::Lua::IMap::lGetPlot(lua_State * L) {
    /* XP2 assembly
    0x2797d60: push   rbp
    0x2797d61: push   r15
    0x2797d63: push   r14
    0x2797d65: push   rbx
    0x2797d66: push   rax
    0x2797d67: mov    rbx,rdi
    0x2797d6a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2797d6f: cmp    eax,0x1
    0x2797d72: jne    2797d95
    0x2797d74: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797d79: mov    rbp,rax
    0x2797d7c: mov    esi,0x1
    0x2797d81: mov    rdi,rbx
    0x2797d84: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797d89: mov    rdi,rbp
    0x2797d8c: mov    esi,eax
    0x2797d8e: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x2797d93: jmp    2797de0
    0x2797d95: mov    ebp,0x1
    0x2797d9a: mov    esi,0x1
    0x2797d9f: mov    rdi,rbx
    0x2797da2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797da7: mov    r14d,eax
    0x2797daa: mov    esi,0x2
    0x2797daf: mov    rdi,rbx
    0x2797db2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797db7: mov    r15d,eax
    0x2797dba: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797dbf: mov    rcx,QWORD PTR [rax]
    0x2797dc2: mov    rdi,rax
    0x2797dc5: mov    esi,r14d
    0x2797dc8: mov    edx,r15d
    0x2797dcb: call   QWORD PTR [rcx+0x68]
    0x2797dce: test   rax,rax
    0x2797dd1: je     2797de0
    0x2797dd3: mov    rdi,rbx
    0x2797dd6: mov    rsi,rax
    0x2797dd9: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2797dde: jmp    2797de2
    0x2797de0: xor    ebp,ebp
    0x2797de2: mov    eax,ebp
    0x2797de4: add    rsp,0x8
    0x2797de8: pop    rbx
    0x2797de9: pop    r14
    0x2797deb: pop    r15
    0x2797ded: pop    rbp
    0x2797dee: ret
    */
    throw "TODO: reconstruct 0x2797d60";
}
// XP2 pending 0x2797df0
int32 GameCore::Cache::Lua::IMap::lGetPlotByIndex(lua_State * L) {
    /* XP2 assembly
    0x2797df0: push   rbp
    0x2797df1: push   r14
    0x2797df3: push   rbx
    0x2797df4: mov    rbx,rdi
    0x2797df7: mov    r14d,0x1
    0x2797dfd: mov    esi,0x1
    0x2797e02: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797e07: mov    ebp,eax
    0x2797e09: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797e0e: mov    rdi,rax
    0x2797e11: mov    esi,ebp
    0x2797e13: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x2797e18: test   rax,rax
    0x2797e1b: je     2797e2a
    0x2797e1d: mov    rdi,rbx
    0x2797e20: mov    rsi,rax
    0x2797e23: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2797e28: jmp    2797e2d
    0x2797e2a: xor    r14d,r14d
    0x2797e2d: mov    eax,r14d
    0x2797e30: pop    rbx
    0x2797e31: pop    r14
    0x2797e33: pop    rbp
    0x2797e34: ret
    */
    throw "TODO: reconstruct 0x2797df0";
}
// XP2 pending 0x2797e40
int32 GameCore::Cache::Lua::IMap::lGetPlotXY(lua_State * L) {
    /* XP2 assembly
    0x2797e40: push   rbp
    0x2797e41: push   r15
    0x2797e43: push   r14
    0x2797e45: push   r13
    0x2797e47: push   r12
    0x2797e49: push   rbx
    0x2797e4a: sub    rsp,0x18
    0x2797e4e: mov    rbx,rdi
    0x2797e51: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2797e56: mov    ebp,eax
    0x2797e58: mov    esi,0x1
    0x2797e5d: mov    rdi,rbx
    0x2797e60: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797e65: mov    r15d,eax
    0x2797e68: mov    esi,0x2
    0x2797e6d: mov    rdi,rbx
    0x2797e70: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797e75: mov    r13d,eax
    0x2797e78: cmp    ebp,0x2
    0x2797e7b: jne    2797e8d
    0x2797e7d: mov    DWORD PTR [rsp+0x4],r15d
    0x2797e82: mov    r12d,r13d
    0x2797e85: xor    r13d,r13d
    0x2797e88: xor    r15d,r15d
    0x2797e8b: jmp    2797eae
    0x2797e8d: mov    esi,0x3
    0x2797e92: mov    rdi,rbx
    0x2797e95: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797e9a: mov    DWORD PTR [rsp+0x4],eax
    0x2797e9e: mov    esi,0x4
    0x2797ea3: mov    rdi,rbx
    0x2797ea6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2797eab: mov    r12d,eax
    0x2797eae: lea    r14,[rsp+0x10]
    0x2797eb3: mov    rdi,r14
    0x2797eb6: mov    esi,r15d
    0x2797eb9: mov    edx,r13d
    0x2797ebc: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2797ec1: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797ec6: mov    rbp,rax
    0x2797ec9: lea    r15,[rsp+0x8]
    0x2797ece: mov    rdi,r15
    0x2797ed1: mov    rsi,r14
    0x2797ed4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2797ed9: mov    rdi,rbp
    0x2797edc: mov    rsi,r15
    0x2797edf: mov    edx,DWORD PTR [rsp+0x4]
    0x2797ee3: mov    ecx,r12d
    0x2797ee6: call   1eec790 <GameCore::Cache::Map::Instance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2797eeb: mov    rdi,rbx
    0x2797eee: mov    rsi,rax
    0x2797ef1: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2797ef6: mov    eax,0x1
    0x2797efb: add    rsp,0x18
    0x2797eff: pop    rbx
    0x2797f00: pop    r12
    0x2797f02: pop    r13
    0x2797f04: pop    r14
    0x2797f06: pop    r15
    0x2797f08: pop    rbp
    0x2797f09: ret
    */
    throw "TODO: reconstruct 0x2797e40";
}
// XP2 pending 0x2797f10
int32 GameCore::Cache::Lua::IMap::lGetPlotIndex(lua_State * L) {
    /* XP2 assembly
    0x2797f10: push   r14
    0x2797f12: push   rbx
    0x2797f13: push   rax
    0x2797f14: mov    r14,rdi
    0x2797f17: xor    ebx,ebx
    0x2797f19: lea    rsi,[rsp+0x4]
    0x2797f1e: mov    edx,0x1
    0x2797f23: xor    ecx,ecx
    0x2797f25: xor    r8d,r8d
    0x2797f28: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2797f2d: test   al,al
    0x2797f2f: je     2797f42
    0x2797f31: mov    esi,DWORD PTR [rsp+0x4]
    0x2797f35: mov    rdi,r14
    0x2797f38: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797f3d: mov    ebx,0x1
    0x2797f42: mov    eax,ebx
    0x2797f44: add    rsp,0x8
    0x2797f48: pop    rbx
    0x2797f49: pop    r14
    0x2797f4b: ret
    */
    throw "TODO: reconstruct 0x2797f10";
}
// XP2 pending 0x2797f50
int32 GameCore::Cache::Lua::IMap::lGetPlotLocation(lua_State * L) {
    /* XP2 assembly
    0x2797f50: push   r15
    0x2797f52: push   r14
    0x2797f54: push   rbx
    0x2797f55: sub    rsp,0x10
    0x2797f59: mov    r14,rdi
    0x2797f5c: lea    r15,[rsp+0x8]
    0x2797f61: mov    rdi,r15
    0x2797f64: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2797f69: xor    ebx,ebx
    0x2797f6b: mov    edx,0x1
    0x2797f70: xor    ecx,ecx
    0x2797f72: xor    r8d,r8d
    0x2797f75: mov    rdi,r14
    0x2797f78: mov    rsi,r15
    0x2797f7b: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2797f80: test   al,al
    0x2797f82: je     2797fa1
    0x2797f84: mov    esi,DWORD PTR [rsp+0x8]
    0x2797f88: mov    rdi,r14
    0x2797f8b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797f90: mov    esi,DWORD PTR [rsp+0xc]
    0x2797f94: mov    rdi,r14
    0x2797f97: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797f9c: mov    ebx,0x2
    0x2797fa1: mov    eax,ebx
    0x2797fa3: add    rsp,0x10
    0x2797fa7: pop    rbx
    0x2797fa8: pop    r14
    0x2797faa: pop    r15
    0x2797fac: ret
    */
    throw "TODO: reconstruct 0x2797f50";
}
// XP2 pending 0x2797c20
int32 GameCore::Cache::Lua::IMap::lGetGridSize(lua_State * L) {
    /* XP2 assembly
    0x2797c20: push   rbp
    0x2797c21: push   r14
    0x2797c23: push   rbx
    0x2797c24: mov    r14,rdi
    0x2797c27: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797c2c: mov    rbx,rax
    0x2797c2f: mov    rdi,rbx
    0x2797c32: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2797c37: mov    ebp,eax
    0x2797c39: mov    rdi,rbx
    0x2797c3c: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2797c41: mov    ebx,eax
    0x2797c43: mov    rdi,r14
    0x2797c46: mov    esi,ebp
    0x2797c48: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797c4d: mov    rdi,r14
    0x2797c50: mov    esi,ebx
    0x2797c52: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797c57: mov    eax,0x2
    0x2797c5c: pop    rbx
    0x2797c5d: pop    r14
    0x2797c5f: pop    rbp
    0x2797c60: ret
    */
    throw "TODO: reconstruct 0x2797c20";
}
// XP2 pending 0x2798dc0
int32 GameCore::Cache::Lua::IMap::lGetLandPlotCount(lua_State * L) {
    /* XP2 assembly
    0x2798dc0: mov    esi,0x121
    0x2798dc5: xor    edx,edx
    0x2798dc7: jmp    1ec72d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Map::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2798dc0";
}
// XP2 pending 0x2797fb0
int32 GameCore::Cache::Lua::IMap::lGetMapSize(lua_State * L) {
    /* XP2 assembly
    0x2797fb0: push   rbx
    0x2797fb1: mov    rbx,rdi
    0x2797fb4: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797fb9: mov    rdi,rax
    0x2797fbc: call   1f1c360 <GameCore::Map::IInstance::GetMapSize() const@plt>
    0x2797fc1: mov    rdi,rbx
    0x2797fc4: mov    esi,eax
    0x2797fc6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2797fcb: mov    eax,0x1
    0x2797fd0: pop    rbx
    0x2797fd1: ret
    */
    throw "TODO: reconstruct 0x2797fb0";
}
// XP2 pending 0x2797fe0
int32 GameCore::Cache::Lua::IMap::lIsPlot(lua_State * L) {
    /* XP2 assembly
    0x2797fe0: push   rbp
    0x2797fe1: push   r14
    0x2797fe3: push   rbx
    0x2797fe4: mov    rbx,rdi
    0x2797fe7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2797fec: cmp    eax,0x1
    0x2797fef: jne    2798012
    0x2797ff1: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2797ff6: mov    r14,rax
    0x2797ff9: mov    esi,0x1
    0x2797ffe: mov    rdi,rbx
    0x2798001: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798006: mov    rdi,r14
    0x2798009: mov    esi,eax
    0x279800b: call   1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    0x2798010: jmp    2798043
    0x2798012: mov    esi,0x1
    0x2798017: mov    rdi,rbx
    0x279801a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279801f: mov    r14d,eax
    0x2798022: mov    esi,0x2
    0x2798027: mov    rdi,rbx
    0x279802a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279802f: mov    ebp,eax
    0x2798031: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798036: mov    rdi,rax
    0x2798039: mov    esi,r14d
    0x279803c: mov    edx,ebp
    0x279803e: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x2798043: movzx  esi,al
    0x2798046: mov    rdi,rbx
    0x2798049: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279804e: mov    eax,0x1
    0x2798053: pop    rbx
    0x2798054: pop    r14
    0x2798056: pop    rbp
    0x2798057: ret
    */
    throw "TODO: reconstruct 0x2797fe0";
}
// XP2 pending 0x2798060
int32 GameCore::Cache::Lua::IMap::lIsWrapX(lua_State * L) {
    /* XP2 assembly
    0x2798060: push   rbx
    0x2798061: mov    rbx,rdi
    0x2798064: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798069: mov    rdi,rax
    0x279806c: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2798071: movzx  esi,al
    0x2798074: mov    rdi,rbx
    0x2798077: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279807c: mov    eax,0x1
    0x2798081: pop    rbx
    0x2798082: ret
    */
    throw "TODO: reconstruct 0x2798060";
}
// XP2 pending 0x2798090
int32 GameCore::Cache::Lua::IMap::lIsWrapY(lua_State * L) {
    /* XP2 assembly
    0x2798090: push   rbx
    0x2798091: mov    rbx,rdi
    0x2798094: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798099: mov    rdi,rax
    0x279809c: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x27980a1: movzx  esi,al
    0x27980a4: mov    rdi,rbx
    0x27980a7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27980ac: mov    eax,0x1
    0x27980b1: pop    rbx
    0x27980b2: ret
    */
    throw "TODO: reconstruct 0x2798090";
}
// XP2 pending 0x27980c0
int32 GameCore::Cache::Lua::IMap::lGetMaxPlotDistance(lua_State * L) {
    /* XP2 assembly
    0x27980c0: push   rbx
    0x27980c1: mov    rbx,rdi
    0x27980c4: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27980c9: mov    rdi,rax
    0x27980cc: call   1e4a080 <GameCore::Map::IInstance::GetMaxPlotDistance() const@plt>
    0x27980d1: mov    rdi,rbx
    0x27980d4: mov    esi,eax
    0x27980d6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27980db: mov    eax,0x1
    0x27980e0: pop    rbx
    0x27980e1: ret
    */
    throw "TODO: reconstruct 0x27980c0";
}
// XP2 pending 0x27980f0
int32 GameCore::Cache::Lua::IMap::lGetPlotDistance(lua_State * L) {
    /* XP2 assembly
    0x27980f0: push   rbp
    0x27980f1: push   r15
    0x27980f3: push   r14
    0x27980f5: push   r12
    0x27980f7: push   rbx
    0x27980f8: mov    rbx,rdi
    0x27980fb: mov    esi,0x1
    0x2798100: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798105: mov    r14d,eax
    0x2798108: mov    esi,0x2
    0x279810d: mov    rdi,rbx
    0x2798110: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798115: mov    r15d,eax
    0x2798118: mov    esi,0x3
    0x279811d: mov    rdi,rbx
    0x2798120: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798125: mov    r12d,eax
    0x2798128: mov    esi,0x4
    0x279812d: mov    rdi,rbx
    0x2798130: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798135: mov    ebp,eax
    0x2798137: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x279813c: mov    rdi,rax
    0x279813f: mov    esi,r14d
    0x2798142: mov    edx,r15d
    0x2798145: mov    ecx,r12d
    0x2798148: mov    r8d,ebp
    0x279814b: call   1eb8a80 <GameCore::Map::IInstance::GetPlotDistance(int, int, int, int) const@plt>
    0x2798150: mov    rdi,rbx
    0x2798153: mov    esi,eax
    0x2798155: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279815a: mov    eax,0x1
    0x279815f: pop    rbx
    0x2798160: pop    r12
    0x2798162: pop    r14
    0x2798164: pop    r15
    0x2798166: pop    rbp
    0x2798167: ret
    */
    throw "TODO: reconstruct 0x27980f0";
}
// XP2 pending 0x2798170
int32 GameCore::Cache::Lua::IMap::lGetPlotXYWithRangeCheck(lua_State * L) {
    /* XP2 assembly
    0x2798170: push   rbp
    0x2798171: push   r15
    0x2798173: push   r14
    0x2798175: push   r13
    0x2798177: push   r12
    0x2798179: push   rbx
    0x279817a: sub    rsp,0x18
    0x279817e: mov    rbx,rdi
    0x2798181: mov    esi,0x1
    0x2798186: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279818b: mov    ebp,eax
    0x279818d: mov    esi,0x2
    0x2798192: mov    rdi,rbx
    0x2798195: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279819a: mov    r13d,eax
    0x279819d: mov    esi,0x3
    0x27981a2: mov    rdi,rbx
    0x27981a5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27981aa: mov    DWORD PTR [rsp+0x4],eax
    0x27981ae: mov    esi,0x4
    0x27981b3: mov    rdi,rbx
    0x27981b6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27981bb: mov    r12d,eax
    0x27981be: mov    esi,0x5
    0x27981c3: mov    rdi,rbx
    0x27981c6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27981cb: mov    r15d,eax
    0x27981ce: lea    r14,[rsp+0x10]
    0x27981d3: mov    rdi,r14
    0x27981d6: mov    esi,ebp
    0x27981d8: mov    edx,r13d
    0x27981db: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x27981e0: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27981e5: mov    rbp,rax
    0x27981e8: lea    r13,[rsp+0x8]
    0x27981ed: mov    rdi,r13
    0x27981f0: mov    rsi,r14
    0x27981f3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x27981f8: mov    rdi,rbp
    0x27981fb: mov    rsi,r13
    0x27981fe: mov    edx,DWORD PTR [rsp+0x4]
    0x2798202: mov    ecx,r12d
    0x2798205: mov    r8d,r15d
    0x2798208: call   1eec2c0 <GameCore::Cache::Map::Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x279820d: mov    rdi,rbx
    0x2798210: mov    rsi,rax
    0x2798213: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2798218: mov    eax,0x1
    0x279821d: add    rsp,0x18
    0x2798221: pop    rbx
    0x2798222: pop    r12
    0x2798224: pop    r13
    0x2798226: pop    r14
    0x2798228: pop    r15
    0x279822a: pop    rbp
    0x279822b: ret
    */
    throw "TODO: reconstruct 0x2798170";
}
// XP2 pending 0x2798400
int32 GameCore::Cache::Lua::IMap::lGetCityPlots(lua_State * L) {
    /* XP2 assembly
    0x2798400: push   rbx
    0x2798401: mov    rbx,rdi
    0x2798404: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798409: mov    rdi,rax
    0x279840c: call   1e32ae0 <GameCore::Cache::Map::Instance::GetCityPlots() const@plt>
    0x2798411: mov    rdi,rbx
    0x2798414: mov    rsi,rax
    0x2798417: call   1f2b800 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>::Push(lua_State*, GameCore::Cache::Map::CityPlots*)@plt>
    0x279841c: mov    eax,0x1
    0x2798421: pop    rbx
    0x2798422: ret
    */
    throw "TODO: reconstruct 0x2798400";
}
// XP2 pending 0x2798230
int32 GameCore::Cache::Lua::IMap::lGetAdjacentPlot(lua_State * L) {
    /* XP2 assembly
    0x2798230: push   rbp
    0x2798231: push   r15
    0x2798233: push   r14
    0x2798235: push   rbx
    0x2798236: push   rax
    0x2798237: mov    rbx,rdi
    0x279823a: mov    esi,0x1
    0x279823f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798244: mov    r14d,eax
    0x2798247: mov    esi,0x2
    0x279824c: mov    rdi,rbx
    0x279824f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798254: mov    r15d,eax
    0x2798257: mov    esi,0x3
    0x279825c: mov    rdi,rbx
    0x279825f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798264: mov    ebp,eax
    0x2798266: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x279826b: mov    rdi,rax
    0x279826e: mov    esi,r14d
    0x2798271: mov    edx,r15d
    0x2798274: mov    ecx,ebp
    0x2798276: call   1e262a0 <GameCore::Cache::Map::Instance::GetAdjacentPlot(int, int, GameCore::DirectionTypes) const@plt>
    0x279827b: mov    rdi,rbx
    0x279827e: mov    rsi,rax
    0x2798281: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2798286: mov    eax,0x1
    0x279828b: add    rsp,0x8
    0x279828f: pop    rbx
    0x2798290: pop    r14
    0x2798292: pop    r15
    0x2798294: pop    rbp
    0x2798295: ret
    */
    throw "TODO: reconstruct 0x2798230";
}
// XP2 pending 0x27982a0
int32 GameCore::Cache::Lua::IMap::lGetAdjacentPlots(lua_State * L) {
    /* XP2 assembly
    0x27982a0: push   rbp
    0x27982a1: push   r15
    0x27982a3: push   r14
    0x27982a5: push   r12
    0x27982a7: push   rbx
    0x27982a8: mov    r14,rdi
    0x27982ab: mov    ebx,0x1
    0x27982b0: mov    esi,0x1
    0x27982b5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27982ba: mov    r15d,eax
    0x27982bd: mov    esi,0x2
    0x27982c2: mov    rdi,r14
    0x27982c5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27982ca: mov    r12d,eax
    0x27982cd: mov    esi,0x6
    0x27982d2: xor    edx,edx
    0x27982d4: mov    rdi,r14
    0x27982d7: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27982dc: nop    DWORD PTR [rax+0x0]
    0x27982e0: lea    ebp,[rbx-0x1]
    0x27982e3: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27982e8: mov    rdi,rax
    0x27982eb: mov    esi,r15d
    0x27982ee: mov    edx,r12d
    0x27982f1: mov    ecx,ebp
    0x27982f3: call   1e262a0 <GameCore::Cache::Map::Instance::GetAdjacentPlot(int, int, GameCore::DirectionTypes) const@plt>
    0x27982f8: mov    rdi,r14
    0x27982fb: test   rax,rax
    0x27982fe: je     2798310
    0x2798300: mov    rsi,rax
    0x2798303: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2798308: jmp    2798315
    0x279830a: nop    WORD PTR [rax+rax*1+0x0]
    0x2798310: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2798315: lea    ebp,[rbx+0x1]
    0x2798318: mov    esi,0xfffffffe
    0x279831d: mov    rdi,r14
    0x2798320: mov    edx,ebx
    0x2798322: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2798327: mov    ebx,ebp
    0x2798329: cmp    ebp,0x7
    0x279832c: jne    27982e0
    0x279832e: mov    eax,0x1
    0x2798333: pop    rbx
    0x2798334: pop    r12
    0x2798336: pop    r14
    0x2798338: pop    r15
    0x279833a: pop    rbp
    0x279833b: ret
    */
    throw "TODO: reconstruct 0x27982a0";
}
// XP2 pending 0x2798340
int32 GameCore::Cache::Lua::IMap::lGetNeighborPlots(lua_State * L) {
    /* XP2 assembly
    0x2798340: push   rbp
    0x2798341: push   r15
    0x2798343: push   r14
    0x2798345: push   r13
    0x2798347: push   r12
    0x2798349: push   rbx
    0x279834a: sub    rsp,0x48
    0x279834e: mov    rbx,rdi
    0x2798351: mov    esi,0x1
    0x2798356: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279835b: mov    r14d,eax
    0x279835e: mov    esi,0x2
    0x2798363: mov    rdi,rbx
    0x2798366: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279836b: mov    r15d,eax
    0x279836e: mov    esi,0x3
    0x2798373: mov    rdi,rbx
    0x2798376: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279837b: mov    r12d,eax
    0x279837e: xor    esi,esi
    0x2798380: xor    edx,edx
    0x2798382: mov    rdi,rbx
    0x2798385: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279838a: mov    DWORD PTR [rsp+0xc],0x1
    0x2798392: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798397: mov    rbp,rax
    0x279839a: lea    r13,[rsp+0x10]
    0x279839f: lea    rdx,[rsp+0xc]
    0x27983a4: mov    rdi,r13
    0x27983a7: mov    rsi,rbx
    0x27983aa: call   2798c40 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Cache::Lua::IMap::lGetNeighborPlots(lua_State*)::$_0, void>(GameCore::Cache::Lua::IMap::lGetNeighborPlots(lua_State*)::$_0)>
    0x27983af: mov    rdi,rbp
    0x27983b2: mov    esi,r14d
    0x27983b5: mov    edx,r15d
    0x27983b8: mov    ecx,r12d
    0x27983bb: mov    r8,r13
    0x27983be: call   1e1b8d0 <GameCore::Map::IInstance::IterateNeighbors(int, int, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x27983c3: lea    rdi,[rsp+0x10]
    0x27983c8: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x27983cd: mov    eax,0x1
    0x27983d2: add    rsp,0x48
    0x27983d6: pop    rbx
    0x27983d7: pop    r12
    0x27983d9: pop    r13
    0x27983db: pop    r14
    0x27983dd: pop    r15
    0x27983df: pop    rbp
    0x27983e0: ret
    0x27983e1: mov    rbx,rax
    0x27983e4: lea    rdi,[rsp+0x10]
    0x27983e9: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x27983ee: mov    rdi,rbx
    0x27983f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2798340";
}
// XP2 pending 0x2798430
int32 GameCore::Cache::Lua::IMap::lGetContinentsInUse(lua_State * L) {
    /* XP2 assembly
    0x2798430: push   rbp
    0x2798431: push   r15
    0x2798433: push   r14
    0x2798435: push   r13
    0x2798437: push   r12
    0x2798439: push   rbx
    0x279843a: push   rax
    0x279843b: mov    r15,rdi
    0x279843e: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2798443: mov    rdi,rax
    0x2798446: call   1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x279844b: mov    r14d,eax
    0x279844e: xor    ebp,ebp
    0x2798450: xor    edx,edx
    0x2798452: mov    rdi,r15
    0x2798455: mov    esi,r14d
    0x2798458: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279845d: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798462: mov    rdi,rax
    0x2798465: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x279846a: mov    r12d,eax
    0x279846d: test   r14d,r14d
    0x2798470: jle    27984df
    0x2798472: mov    r13d,0x1
    0x2798478: nop    DWORD PTR [rax+rax*1+0x0]
    0x2798480: test   r12d,r12d
    0x2798483: jle    27984d7
    0x2798485: xor    ebx,ebx
    0x2798487: nop    WORD PTR [rax+rax*1+0x0]
    0x2798490: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798495: mov    rdi,rax
    0x2798498: mov    esi,ebx
    0x279849a: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x279849f: mov    rdi,rax
    0x27984a2: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x27984a7: cmp    eax,ebp
    0x27984a9: jne    27984cf
    0x27984ab: mov    rdi,r15
    0x27984ae: mov    esi,ebp
    0x27984b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27984b5: lea    ebx,[r13+0x1]
    0x27984b9: mov    esi,0xfffffffe
    0x27984be: mov    rdi,r15
    0x27984c1: mov    edx,r13d
    0x27984c4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27984c9: mov    r13d,ebx
    0x27984cc: mov    ebx,r12d
    0x27984cf: add    ebx,0x1
    0x27984d2: cmp    ebx,r12d
    0x27984d5: jl     2798490
    0x27984d7: add    ebp,0x1
    0x27984da: cmp    ebp,r14d
    0x27984dd: jne    2798480
    0x27984df: mov    eax,0x1
    0x27984e4: add    rsp,0x8
    0x27984e8: pop    rbx
    0x27984e9: pop    r12
    0x27984eb: pop    r13
    0x27984ed: pop    r14
    0x27984ef: pop    r15
    0x27984f1: pop    rbp
    0x27984f2: ret
    */
    throw "TODO: reconstruct 0x2798430";
}
// XP2 pending 0x2798500
int32 GameCore::Cache::Lua::IMap::lGetContinentPlots(lua_State * L) {
    /* XP2 assembly
    0x2798500: push   rbp
    0x2798501: push   r15
    0x2798503: push   r14
    0x2798505: push   r13
    0x2798507: push   r12
    0x2798509: push   rbx
    0x279850a: push   rax
    0x279850b: mov    r14,rdi
    0x279850e: mov    r13d,0x1
    0x2798514: mov    esi,0x1
    0x2798519: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279851e: mov    r15d,eax
    0x2798521: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798526: mov    rdi,rax
    0x2798529: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x279852e: mov    r12d,eax
    0x2798531: xor    ebp,ebp
    0x2798533: xor    edx,edx
    0x2798535: mov    rdi,r14
    0x2798538: mov    esi,r12d
    0x279853b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798540: test   r12d,r12d
    0x2798543: jle    2798595
    0x2798545: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2798550: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798555: mov    rdi,rax
    0x2798558: mov    esi,ebp
    0x279855a: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x279855f: mov    rdi,rax
    0x2798562: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2798567: cmp    eax,r15d
    0x279856a: jne    279858d
    0x279856c: mov    rdi,r14
    0x279856f: mov    esi,ebp
    0x2798571: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2798576: lea    ebx,[r13+0x1]
    0x279857a: mov    esi,0xfffffffe
    0x279857f: mov    rdi,r14
    0x2798582: mov    edx,r13d
    0x2798585: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279858a: mov    r13d,ebx
    0x279858d: add    ebp,0x1
    0x2798590: cmp    r12d,ebp
    0x2798593: jne    2798550
    0x2798595: mov    eax,0x1
    0x279859a: add    rsp,0x8
    0x279859e: pop    rbx
    0x279859f: pop    r12
    0x27985a1: pop    r13
    0x27985a3: pop    r14
    0x27985a5: pop    r15
    0x27985a7: pop    rbp
    0x27985a8: ret
    */
    throw "TODO: reconstruct 0x2798500";
}
// XP2 pending 0x27985b0
int32 GameCore::Cache::Lua::IMap::lGetContinentPlotsWaterAvailability(lua_State * L) {
    /* XP2 assembly
    0x27985b0: push   rbp
    0x27985b1: push   r15
    0x27985b3: push   r14
    0x27985b5: push   r13
    0x27985b7: push   r12
    0x27985b9: push   rbx
    0x27985ba: sub    rsp,0x38
    0x27985be: mov    rbx,rdi
    0x27985c1: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x27985c6: mov    rdi,rax
    0x27985c9: call   1e2a6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::GetCount() const@plt>
    0x27985ce: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27985d3: mov    rdi,rax
    0x27985d6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x27985db: mov    r14d,eax
    0x27985de: call   1f4e460 <GameCore::Cache::Context::GetLocalPlayer()@plt>
    0x27985e3: mov    ebp,eax
    0x27985e5: test   ebp,ebp
    0x27985e7: js     279880d
    0x27985ed: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27985f2: mov    rdi,rax
    0x27985f5: mov    DWORD PTR [rsp+0xc],ebp
    0x27985f9: mov    esi,ebp
    0x27985fb: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2798600: mov    r12,rax
    0x2798603: xor    ebp,ebp
    0x2798605: xor    edx,edx
    0x2798607: mov    rdi,rbx
    0x279860a: mov    esi,r14d
    0x279860d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798612: xor    edx,edx
    0x2798614: mov    rdi,rbx
    0x2798617: mov    esi,r14d
    0x279861a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279861f: xor    edx,edx
    0x2798621: mov    rdi,rbx
    0x2798624: mov    esi,r14d
    0x2798627: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279862c: xor    edx,edx
    0x279862e: mov    QWORD PTR [rsp+0x10],rbx
    0x2798633: mov    rdi,rbx
    0x2798636: mov    esi,r14d
    0x2798639: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279863e: test   r14d,r14d
    0x2798641: mov    ebx,r14d
    0x2798644: jle    2798806
    0x279864a: mov    eax,0x1
    0x279864f: mov    QWORD PTR [rsp+0x20],rax
    0x2798654: mov    eax,0x1
    0x2798659: mov    QWORD PTR [rsp+0x18],rax
    0x279865e: mov    eax,0x1
    0x2798663: mov    QWORD PTR [rsp+0x30],rax
    0x2798668: mov    eax,0x1
    0x279866d: mov    QWORD PTR [rsp+0x28],rax
    0x2798672: mov    DWORD PTR [rsp+0x8],ebx
    0x2798676: cs nop WORD PTR [rax+rax*1+0x0]
    0x2798680: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798685: mov    rdi,rax
    0x2798688: mov    esi,ebp
    0x279868a: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x279868f: mov    r14,rax
    0x2798692: mov    rdi,r14
    0x2798695: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x279869a: mov    r13d,eax
    0x279869d: mov    rdi,r14
    0x27986a0: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x27986a5: mov    r15d,eax
    0x27986a8: mov    rdi,r12
    0x27986ab: mov    esi,r13d
    0x27986ae: mov    edx,r15d
    0x27986b1: call   1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x27986b6: test   al,al
    0x27986b8: jne    27986d0
    0x27986ba: mov    rdi,r12
    0x27986bd: mov    esi,r13d
    0x27986c0: mov    edx,r15d
    0x27986c3: call   1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x27986c8: test   al,al
    0x27986ca: je     27987fb
    0x27986d0: mov    rdi,r14
    0x27986d3: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x27986d8: test   eax,eax
    0x27986da: js     27987fb
    0x27986e0: mov    rdi,r14
    0x27986e3: call   1f03b60 <GameCore::Cache::Map::Plot::Instance::IsValidFoundLocation() const@plt>
    0x27986e8: test   al,al
    0x27986ea: je     2798730
    0x27986ec: mov    rdi,r14
    0x27986ef: call   1fb9270 <GameCore::Map::Plot::Instance::IsFreshWater() const@plt>
    0x27986f4: test   al,al
    0x27986f6: je     2798795
    0x27986fc: mov    rbx,QWORD PTR [rsp+0x10]
    0x2798701: mov    rdi,rbx
    0x2798704: mov    esi,ebp
    0x2798706: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279870b: mov    rdx,QWORD PTR [rsp+0x28]
    0x2798710: lea    r14d,[rdx+0x1]
    0x2798714: mov    esi,0xfffffffb
    0x2798719: mov    rdi,rbx
    0x279871c: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2798721: mov    eax,r14d
    0x2798724: mov    QWORD PTR [rsp+0x28],rax
    0x2798729: jmp    27987f7
    0x279872e: xchg   ax,ax
    0x2798730: mov    rdi,r14
    0x2798733: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2798738: cmp    eax,DWORD PTR [rsp+0xc]
    0x279873c: jne    2798762
    0x279873e: mov    rdi,r14
    0x2798741: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2798746: mov    ebx,eax
    0x2798748: mov    rdi,r14
    0x279874b: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2798750: mov    edi,DWORD PTR [rsp+0xc]
    0x2798754: mov    esi,ebx
    0x2798756: mov    edx,eax
    0x2798758: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x279875d: cmp    eax,0x1
    0x2798760: je     27986ec
    0x2798762: mov    rbx,QWORD PTR [rsp+0x10]
    0x2798767: mov    rdi,rbx
    0x279876a: mov    esi,ebp
    0x279876c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2798771: mov    rdx,QWORD PTR [rsp+0x30]
    0x2798776: lea    r14d,[rdx+0x1]
    0x279877a: mov    esi,0xfffffffe
    0x279877f: mov    rdi,rbx
    0x2798782: mov    ebx,DWORD PTR [rsp+0x8]
    0x2798786: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x279878b: mov    eax,r14d
    0x279878e: mov    QWORD PTR [rsp+0x30],rax
    0x2798793: jmp    27987fb
    0x2798795: mov    esi,0xffffffff
    0x279879a: mov    rdi,r14
    0x279879d: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x27987a2: mov    r14d,eax
    0x27987a5: mov    rbx,QWORD PTR [rsp+0x10]
    0x27987aa: mov    rdi,rbx
    0x27987ad: mov    esi,ebp
    0x27987af: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27987b4: test   r14b,r14b
    0x27987b7: je     27987d9
    0x27987b9: mov    rdx,QWORD PTR [rsp+0x18]
    0x27987be: lea    r14d,[rdx+0x1]
    0x27987c2: mov    esi,0xfffffffc
    0x27987c7: mov    rdi,rbx
    0x27987ca: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27987cf: mov    eax,r14d
    0x27987d2: mov    QWORD PTR [rsp+0x18],rax
    0x27987d7: jmp    27987f7
    0x27987d9: mov    rdx,QWORD PTR [rsp+0x20]
    0x27987de: lea    r14d,[rdx+0x1]
    0x27987e2: mov    esi,0xfffffffd
    0x27987e7: mov    rdi,rbx
    0x27987ea: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27987ef: mov    eax,r14d
    0x27987f2: mov    QWORD PTR [rsp+0x20],rax
    0x27987f7: mov    ebx,DWORD PTR [rsp+0x8]
    0x27987fb: add    ebp,0x1
    0x27987fe: cmp    ebx,ebp
    0x2798800: jne    2798680
    0x2798806: mov    eax,0x4
    0x279880b: jmp    279880f
    0x279880d: xor    eax,eax
    0x279880f: add    rsp,0x38
    0x2798813: pop    rbx
    0x2798814: pop    r12
    0x2798816: pop    r13
    0x2798818: pop    r14
    0x279881a: pop    r15
    0x279881c: pop    rbp
    0x279881d: ret
    */
    throw "TODO: reconstruct 0x27985b0";
}
// XP2 pending 0x2798820
int32 GameCore::Cache::Lua::IMap::lGetContinentPlotsAppeal(lua_State * L) {
    /* XP2 assembly
    0x2798820: push   rbp
    0x2798821: push   r15
    0x2798823: push   r14
    0x2798825: push   r13
    0x2798827: push   r12
    0x2798829: push   rbx
    0x279882a: sub    rsp,0x38
    0x279882e: mov    rbp,rdi
    0x2798831: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798836: mov    rdi,rax
    0x2798839: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x279883e: mov    r15d,eax
    0x2798841: call   1f4e460 <GameCore::Cache::Context::GetLocalPlayer()@plt>
    0x2798846: mov    ebx,eax
    0x2798848: test   ebx,ebx
    0x279884a: js     2798a63
    0x2798850: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798855: mov    rdi,rax
    0x2798858: mov    esi,ebx
    0x279885a: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x279885f: mov    rbx,rbp
    0x2798862: mov    r14,rax
    0x2798865: xor    ebp,ebp
    0x2798867: xor    edx,edx
    0x2798869: mov    rdi,rbx
    0x279886c: mov    esi,r15d
    0x279886f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798874: xor    edx,edx
    0x2798876: mov    rdi,rbx
    0x2798879: mov    esi,r15d
    0x279887c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798881: xor    edx,edx
    0x2798883: mov    rdi,rbx
    0x2798886: mov    esi,r15d
    0x2798889: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279888e: xor    edx,edx
    0x2798890: mov    rdi,rbx
    0x2798893: mov    esi,r15d
    0x2798896: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x279889b: xor    edx,edx
    0x279889d: mov    QWORD PTR [rsp+0x8],rbx
    0x27988a2: mov    rdi,rbx
    0x27988a5: mov    esi,r15d
    0x27988a8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27988ad: test   r15d,r15d
    0x27988b0: jle    2798a5c
    0x27988b6: mov    eax,0x1
    0x27988bb: mov    QWORD PTR [rsp+0x18],rax
    0x27988c0: mov    eax,0x1
    0x27988c5: mov    QWORD PTR [rsp+0x20],rax
    0x27988ca: mov    eax,0x1
    0x27988cf: mov    QWORD PTR [rsp+0x28],rax
    0x27988d4: mov    eax,0x1
    0x27988d9: mov    QWORD PTR [rsp+0x10],rax
    0x27988de: mov    eax,0x1
    0x27988e3: mov    QWORD PTR [rsp+0x30],rax
    0x27988e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x27988f0: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27988f5: mov    rdi,rax
    0x27988f8: mov    esi,ebp
    0x27988fa: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x27988ff: mov    r13,rax
    0x2798902: mov    rdi,r13
    0x2798905: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x279890a: mov    r12d,eax
    0x279890d: mov    rdi,r13
    0x2798910: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2798915: mov    ebx,eax
    0x2798917: mov    rdi,r14
    0x279891a: mov    esi,r12d
    0x279891d: mov    edx,ebx
    0x279891f: call   1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2798924: test   al,al
    0x2798926: jne    279893d
    0x2798928: mov    rdi,r14
    0x279892b: mov    esi,r12d
    0x279892e: mov    edx,ebx
    0x2798930: call   1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2798935: test   al,al
    0x2798937: je     2798a50
    0x279893d: mov    rdi,r13
    0x2798940: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2798945: test   eax,eax
    0x2798947: js     2798a50
    0x279894d: mov    rax,QWORD PTR [r13+0x0]
    0x2798951: mov    rdi,r13
    0x2798954: call   QWORD PTR [rax+0x30]
    0x2798957: mov    ebx,eax
    0x2798959: cmp    ebx,0x4
    0x279895c: jl     2798990
    0x279895e: mov    rbx,QWORD PTR [rsp+0x8]
    0x2798963: mov    rdi,rbx
    0x2798966: mov    esi,ebp
    0x2798968: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279896d: mov    rdx,QWORD PTR [rsp+0x30]
    0x2798972: lea    r12d,[rdx+0x1]
    0x2798976: mov    esi,0xfffffffa
    0x279897b: mov    rdi,rbx
    0x279897e: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2798983: mov    eax,r12d
    0x2798986: mov    QWORD PTR [rsp+0x30],rax
    0x279898b: jmp    2798a50
    0x2798990: cmp    ebx,0x2
    0x2798993: jl     27989c7
    0x2798995: mov    rbx,QWORD PTR [rsp+0x8]
    0x279899a: mov    rdi,rbx
    0x279899d: mov    esi,ebp
    0x279899f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27989a4: mov    rdx,QWORD PTR [rsp+0x28]
    0x27989a9: lea    r12d,[rdx+0x1]
    0x27989ad: mov    esi,0xfffffffb
    0x27989b2: mov    rdi,rbx
    0x27989b5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27989ba: mov    eax,r12d
    0x27989bd: mov    QWORD PTR [rsp+0x28],rax
    0x27989c2: jmp    2798a50
    0x27989c7: cmp    ebx,0xffffffff
    0x27989ca: jl     27989fb
    0x27989cc: mov    rbx,QWORD PTR [rsp+0x8]
    0x27989d1: mov    rdi,rbx
    0x27989d4: mov    esi,ebp
    0x27989d6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27989db: mov    rdx,QWORD PTR [rsp+0x20]
    0x27989e0: lea    r12d,[rdx+0x1]
    0x27989e4: mov    esi,0xfffffffc
    0x27989e9: mov    rdi,rbx
    0x27989ec: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27989f1: mov    eax,r12d
    0x27989f4: mov    QWORD PTR [rsp+0x20],rax
    0x27989f9: jmp    2798a50
    0x27989fb: mov    r12,QWORD PTR [rsp+0x8]
    0x2798a00: mov    rdi,r12
    0x2798a03: mov    esi,ebp
    0x2798a05: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2798a0a: cmp    ebx,0xfffffffd
    0x2798a0d: jl     2798a2d
    0x2798a0f: mov    rdx,QWORD PTR [rsp+0x18]
    0x2798a14: lea    ebx,[rdx+0x1]
    0x2798a17: mov    esi,0xfffffffd
    0x2798a1c: mov    rdi,r12
    0x2798a1f: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2798a24: mov    eax,ebx
    0x2798a26: mov    QWORD PTR [rsp+0x18],rax
    0x2798a2b: jmp    2798a50
    0x2798a2d: mov    rdx,QWORD PTR [rsp+0x10]
    0x2798a32: lea    ebx,[rdx+0x1]
    0x2798a35: mov    esi,0xfffffffe
    0x2798a3a: mov    rdi,r12
    0x2798a3d: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2798a42: mov    eax,ebx
    0x2798a44: mov    QWORD PTR [rsp+0x10],rax
    0x2798a49: nop    DWORD PTR [rax+0x0]
    0x2798a50: add    ebp,0x1
    0x2798a53: cmp    r15d,ebp
    0x2798a56: jne    27988f0
    0x2798a5c: mov    eax,0x5
    0x2798a61: jmp    2798a65
    0x2798a63: xor    eax,eax
    0x2798a65: add    rsp,0x38
    0x2798a69: pop    rbx
    0x2798a6a: pop    r12
    0x2798a6c: pop    r13
    0x2798a6e: pop    r14
    0x2798a70: pop    r15
    0x2798a72: pop    rbp
    0x2798a73: ret
    */
    throw "TODO: reconstruct 0x2798820";
}
// XP2 pending 0x2798a80
int32 GameCore::Cache::Lua::IMap::lGetVisibleContinentPlots(lua_State * L) {
    /* XP2 assembly
    0x2798a80: push   rbp
    0x2798a81: push   r15
    0x2798a83: push   r14
    0x2798a85: push   r13
    0x2798a87: push   r12
    0x2798a89: push   rbx
    0x2798a8a: sub    rsp,0x18
    0x2798a8e: mov    rbp,rdi
    0x2798a91: mov    r14d,0x1
    0x2798a97: mov    esi,0x1
    0x2798a9c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2798aa1: mov    DWORD PTR [rsp+0x4],eax
    0x2798aa5: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798aaa: mov    rdi,rax
    0x2798aad: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2798ab2: mov    r15d,eax
    0x2798ab5: call   1f4e460 <GameCore::Cache::Context::GetLocalPlayer()@plt>
    0x2798aba: mov    ebx,eax
    0x2798abc: test   ebx,ebx
    0x2798abe: js     2798ba0
    0x2798ac4: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798ac9: mov    rdi,rax
    0x2798acc: mov    esi,ebx
    0x2798ace: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2798ad3: mov    rdi,rbp
    0x2798ad6: mov    r13,rax
    0x2798ad9: xor    ebp,ebp
    0x2798adb: xor    edx,edx
    0x2798add: mov    QWORD PTR [rsp+0x10],rdi
    0x2798ae2: mov    esi,r15d
    0x2798ae5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2798aea: test   r15d,r15d
    0x2798aed: mov    ebx,r15d
    0x2798af0: jle    2798ba3
    0x2798af6: mov    eax,0x1
    0x2798afb: mov    QWORD PTR [rsp+0x8],rax
    0x2798b00: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2798b05: mov    rdi,rax
    0x2798b08: mov    esi,ebp
    0x2798b0a: call   1e70180 <GameCore::Cache::Map::Instance::GetPlotByIndex(int) const@plt>
    0x2798b0f: mov    r14,rax
    0x2798b12: mov    rdi,r14
    0x2798b15: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2798b1a: mov    r15d,eax
    0x2798b1d: mov    rdi,r14
    0x2798b20: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2798b25: mov    r12d,eax
    0x2798b28: mov    rdi,r13
    0x2798b2b: mov    esi,r15d
    0x2798b2e: mov    edx,r12d
    0x2798b31: call   1f4a8d0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(int, int) const@plt>
    0x2798b36: test   al,al
    0x2798b38: jne    2798b4c
    0x2798b3a: mov    rdi,r13
    0x2798b3d: mov    esi,r15d
    0x2798b40: mov    edx,r12d
    0x2798b43: call   1e9a710 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(int, int) const@plt>
    0x2798b48: test   al,al
    0x2798b4a: je     2798b8d
    0x2798b4c: mov    rdi,r14
    0x2798b4f: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2798b54: cmp    eax,DWORD PTR [rsp+0x4]
    0x2798b58: jne    2798b8d
    0x2798b5a: mov    r15d,ebx
    0x2798b5d: mov    rbx,QWORD PTR [rsp+0x10]
    0x2798b62: mov    rdi,rbx
    0x2798b65: mov    esi,ebp
    0x2798b67: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2798b6c: mov    rdx,QWORD PTR [rsp+0x8]
    0x2798b71: lea    r14d,[rdx+0x1]
    0x2798b75: mov    esi,0xfffffffe
    0x2798b7a: mov    rdi,rbx
    0x2798b7d: mov    ebx,r15d
    0x2798b80: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2798b85: mov    eax,r14d
    0x2798b88: mov    QWORD PTR [rsp+0x8],rax
    0x2798b8d: add    ebp,0x1
    0x2798b90: cmp    ebx,ebp
    0x2798b92: jne    2798b00
    0x2798b98: mov    r14d,0x1
    0x2798b9e: jmp    2798ba3
    0x2798ba0: xor    r14d,r14d
    0x2798ba3: mov    eax,r14d
    0x2798ba6: add    rsp,0x18
    0x2798baa: pop    rbx
    0x2798bab: pop    r12
    0x2798bad: pop    r13
    0x2798baf: pop    r14
    0x2798bb1: pop    r15
    0x2798bb3: pop    rbp
    0x2798bb4: ret
    */
    throw "TODO: reconstruct 0x2798a80";
}
// XP2 pending 0x2798bc0
int32 GameCore::Cache::Lua::IMap::lGetUnitsAt(lua_State * L) {
    /* XP2 assembly
    0x2798bc0: push   r15
    0x2798bc2: push   r14
    0x2798bc4: push   r12
    0x2798bc6: push   rbx
    0x2798bc7: push   rax
    0x2798bc8: mov    r14,rdi
    0x2798bcb: mov    rbx,rsp
    0x2798bce: mov    rdi,rbx
    0x2798bd1: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2798bd6: xor    r12d,r12d
    0x2798bd9: mov    edx,0x1
    0x2798bde: xor    ecx,ecx
    0x2798be0: xor    r8d,r8d
    0x2798be3: mov    rdi,r14
    0x2798be6: mov    rsi,rbx
    0x2798be9: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2798bee: test   al,al
    0x2798bf0: je     2798c31
    0x2798bf2: call   1f648a0 <GameCore::Cache::Lua::IMap::GetInstance(lua_State*, int)@plt>
    0x2798bf7: mov    r15,rax
    0x2798bfa: mov    rsi,rsp
    0x2798bfd: mov    rdi,r15
    0x2798c00: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2798c05: test   al,al
    0x2798c07: je     2798c31
    0x2798c09: mov    rax,QWORD PTR [r15]
    0x2798c0c: mov    rdi,r15
    0x2798c0f: call   QWORD PTR [rax+0xc0]
    0x2798c15: mov    rsi,rsp
    0x2798c18: mov    rdi,rax
    0x2798c1b: call   1ed2780 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&) const@plt>
    0x2798c20: mov    rdi,r14
    0x2798c23: mov    rsi,rax
    0x2798c26: call   1f58570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>::Push(lua_State*, GameCore::Map::ComponentIDFixedVector*)@plt>
    0x2798c2b: mov    r12d,0x1
    0x2798c31: mov    eax,r12d
    0x2798c34: add    rsp,0x8
    0x2798c38: pop    rbx
    0x2798c39: pop    r12
    0x2798c3b: pop    r14
    0x2798c3d: pop    r15
    0x2798c3f: ret
    */
    throw "TODO: reconstruct 0x2798bc0";
}
#endif // XP2 scaffold
