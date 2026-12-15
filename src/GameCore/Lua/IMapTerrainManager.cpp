#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Scripting/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cce6f0
void IMapTerrainManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsFlooded, "IsFlooded");
    RegisterMethod(L, lIsSubmerged, "IsSubmerged");
    RegisterMethod(L, lIsProtected, "IsProtected");
    RegisterMethod(L, lGetCoastalLowlandType, "GetCoastalLowlandType");
    if (GameCore::Scripting::Manager::IsGameCoreState(L)) {
        RegisterMethod(L, lFloodCoast, "FloodCoast");
        RegisterMethod(L, lSubmergeCoast, "SubmergeCoast");
        RegisterMethod(L, lClearCoastalFlooding, "ClearCoastalFlooding");
    }
}

// Linux XP2 RVA 0x2cce7b0
int32_t IMapTerrainManager::lIsFlooded(lua_State* L) {
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 1, 0, nullptr);
    lua_pushboolean(L, valid && coastal_lowland::GetSharedData(L).IsFlooded(plot));
    return 1;
}

// Linux XP2 RVA 0x2cce810
int32_t IMapTerrainManager::lIsSubmerged(lua_State* L) {
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 1, 0, nullptr);
    lua_pushboolean(L, valid && coastal_lowland::GetSharedData(L).IsSubmerged(plot));
    return 1;
}

// Linux XP2 RVA 0x2cce870
int32_t IMapTerrainManager::lIsProtected(lua_State* L) {
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 1, 0, nullptr);
    lua_pushboolean(L, valid && coastal_lowland::GetSharedData(L).IsProtected(plot));
    return 1;
}

// Linux XP2 RVA 0x2cce8d0
int32_t IMapTerrainManager::lGetCoastalLowlandType(lua_State* L) {
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 1, 0, nullptr);
    lua_pushinteger(L, valid ? int(coastal_lowland::GetSharedData(L).GetCoastalLowlandType(plot)) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cce920
int32_t IMapTerrainManager::lFloodCoast(lua_State* L) {
    auto* terrain = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!terrain) return luaL_error(L, "No terrain manager bound to this map.");
    const int type = Utility::GetNumberOrHash(L, 1);
    const int event = Utility::GetNumberOrHash(L, 2);
    terrain->FloodCoast(type, event);
    return 0;
}

// Linux XP2 RVA 0x2cce960
int32_t IMapTerrainManager::lSubmergeCoast(lua_State* L) {
    auto* terrain = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!terrain) return luaL_error(L, "No terrain manager bound to this map.");
    const int type = Utility::GetNumberOrHash(L, 1);
    const int event = Utility::GetNumberOrHash(L, 2);
    terrain->SubmergeCoast(type, event);
    return 0;
}

// Linux XP2 RVA 0x2cce9a0
int32_t IMapTerrainManager::lClearCoastalFlooding(lua_State* L) {
    const auto city = Utility::GetCityID(L, 1, 0, nullptr);
    if (!city.IsValid()) return 0;
    auto* terrain = ScriptMapBindings::Get(L).map.world.terrain_manager;
    if (!terrain) return luaL_error(L, "No terrain manager bound to this map.");
    terrain->ClearCoastalFlooding({int(city.GetPlayer()), city.GetID()});
    return 0;
}

// Linux XP2 RVA 0x2ce9bd0
const char* IMapTerrainManager::GetInstanceName() { return "TerrainManager"; }

} // namespace GameCore::Lua
