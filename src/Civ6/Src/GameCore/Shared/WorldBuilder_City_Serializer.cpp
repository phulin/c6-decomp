#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Serializer.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"

namespace Platform {
int _stricmp(const char*, const char*);
}

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d5c320
bool ApplyCityAttribute(Database::IDatabaseQuery1* pQuery, GameCore::City::Instance* pkCity) {
    const char* type = pQuery->GetText(1);
    if (type && *type && Platform::_stricmp(type, "Population") == 0) {
        Manager::GetInstance().SetCityValue(pkCity->GetComponentID(), static_cast<uint>(CityValueTypes::Types::Population), nullptr,
                                            Data::TypedVariant(pQuery->GetInt(3)));
    }
    return true;
}

// Linux XP2 RVA 0x2d5c3e0
bool ReadCityAttributes(IDatabasePtr pkDatabase) {
    const auto& map = GameCore::Map::GetInstance();
    const auto& players = GameCore::Player::Manager::GetInstance();
    if (SerializationDatabase::ColumnExists(pkDatabase, "CityAttributes", "Type")) {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, Type, Name, Value from CityAttributes order by ID", -1));
        while (pQuery->Step()) {
            const int index = pQuery->GetInt(0);
            const auto location = map.GetPlotXY(index);
            if (!location.IsValid()) continue;
            const auto* plot = map.GetPlot(index);
            if (!plot) continue;
            const auto cityID = plot->GetCityAttributes().GetOwningCity();
            if (!cityID.IsValid() || !players.IsValid(cityID.GetPlayer())) continue;
            if (auto* city = GameCore::City::CManager::EditCity(cityID)) ApplyCityAttribute(pQuery.get(), city);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d5c550
bool ReadDistrictAttributes(IDatabasePtr pkDatabase) {
    const auto& map = GameCore::Map::GetInstance();
    const auto& players = GameCore::Player::Manager::GetInstance();
    if (SerializationDatabase::ColumnExists(pkDatabase, "DistrictAttributes", "Type")) {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT ID, Type, Name, Value from DistrictAttributes order by ID", -1));
        while (pQuery->Step()) {
            const int index = pQuery->GetInt(0);
            const auto location = map.GetPlotXY(index);
            if (!location.IsValid()) continue;
            const auto* plot = map.GetPlot(index);
            if (!plot) continue;
            const auto districtID = plot->GetCityAttributes().GetDistrict();
            if (!districtID.IsValid() || !players.IsValid(districtID.GetPlayer())) continue;
            if (auto* district = GameCore::City::CManager::EditDistrict(districtID))
                ApplyDistrictAttribute(pQuery.get(), district);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d5cae0
static bool SetupOriginalCapitals() {
    GameCore::Player::Manager::GetInstance();
    for (auto* player : GameCore::Player::Manager::GetInstance().GetWasEverAlive()) {
        if (player->GetCities().GetOriginalCapitalCity()) continue;
        if (auto* capital = player->GetCities().GetCapitalCity()) capital->SetAsOriginalCapital(true);
    }
    return true;
}

// Linux XP2 RVA 0x2d5c6a0
bool Serializer::Read(IDatabasePtr pkDatabase) {
    auto& players = GameCore::Player::Manager::GetInstance();
    players.Initialize();
    const auto& map = GameCore::Map::GetInstance();
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT Owner, Plot, Name from Cities order by Owner", -1));
        while (pQuery->Step()) {
            const PlayerTypes owner = Player::Serializer::SerializedIDToPlayerID(pQuery->GetInt(0));
            if (!players.IsValid(owner)) continue;
            auto& player = players.GetPlayer(owner);
            const int index = pQuery->GetInt(1);
            const auto location = map.GetPlotXY(index);
            if (location.IsValid()) {
                const char* name = pQuery->GetText(2);
                GameCore::City::InitializationParameters parameters;
                if (name && *name) parameters.m_szName = name;
                GameCore::City::Placement::Parameters placement;
                placement.m_kWhere = location;
                auto& cities = player.EditCities();
                cities.Create(parameters, placement, false);
            }
        }
    }
    Map::Serializer::ReadCityOwnership(pkDatabase);
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT CityID, Plot, DistrictType from Districts order by CityID", -1));
        while (pQuery->Step()) {
            auto* city = SerializedIDToCityInstance(pQuery->GetInt(0));
            if (!city) continue;
            const int index = pQuery->GetInt(1);
            const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(city->GetOwner());
            static_cast<void>(player);
            const auto location = map.GetPlotXY(index);
            if (!location.IsValid()) continue;
            const char* type = pQuery->GetText(2);
            if (!type || !*type) continue;
            const auto hash = static_cast<DistrictTypes>(Utilities::MakeHash(type));
            const DistrictTypes district = Types::GetIndex(hash);
            if (district == DistrictTypes(-1)) continue;
            if (hash == DistrictTypes(0x8a32007d) || hash == DistrictTypes(0x62f1b509)) continue;
            city->EditBuildQueue().CreateDistrict(district, location, 100);
        }
    }
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT Plot, BuildingType from Buildings order by Plot", -1));
        while (pQuery->Step()) {
            const int index = pQuery->GetInt(0);
            const auto location = map.GetPlotXY(index);
            if (!location.IsValid()) continue;
            const char* type = pQuery->GetText(1);
            if (!type || !*type) continue;
            const BuildingTypes building = Types::GetIndex(static_cast<BuildingTypes>(Utilities::MakeHash(type)));
            if (building == BuildingTypes(-1)) continue;
            const auto* plot = map.GetPlot(index);
            if (!plot) continue;
            const auto cityID = plot->GetCityAttributes().GetOwningCity();
            if (!cityID.IsValid() || !players.IsValid(cityID.GetPlayer())) continue;
            if (auto* city = GameCore::City::CManager::EditCity(cityID))
                city->EditBuildQueue().CreateBuilding(building, location, 100, false, false);
        }
    }
    ReadCityAttributes(pkDatabase);
    ReadDistrictAttributes(pkDatabase);
    SetupOriginalCapitals();
    Map::Serializer::ReadCityDependentAttributes(pkDatabase);
    return true;
}

// Linux XP2 RVA 0x2d5cb70
bool Serializer::GetRemappingList(IDatabasePtr, Player::Remapping::RemapList&) {
    return true;
}

// Linux XP2 RVA 0x2d5bfa0
int Serializer::CityIDToSerializedID(const GameCore::Player::CityID & kCityID) {
    if (kCityID.IsValid()) {
        auto* city = GameCore::City::CManager::GetCity(kCityID);
        if (city) return city->GetPlot()->GetIndex();
        return -1;
    }
    return -1;
}

// Linux XP2 RVA 0x2d5c530
bool ApplyDistrictAttribute(Database::IDatabaseQuery1* pQuery, GameCore::District::Instance*) {
    pQuery->GetText(1);
    return true;
}

// Linux XP2 RVA 0x2d5cad0
GameCore::City::Instance* Serializer::SerializedIDToCityInstance(int id) {
    if (id >= 0) return GameCore::City::CManager::EditCityAt(static_cast<uint>(id));
    return nullptr;
}

} // namespace GameCore::WorldBuilder::City
