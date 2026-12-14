#include "GameCore/Lua/IMapTerrainBuilder.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2ccd720
GameCore::Map::Terrain::Builder * IMapTerrainBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccd720: push   rax
    0x2ccd721: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccd726: mov    rdi,rax
    0x2ccd729: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2ccd72e: pop    rcx
    0x2ccd72f: ret
    */
    xp2::unimplemented(0x2ccd720);
}

// Linux XP2 RVA 0x2ccd730
void IMapTerrainBuilder::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lSetTerrainType, "SetTerrainType");
    RegisterMethod(L, lSetFeatureType, "SetFeatureType");
    RegisterMethod(L, lSetMultiPlotFeatureType, "SetMultiPlotFeatureType");
    RegisterMethod(L, lCanHaveFeature, "CanHaveFeature");
    RegisterMethod(L, lGetFeaturePlacementPlotList, "GetFeaturePlacementPlotList");
    RegisterMethod(L, lGetAdjacentFeatureCount, "GetAdjacentFeatureCount");
    RegisterMethod(L, lGetInlandCorner, "GetInlandCorner");
    RegisterMethod(L, lSetNEOfRiver, "SetNEOfRiver");
    RegisterMethod(L, lSetWOfRiver, "SetWOfRiver");
    RegisterMethod(L, lSetNWOfRiver, "SetNWOfRiver");
    RegisterMethod(L, lSetNEOfCliff, "SetNEOfCliff");
    RegisterMethod(L, lSetWOfCliff, "SetWOfCliff");
    RegisterMethod(L, lSetNWOfCliff, "SetNWOfCliff");
    RegisterMethod(L, lSetContinentType, "SetContinentType");
    RegisterMethod(L, lGetRandomNumber, "GetRandomNumber");
    RegisterMethod(L, lGetFractalFlags, "GetFractalFlags");
    RegisterMethod(L, lAnalyzeChokepoints, "AnalyzeChokepoints");
    RegisterMethod(L, lStampContinents, "StampContinents");
    RegisterMethod(L, lAddCoastalLowland, "AddCoastalLowland");
    RegisterMethod(L, lAddIce, "AddIce");
    RegisterMethod(L, lGenerateFloodplains, "GenerateFloodplains");
}

// XP2 pending 0x2ccde10
int32_t IMapTerrainBuilder::lGetInlandCorner(lua_State * L) {
    /* XP2 assembly
    0x2ccde10: push   r14
    0x2ccde12: push   rbx
    0x2ccde13: push   rax
    0x2ccde14: mov    rbx,rdi
    0x2ccde17: mov    esi,0x1
    0x2ccde1c: mov    edx,0x1
    0x2ccde21: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccde26: mov    r14,rax
    0x2ccde29: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccde2e: mov    rdi,rax
    0x2ccde31: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2ccde36: mov    rdi,rax
    0x2ccde39: mov    rsi,r14
    0x2ccde3c: call   1fb7740 <GameCore::Map::Terrain::Builder::GetInlandCorner(GameCore::Map::Plot::Instance const*)@plt>
    0x2ccde41: mov    rdi,rbx
    0x2ccde44: mov    rsi,rax
    0x2ccde47: call   1f48b30 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::Push(lua_State*, GameCore::Map::Plot::Instance*)@plt>
    0x2ccde4c: mov    eax,0x1
    0x2ccde51: add    rsp,0x8
    0x2ccde55: pop    rbx
    0x2ccde56: pop    r14
    0x2ccde58: ret
    */
    xp2::unimplemented(0x2ccde10);
}

