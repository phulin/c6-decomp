#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapTerrainManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccea00
static const Map::Terrain::CoastalLowlandDataModel& GetSharedData(lua_State* L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L))
        return Map::Terrain::Manager::Get().GetCoastalLowlands();
    return Cache::Map::Terrain::Manager::Get().GetCoastalLowlands();
}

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
    int type = -1;
    if (Utility::GetPlotIndex(L, &plot, 1, 0, nullptr)) {
        type = int(GetSharedData(L).GetCoastalLowlandType(plot));
    }
    lua_pushinteger(L, type);
    return 1;
}

// Linux XP2 RVA 0x2cce920
int32 IMapTerrainManager::lFloodCoast(lua_State* L) {
    const auto eventType = RandomEventTypes(Utility::GetNumberOrHash(L, 2));
    const auto type = CoastalLowlandTypes(Utility::GetNumberOrHash(L, 1));
    Map::Terrain::Manager::Edit().FloodCoast(type, eventType);
    return 0;
}

// Linux XP2 RVA 0x2cce960
int32 IMapTerrainManager::lSubmergeCoast(lua_State* L) {
    const auto eventType = RandomEventTypes(Utility::GetNumberOrHash(L, 2));
    const auto type = CoastalLowlandTypes(Utility::GetNumberOrHash(L, 1));
    Map::Terrain::Manager::Edit().SubmergeCoast(type, eventType);
    return 0;
}

// Linux XP2 RVA 0x2cce9a0
int32 IMapTerrainManager::lClearCoastalFlooding(lua_State* L) {
    const auto city = Utility::GetCityID(L, 1, 0, nullptr);
    if (city.IsValid()) Map::Terrain::Manager::Edit().ClearCoastalFlooding(city);
    return 0;
}

} // namespace GameCore::Lua
