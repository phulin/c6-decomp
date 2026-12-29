#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapTerrainManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.parts/StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Lua/IMapTerrainManager.cpp.h"

namespace GameCore::Lua {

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
    bool result = false;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        result = GetSharedData(L).IsFlooded(plot);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cce810
int32 IMapTerrainManager::lIsSubmerged(lua_State* L) {
    int plot;
    bool result = false;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        result = GetSharedData(L).IsSubmerged(plot);
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cce870
int32 IMapTerrainManager::lIsProtected(lua_State* L) {
    int plot;
    bool result = false;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        result = GetSharedData(L).IsProtected(plot);
    }
    lua_pushboolean(L, result);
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
    const auto type = CoastalLowlandTypes(Utility::GetNumberOrHash(L, 1));
    Map::Terrain::Manager::Edit().FloodCoast(type, RandomEventTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cce960
int32 IMapTerrainManager::lSubmergeCoast(lua_State* L) {
    const auto type = CoastalLowlandTypes(Utility::GetNumberOrHash(L, 1));
    Map::Terrain::Manager::Edit().SubmergeCoast(type, RandomEventTypes(Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cce9a0
int32 IMapTerrainManager::lClearCoastalFlooding(lua_State* L) {
    const auto city = Utility::GetCityID(L, 1, 0, nullptr);
    if (city.IsValid()) Map::Terrain::Manager::Edit().ClearCoastalFlooding(city);
    return 0;
}

} // namespace GameCore::Lua