// XP2 pending 0x2cce190
int32_t IMapTerrainBuilder::lSetNEOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cce190: push   r14
    0x2cce192: push   rbx
    0x2cce193: push   rax
    0x2cce194: mov    rbx,rdi
    0x2cce197: mov    esi,0x1
    0x2cce19c: mov    edx,0x1
    0x2cce1a1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce1a6: mov    r14,rax
    0x2cce1a9: mov    esi,0x2
    0x2cce1ae: mov    rdi,rbx
    0x2cce1b1: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce1b6: mov    ebx,eax
    0x2cce1b8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce1bd: mov    rdi,rax
    0x2cce1c0: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce1c5: movzx  edx,bl
    0x2cce1c8: mov    rdi,rax
    0x2cce1cb: mov    rsi,r14
    0x2cce1ce: call   1e22a30 <GameCore::Map::Terrain::Builder::SetNEOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2cce1d3: xor    eax,eax
    0x2cce1d5: add    rsp,0x8
    0x2cce1d9: pop    rbx
    0x2cce1da: pop    r14
    0x2cce1dc: ret
    */
    xp2::unimplemented(0x2cce190);
}

// XP2 pending 0x2cce1e0
int32_t IMapTerrainBuilder::lSetWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cce1e0: push   r14
    0x2cce1e2: push   rbx
    0x2cce1e3: push   rax
    0x2cce1e4: mov    rbx,rdi
    0x2cce1e7: mov    esi,0x1
    0x2cce1ec: mov    edx,0x1
    0x2cce1f1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce1f6: mov    r14,rax
    0x2cce1f9: mov    esi,0x2
    0x2cce1fe: mov    rdi,rbx
    0x2cce201: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce206: mov    ebx,eax
    0x2cce208: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce20d: mov    rdi,rax
    0x2cce210: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce215: movzx  edx,bl
    0x2cce218: mov    rdi,rax
    0x2cce21b: mov    rsi,r14
    0x2cce21e: call   1ec8a00 <GameCore::Map::Terrain::Builder::SetWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2cce223: xor    eax,eax
    0x2cce225: add    rsp,0x8
    0x2cce229: pop    rbx
    0x2cce22a: pop    r14
    0x2cce22c: ret
    */
    xp2::unimplemented(0x2cce1e0);
}

// XP2 pending 0x2cce230
int32_t IMapTerrainBuilder::lSetNWOfCliff(lua_State * L) {
    /* XP2 assembly
    0x2cce230: push   r14
    0x2cce232: push   rbx
    0x2cce233: push   rax
    0x2cce234: mov    rbx,rdi
    0x2cce237: mov    esi,0x1
    0x2cce23c: mov    edx,0x1
    0x2cce241: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce246: mov    r14,rax
    0x2cce249: mov    esi,0x2
    0x2cce24e: mov    rdi,rbx
    0x2cce251: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce256: mov    ebx,eax
    0x2cce258: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce25d: mov    rdi,rax
    0x2cce260: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce265: movzx  edx,bl
    0x2cce268: mov    rdi,rax
    0x2cce26b: mov    rsi,r14
    0x2cce26e: call   1e29830 <GameCore::Map::Terrain::Builder::SetNWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2cce273: xor    eax,eax
    0x2cce275: add    rsp,0x8
    0x2cce279: pop    rbx
    0x2cce27a: pop    r14
    0x2cce27c: ret
    */
    xp2::unimplemented(0x2cce230);
}

// XP2 pending 0x2cce280
int32_t IMapTerrainBuilder::lSetContinentType(lua_State * L) {
    /* XP2 assembly
    0x2cce280: push   r14
    0x2cce282: push   rbx
    0x2cce283: push   rax
    0x2cce284: mov    rbx,rdi
    0x2cce287: mov    esi,0x1
    0x2cce28c: mov    edx,0x1
    0x2cce291: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cce296: mov    r14,rax
    0x2cce299: mov    esi,0x2
    0x2cce29e: mov    rdi,rbx
    0x2cce2a1: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce2a6: mov    ebx,eax
    0x2cce2a8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce2ad: mov    rdi,rax
    0x2cce2b0: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce2b5: mov    rdi,rax
    0x2cce2b8: mov    rsi,r14
    0x2cce2bb: mov    edx,ebx
    0x2cce2bd: call   1edfbe0 <GameCore::Map::Terrain::Builder::SetContinentType(GameCore::Map::Plot::Instance*, GameCore::ContinentTypes)@plt>
    0x2cce2c2: xor    eax,eax
    0x2cce2c4: add    rsp,0x8
    0x2cce2c8: pop    rbx
    0x2cce2c9: pop    r14
    0x2cce2cb: ret
    */
    xp2::unimplemented(0x2cce280);
}

