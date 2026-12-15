#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"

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

// Linux XP2 RVA 0x2cce190
int32_t IMapTerrainBuilder::lSetNEOfCliff(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const bool value = lua_toboolean(L, 2);
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetNEOfCliff(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce1e0
int32_t IMapTerrainBuilder::lSetWOfCliff(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const bool value = lua_toboolean(L, 2);
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetWOfCliff(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce230
int32_t IMapTerrainBuilder::lSetNWOfCliff(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const bool value = lua_toboolean(L, 2);
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetNWOfCliff(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cce280
int32_t IMapTerrainBuilder::lSetContinentType(lua_State* L) {
    const auto& plot = IMapPlot::GetInstance(L, 1)->plot;
    const int value = int(luaL_checkinteger(L, 2));
    ScriptMapBindings::Get(L).map.world.GetTerrainBuilder().SetContinentType(plot, value);
    return 0;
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

// Linux XP2 RVA 0x2cce3f0
int32_t IMapTerrainBuilder::lAddCoastalLowland(lua_State* L) {
    const int plot = int(luaL_checkinteger(L, 1));
    const int type = int(luaL_checkinteger(L, 2));
    auto* manager = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!manager) return luaL_error(L, "No terrain manager bound to this map.");
    manager->GetClimate().AddCoastalLowland(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce440
int32_t IMapTerrainBuilder::lAddIce(lua_State* L) {
    const int plot = int(luaL_checkinteger(L, 1));
    const int type = int(luaL_checkinteger(L, 2));
    auto* manager = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!manager) return luaL_error(L, "No terrain manager bound to this map.");
    manager->GetClimate().AddIce(plot, type);
    return 0;
}

// Linux XP2 RVA 0x2cce480
int32_t IMapTerrainBuilder::lGenerateFloodplains(lua_State* L) {
    const bool reverse = lua_toboolean(L, 1);
    const int minimum = int(luaL_checkinteger(L, 2));
    const int maximum = int(luaL_checkinteger(L, 3));
    auto& host = ScriptMapBindings::Get(L);
    if (!host.flood_settings) return luaL_error(L, "No flood settings bound to this map.");
    host.rivers.GenerateFloodplains(reverse, minimum, maximum, nullptr,
                                    host.map.world.GetTerrainBuilder(), *host.flood_settings);
    return 0;
}

// Linux XP2 RVA 0x2ce92e0
const char* IMapTerrainBuilder::GetInstanceName() { return "TerrainBuilder"; }

} // namespace GameCore::Lua
