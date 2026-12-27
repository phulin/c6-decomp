#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "GameCore/Cache/Map/Terrain/Manager.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Player/CityID.hpp"
#include "au/GameCore/Lua/IMapTerrainManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9bd0
const char * IMapTerrainManager::GetInstanceName() { return "TerrainManager"; }

// Linux XP2 RVA 0x2cce6f0
void IMapTerrainManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsFlooded, "IsFlooded");
    RegisterMethod(L, lIsSubmerged, "IsSubmerged");
    RegisterMethod(L, lIsProtected, "IsProtected");
    RegisterMethod(L, lGetCoastalLowlandType, "GetCoastalLowlandType");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        RegisterMethod(L, lFloodCoast, "FloodCoast");
        RegisterMethod(L, lSubmergeCoast, "SubmergeCoast");
        RegisterMethod(L, lClearCoastalFlooding, "ClearCoastalFlooding");
    }
}

// Linux XP2 RVA 0x2ccea00
static const Map::Terrain::CoastalLowlandDataModel& GetSharedData(lua_State* L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L))
        return Map::Terrain::Manager::Get().GetCoastalLowlands();
    return Cache::Map::Terrain::Manager::Get().GetCoastalLowlands();
}

// Linux XP2 RVA 0x2cce7b0
int32 IMapTerrainManager::lIsFlooded(lua_State* L) {
    int plot;
    lua_pushboolean(L, Utility::GetPlotIndex(L, &plot, 1, 0, nullptr) &&
                       GetSharedData(L).IsFlooded(plot));
    return 1;
}

// Linux XP2 RVA 0x2cce810
int32 IMapTerrainManager::lIsSubmerged(lua_State* L) {
    int plot;
    lua_pushboolean(L, Utility::GetPlotIndex(L, &plot, 1, 0, nullptr) &&
                       GetSharedData(L).IsSubmerged(plot));
    return 1;
}

// Linux XP2 RVA 0x2cce870
int32 IMapTerrainManager::lIsProtected(lua_State* L) {
    int plot;
    lua_pushboolean(L, Utility::GetPlotIndex(L, &plot, 1, 0, nullptr) &&
                       GetSharedData(L).IsProtected(plot));
    return 1;
}

// Linux XP2 RVA 0x2cce8d0
int32 IMapTerrainManager::lGetCoastalLowlandType(lua_State* L) {
    int plot;
    lua_pushinteger(L, Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)
        ? int(GetSharedData(L).GetCoastalLowlandType(plot)) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cce920
int32 IMapTerrainManager::lFloodCoast(lua_State* L) {
    auto& terrain = Map::Terrain::Manager::Edit();
    const auto type = CoastalLowlandTypes(Utility::GetNumberOrHash(L, 1));
    terrain.FloodCoast(type, RandomEventTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cce960
int32 IMapTerrainManager::lSubmergeCoast(lua_State* L) {
    auto& terrain = Map::Terrain::Manager::Edit();
    const auto type = CoastalLowlandTypes(Utility::GetNumberOrHash(L, 1));
    terrain.SubmergeCoast(type, RandomEventTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cce9a0
int32 IMapTerrainManager::lClearCoastalFlooding(lua_State* L) {
    const auto city = Utility::GetCityID(L, 1, 0, nullptr);
    if (city.IsValid()) Map::Terrain::Manager::Edit().ClearCoastalFlooding(city);
    return 0;
}

} // namespace GameCore::Lua