// XP2 pending 0x2cce320
int32_t IMapTerrainBuilder::lGetFractalFlags(lua_State * L) {
    /* XP2 assembly
    0x2cce320: push   rbp
    0x2cce321: push   rbx
    0x2cce322: push   rax
    0x2cce323: mov    rbx,rdi
    0x2cce326: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cce32b: mov    rdi,rax
    0x2cce32e: call   1e716b0 <GameCore::Map::Instance::GetTerrainBuilder() const@plt>
    0x2cce333: mov    rdi,rax
    0x2cce336: call   1f66290 <GameCore::Map::Terrain::Builder::GetFractalFlags() const@plt>
    0x2cce33b: mov    ebp,eax
    0x2cce33d: xor    esi,esi
    0x2cce33f: mov    edx,0x2
    0x2cce344: mov    rdi,rbx
    0x2cce347: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cce34c: test   bpl,0x1
    0x2cce350: je     2cce373
    0x2cce352: mov    esi,0x1
    0x2cce357: mov    rdi,rbx
    0x2cce35a: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce35f: lea    rdx,[rip+0x2b0a6e]        # 2f7edd4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xb4>
    0x2cce366: mov    esi,0xfffffffe
    0x2cce36b: mov    rdi,rbx
    0x2cce36e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cce373: test   bpl,0x2
    0x2cce377: je     2cce39a
    0x2cce379: mov    esi,0x1
    0x2cce37e: mov    rdi,rbx
    0x2cce381: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cce386: lea    rdx,[rip+0x2b0a53]        # 2f7ede0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0xc0>
    0x2cce38d: mov    esi,0xfffffffe
    0x2cce392: mov    rdi,rbx
    0x2cce395: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cce39a: mov    eax,0x1
    0x2cce39f: add    rsp,0x8
    0x2cce3a3: pop    rbx
    0x2cce3a4: pop    rbp
    0x2cce3a5: ret
    */
    xp2::unimplemented(0x2cce320);
}

// XP2 pending 0x2cce3b0
int32_t IMapTerrainBuilder::lAnalyzeChokepoints(lua_State * L) {
    /* XP2 assembly
    0x2cce3b0: push   rax
    0x2cce3b1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce3b6: mov    rdi,rax
    0x2cce3b9: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce3be: mov    rdi,rax
    0x2cce3c1: call   1f984c0 <GameCore::Map::Terrain::Builder::AnalyzeChokepoints()@plt>
    0x2cce3c6: xor    eax,eax
    0x2cce3c8: pop    rcx
    0x2cce3c9: ret
    */
    xp2::unimplemented(0x2cce3b0);
}

// XP2 pending 0x2cce3d0
int32_t IMapTerrainBuilder::lStampContinents(lua_State * L) {
    /* XP2 assembly
    0x2cce3d0: push   rax
    0x2cce3d1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cce3d6: mov    rdi,rax
    0x2cce3d9: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2cce3de: mov    rdi,rax
    0x2cce3e1: call   1e5ec80 <GameCore::Map::Terrain::Builder::StampContinents()@plt>
    0x2cce3e6: xor    eax,eax
    0x2cce3e8: pop    rcx
    0x2cce3e9: ret
    */
    xp2::unimplemented(0x2cce3d0);
}

