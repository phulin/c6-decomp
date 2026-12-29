#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IMapTerrainManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"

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