// XP2 pending 0x2cce3f0
int32_t IMapTerrainBuilder::lAddCoastalLowland(lua_State * L) {
    /* XP2 assembly
    0x2cce3f0: push   rbp
    0x2cce3f1: push   rbx
    0x2cce3f2: push   rax
    0x2cce3f3: mov    rbx,rdi
    0x2cce3f6: mov    esi,0x1
    0x2cce3fb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce400: mov    ebp,eax
    0x2cce402: mov    esi,0x2
    0x2cce407: mov    rdi,rbx
    0x2cce40a: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce40f: mov    ebx,eax
    0x2cce411: call   1e9df10 <GameCore::Map::Terrain::Manager::Edit()@plt>
    0x2cce416: mov    rdi,rax
    0x2cce419: call   1e50610 <GameCore::Map::Terrain::Manager::EditCoastalLowlands()@plt>
    0x2cce41e: mov    rdi,rax
    0x2cce421: mov    esi,ebp
    0x2cce423: mov    edx,ebx
    0x2cce425: call   1e14180 <GameCore::Map::Terrain::CoastalLowlandDataHandler::AddCoastalLowland(int, GameCore::CoastalLowlandTypes)@plt>
    0x2cce42a: xor    eax,eax
    0x2cce42c: add    rsp,0x8
    0x2cce430: pop    rbx
    0x2cce431: pop    rbp
    0x2cce432: ret
    */
    xp2::unimplemented(0x2cce3f0);
}

// XP2 pending 0x2cce440
int32_t IMapTerrainBuilder::lAddIce(lua_State * L) {
    /* XP2 assembly
    0x2cce440: push   rbp
    0x2cce441: push   rbx
    0x2cce442: push   rax
    0x2cce443: mov    rbx,rdi
    0x2cce446: mov    esi,0x1
    0x2cce44b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce450: mov    ebp,eax
    0x2cce452: mov    esi,0x2
    0x2cce457: mov    rdi,rbx
    0x2cce45a: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce45f: mov    ebx,eax
    0x2cce461: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2cce466: mov    rdi,rax
    0x2cce469: mov    esi,ebp
    0x2cce46b: mov    edx,ebx
    0x2cce46d: call   1e23cd0 <GameCore::Map::Feature::Manager::AddIce(int, GameCore::RandomEventTypes)@plt>
    0x2cce472: xor    eax,eax
    0x2cce474: add    rsp,0x8
    0x2cce478: pop    rbx
    0x2cce479: pop    rbp
    0x2cce47a: ret
    */
    xp2::unimplemented(0x2cce440);
}

// XP2 pending 0x2cce480
int32_t IMapTerrainBuilder::lGenerateFloodplains(lua_State * L) {
    /* XP2 assembly
    0x2cce480: push   rbp
    0x2cce481: push   r14
    0x2cce483: push   rbx
    0x2cce484: mov    rbx,rdi
    0x2cce487: mov    esi,0x1
    0x2cce48c: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cce491: mov    ebp,eax
    0x2cce493: mov    esi,0x2
    0x2cce498: mov    rdi,rbx
    0x2cce49b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce4a0: mov    r14d,eax
    0x2cce4a3: mov    esi,0x3
    0x2cce4a8: mov    rdi,rbx
    0x2cce4ab: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cce4b0: mov    ebx,eax
    0x2cce4b2: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2cce4b7: movzx  esi,bpl
    0x2cce4bb: xor    r8d,r8d
    0x2cce4be: mov    rdi,rax
    0x2cce4c1: mov    edx,r14d
    0x2cce4c4: mov    ecx,ebx
    0x2cce4c6: call   1e60b30 <GameCore::Map::River::Manager::GenerateFloodplains(bool, int, int, eastl::vector<int, eastl::allocator>*)@plt>
    0x2cce4cb: xor    eax,eax
    0x2cce4cd: pop    rbx
    0x2cce4ce: pop    r14
    0x2cce4d0: pop    rbp
    0x2cce4d1: ret
    */
    xp2::unimplemented(0x2cce480);
}

} // namespace GameCore::Lua
