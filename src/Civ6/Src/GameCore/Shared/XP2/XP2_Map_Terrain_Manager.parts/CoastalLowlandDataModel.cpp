#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "au/GameCore/Map/Terrain/CoastalLowlandDataModel.cpp.h"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dedbd0
CoastalLowlandDataModel::CoastalLowlandDataModel(ParentType* parent)
    : m_pkParent(parent) {
    Initialize();
}

// Linux XP2 RVA 0x2dedc20
void CoastalLowlandDataModel::Initialize() {
    const auto& definitions = GameCore::Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i) {
        const auto* building = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(i));
        if (!building) continue;

        const auto* xp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(building->GetBuildingTypeHash());
        if (xp2 && xp2->IsBlocksCoastalFlooding()) {
            BuildingTypes buildingType = static_cast<BuildingTypes>(i);
            m_aFloodProtectionBuildingTypes.push_back(std::move(buildingType));
        }
    }
}

// Linux XP2 RVA 0x2dedcd0
CoastalLowlandDataModel::CoastalLowlandDataModel(ParentType* parent, FAutoArchive& archive)
    : m_pkParent(parent),
      m_aCoastalLowlands(AutoVariableString("m_aCoastalLowlands"), archive) {
    Initialize();
}

// Linux XP2 RVA 0x2dedd70
const CoastalLowland * CoastalLowlandDataModel::GetCoastalLowLand(int iPlotIndex) const {
    for (auto& plot : m_aCoastalLowlands.get())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}

// Linux XP2 RVA 0x2deddc0
CoastalLowlandTypes CoastalLowlandDataModel::GetCoastalLowlandType(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    return plot ? plot->m_eLowland : static_cast<CoastalLowlandTypes>(-1);
}

// Linux XP2 RVA 0x2dedde0
bool CoastalLowlandDataModel::IsFlooded(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    if (plot) return plot->m_bFlooded;
    return false;
}

// Linux XP2 RVA 0x2dede00
bool CoastalLowlandDataModel::IsSubmerged(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    if (plot) return plot->m_bSubmerged;
    return false;
}

// Linux XP2 RVA 0x2dede20
bool CoastalLowlandDataModel::IsProtected(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    if (plot) return plot->m_bProtected;
    return false;
}

// Linux XP2 RVA 0x2dede40
void CoastalLowlandDataModel::GetProtectedPlots(eastl::vector<int, eastl::allocator>& plots,
                                                 const GameCore::Player::CityID& cityID,
                                                 GameCore::CoastalLowlandTypes lowlandType) const {
    plots.clear();
    if (!HasFloodProtection(cityID, nullptr, nullptr)) return;

    const auto& parent = GetParent();
    for (const auto& lowland : m_aCoastalLowlands.get()) {
        if (static_cast<int>(lowlandType) != -1 && lowland.m_eLowland != lowlandType) continue;
        const auto* plot = parent.GetPlotUnchecked(lowland.m_iPlotIndex);
        if (plot->GetCityAttributes().GetOwningCity() == cityID)
            plots.push_back(lowland.m_iPlotIndex);
    }
}

// Linux XP2 RVA 0x2dedf30
bool CoastalLowlandDataModel::HasFloodProtection(const GameCore::Player::CityID& cityID,
                                                  GameCore::BuildingTypes* protectingBuilding,
                                                  int* progress) const {
    auto city = GameCore::City::CManager::GetCity(GetParent(), cityID);
    if (city) {
        std::unique_ptr<const GameCore::Interfaces::ICityBuildings1> buildings(city->GetBuildings());
        std::unique_ptr<const GameCore::Interfaces::ICityBuildQueue1> queue(city->GetBuildQueue());
        int bestProgress = 0;
        GameCore::BuildingTypes bestBuilding = GameCore::BuildingTypes(-1);

        for (const auto building : m_aFloodProtectionBuildingTypes) {
            if (buildings->HasBuilding(building)) {
                if (protectingBuilding) *protectingBuilding = building;
                if (progress) *progress = 100;
                return true;
            }

            if (!queue->HasBeenPlaced(building)) continue;
            const int currentProgress = queue->GetProgress(building);
            if (bestBuilding == GameCore::BuildingTypes(-1) || currentProgress > bestProgress) {
                bestBuilding = building;
                bestProgress = currentProgress;
            }
        }

        if (!progress) return false;
        if (protectingBuilding) *protectingBuilding = bestBuilding;
        *progress = bestProgress;
        if (bestBuilding != GameCore::BuildingTypes(-1)) return true;
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2dee130
bool CoastalLowlandDataModel::HasFloodProtectionAt(const GameCore::Player::CityID& cityID,
                                                    const GameCore::PlotCoord& location,
                                                    GameCore::BuildingTypes* protectingBuilding,
                                                    int* progress) const {
    const int plotIndex = GameCore::Map::GetInstance().GetPlotIndex(location);
    const auto* lowland = GetCoastalLowLand(plotIndex);
    if (!lowland || lowland->m_bSubmerged || !HasFloodProtection(cityID, protectingBuilding, progress)) return false;

    const auto* plot = GetParent().GetPlot(location);
    if (plot) return plot->GetCityAttributes().GetOwningCity() == cityID;
    return false;
}

// Linux XP2 RVA 0x2dee1e0
void CoastalLowlandDataModel::EnumerateCityCoastalLowlands(
    const GameCore::Player::CityID& cityID, CityLowlandsEnumerator enumerator) const {
    if (GameCore::City::CManager::GetCity(cityID)) {
        const auto& parent = GetParent();
        for (const auto& lowland : m_aCoastalLowlands.get()) {
            const auto* plot = parent.GetPlotUnchecked(lowland.m_iPlotIndex);
            if (plot->GetCityAttributes().GetOwningCity() == cityID)
                enumerator(parent.GetPlotXY(lowland.m_iPlotIndex));
        }
    }
}

} // namespace GameCore::Map::Terrain

#include "Reconstruction/inc/AutoVariableBodies.hpp"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameCore/Map/Terrain/CoastalLowlandDataHandler.cpp.h"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dee2b0
void CoastalLowlandDataHandler::AddCoastalLowland(int iPlotIndex, GameCore::CoastalLowlandTypes eLowlandType) {
    const auto iLowlandIndex = GameCore::Types::GetIndex(eLowlandType);
    bool bAdded = false;
    if (iLowlandIndex == GameCore::CoastalLowlandTypes(-1)) {
        auto& aCoastalLowlands = m_aCoastalLowlands.edit();
        auto* itr = aCoastalLowlands.begin();
        for (; itr != aCoastalLowlands.end(); ++itr) {
            if (itr->m_iPlotIndex == iPlotIndex) {
                aCoastalLowlands.erase(itr);
                if (!GameCore::Context::Globals::IsGenerating()) {
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0xb3269430, 0xd1bb3ea),
                        GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
                        GameCore::Reporting::Value(0xb7da8da, static_cast<int>(iLowlandIndex)),
                        GameCore::Reporting::Value(0xbcf3a3cb, true));
                }
                return;
            }
        }
        return;
    } else {
        CoastalLowland* pkEntry = EditCoastalLowLand(iPlotIndex);
        if (pkEntry) {
            if (pkEntry->m_eLowland == iLowlandIndex) return;
            pkEntry->m_eLowland = static_cast<GameCore::CoastalLowlandTypes>(iLowlandIndex);
        } else {
            const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(iPlotIndex);
            CoastalLowland kLowlandTile;
            kLowlandTile.m_eLowland = static_cast<GameCore::CoastalLowlandTypes>(iLowlandIndex);
            kLowlandTile.m_iPlotIndex = iPlotIndex;
            if (pkPlot) {
                kLowlandTile.m_eStartingTerrain = pkPlot->GetTerrainType();
                pkPlot->GetRiverInfo(&kLowlandTile.m_kStartingRiverInfo);
                const GameCore::PlotCoord kCoord = pkPlot->GetLocation();
                const GameCore::Map::Plot::Instance* pkWPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(4));
                const GameCore::Map::Plot::Instance* pkNWPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(5));
                const GameCore::Map::Plot::Instance* pkNEPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(0));
                if (pkWPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bEOfRiver = pkWPlot->IsWOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bEOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverWFlowDirection = static_cast<char>(pkWPlot->GetRiverEFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x10;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
                if (pkNWPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bSEOfRiver = pkNWPlot->IsNWOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bSEOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverNWFlowDirection = static_cast<char>(pkNWPlot->GetRiverSEFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x20;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
                if (pkNEPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bSWOfRiver = pkNEPlot->IsNEOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bSWOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverNEFlowDirection = static_cast<char>(pkNEPlot->GetRiverSWFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x1;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
            } else {
                kLowlandTile.m_eStartingTerrain = GameCore::TerrainTypes(-1);
            }
            kLowlandTile.m_bFlooded = false;
            kLowlandTile.m_bSubmerged = false;
            kLowlandTile.m_bProtected = false;
            m_aCoastalLowlands.edit().push_back(kLowlandTile);
            bAdded = true;
        }
    }
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb3269430, 0xd1bb3ea),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0xb7da8da, static_cast<int>(iLowlandIndex)),
            GameCore::Reporting::Value(0x6e05ff7, bAdded));
    }
}

// Linux XP2 RVA 0x2dee660
void CoastalLowlandDataHandler::SetFlooded(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bFlooded == bNewValue) return;
    pkTile->m_bFlooded = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc5eac6e, 0x1c8fa8d7),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0x15808e44, bNewValue),
            GameCore::Reporting::Value(0xf36f4928, static_cast<int>(GetParent().GetPlayerVisibility()
                .GetVisibility(GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iPlotIndex))));
    }
    GameCore::Game::Climate::Manager::Edit().ChangeTilesFlooded(bNewValue ? 1 : -1);
    GameCore::Map::CityPlots& kMapCityPlots = EditParent().GetCityPlots();
    kMapCityPlots.SetValidDomains(EditParent().EditPlot(iPlotIndex));
}

// Linux XP2 RVA 0x2dee7f0
void CoastalLowlandDataHandler::SetSubmerged(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bSubmerged == bNewValue) return;
    pkTile->m_bSubmerged = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc5eac6e, 0x9fa0d089),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0x15808e44, bNewValue),
            GameCore::Reporting::Value(0xf36f4928, static_cast<int>(GetParent().GetPlayerVisibility()
                .GetVisibility(GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iPlotIndex))));
    }
    GameCore::Game::Climate::Manager::Edit().ChangeTilesSubmerged(bNewValue ? 1 : -1);
    GameCore::Map::CityPlots& kMapCityPlots = EditParent().GetCityPlots();
    kMapCityPlots.SetValidDomains(EditParent().EditPlot(iPlotIndex));
}

// Linux XP2 RVA 0x2dee980
void CoastalLowlandDataHandler::SetProtected(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bProtected == bNewValue) return;
    pkTile->m_bProtected = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc5eac6e, 0xc86a06f6),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0x15808e44, bNewValue),
            GameCore::Reporting::Value(0xf36f4928, static_cast<int>(GetParent().GetPlayerVisibility()
                .GetVisibility(GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2def300
void CoastalLowlandDataHandler::FloodTile(int iPlotIndex) {
    const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(iPlotIndex);
    SetFlooded(iPlotIndex, true);
    GameCore::Game::RandomEvents& kRandEvts = GameCore::Game::RandomEvents::Edit();
    if (pkPlot->IsOwned()) {
        if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
            kRandEvts.PillageImprovement(iPlotIndex);
        } else if (pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes(-1)) {
            kRandEvts.PillageDistrict(iPlotIndex);
        }
    }
    if (pkPlot->GetRouteType() != GameCore::RouteTypes(-1)) {
        GameCore::Map::Route::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetRouteBuilder();
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        kBuilder.SetRoutePillaged(kLocation, true);
    }
}

// Linux XP2 RVA 0x2def3f0
void CoastalLowlandDataHandler::SubmergeCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent) {
    int iSubmergedIndex = -1;
    const auto& aCoastalLowlands = m_aCoastalLowlands.get();
    for (const auto& kTile : aCoastalLowlands) {
        if (kTile.m_eLowland != eLowlandType) continue;
        if (GetParent().GetPlot(kTile.m_iPlotIndex)->IsCity()) continue;
        const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(kTile.m_iPlotIndex);
        if (pkPlot->GetOwner() != GameCore::PlayerTypes(-1)) {
            GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
            if (HasFloodProtection(kCityID, nullptr, nullptr)) continue;
        }
        SubmergeTile(kTile.m_iPlotIndex);
        if (iSubmergedIndex == -1) iSubmergedIndex = kTile.m_iPlotIndex;
    }
    if (iSubmergedIndex < 0) return;
    GameCore::PlotCoord kLocation = GetParent().GetPlot(iSubmergedIndex)->GetLocation();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>& pCoastalLowlands =
        GameCore::Definitions::GetCoastalLowlandDefinitions();
    Localization::String szMessage;
    Localization::String szSummary;
    szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED_MESSAGE"));
    szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED_SUMMARY"));
    const GameCore::Definition::CoastalLowland* pkLowland = pCoastalLowlands.Find(static_cast<unsigned int>(eLowlandType));
    szSummary << pkLowland->GetName();
    if (eEvent != GameCore::RandomEventTypes(-1)) {
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>& pRandomEvents =
            GameCore::Definitions::GetRandomEventDefinitions();
        const GameCore::Definition::RandomEvent* const pkEvent = pRandomEvents.Find(static_cast<unsigned int>(eEvent));
        if (pkEvent && pkEvent->GetLongDescription()) {
            Localization::String szTemp(szSummary);
            szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUMMARY_TEMPLATE"));
            szSummary << szTemp.toUTF8();
            szSummary << pkEvent->GetLongDescription();
        }
    }
    const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (GameCore::Player::Instance* const & pkPlayer : kPlayerManager.GetAliveMajors()) {
        const GameCore::Map::Player::Visibility::Instance& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(pkPlayer->GetID());
        if (!playerVisibility.IsVisible(kLocation)) kLocation.SetInvalid();
        GameCore::Reporting::Notification::Send(pkPlayer->GetID(), 0x44e27fc,
                                                kLocation, szMessage, szSummary);
    }
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572);
    if (log) {
        String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format("%d, COASTAL LOWLAND, SUBMERGED, eLowlandType = %d", gameTurn, static_cast<int>(eLowlandType));
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2def840
void CoastalLowlandDataHandler::SubmergeTile(int iPlotIndex) {
    GameCore::Map::IInstance& kMap = EditParent();
    GameCore::Map::Plot::Instance* pkPlot = kMap.EditPlot(iPlotIndex);
    GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
    GameCore::Game::GetInstance().GetSignals().OnPlotPreSubmergedStateChanged.Dispatch(kPlotLocation, true);
    SetSubmerged(iPlotIndex, true);
    SetFlooded(iPlotIndex, false);
    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        GameCore::Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
    } else {
        GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict != GameCore::DistrictTypes(-1)) {
            eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
            GameCore::City::Instance* pkCity = GameCore::City::CManager::EditCity(
                pkPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                GameCore::District::Instance* pkDistrict = pkCity->EditDistricts().EditDistrictAt(kPlotLocation);
                if (pkDistrict) pkCity->EditDistricts().RemoveDistrict(pkDistrict);
            }
        }
    }
    GameCore::Map::EditInstance().GetRouteBuilder().SetRouteType(pkPlot, GameCore::RouteTypes(-1), GameCore::PlayerTypes(-1));
    GameCore::Map::Route::Manager::Edit().RemoveAllPortalsAtPlot(pkPlot->GetLocation());
    for (uint uiLayer = 0; uiLayer <= 3; ++uiLayer) {
        GameCore::Map::ComponentIDFixedVector aPlotUnits = kMap.GetUnits().GetUnits(kPlotLocation, uiLayer);
        for (GameCore::Player::ComponentID kUnitID : aPlotUnits) {
            GameCore::PlayerTypes ePlayer = kUnitID.GetPlayer();
            GameCore::Player::Units& kPlayerUnits = GameCore::Context::Globals::EditPlayer(ePlayer).EditUnits();
            GameCore::Unit::Instance* pkUnit = kPlayerUnits.Find(kUnitID.GetID());
            if (!pkUnit) continue;
            if (pkUnit->GetDefinition()->IsSpy()) {
                GameCore::UnitOperationTypes operation = pkUnit->GetEspionage().GetOperation();
                if (operation != GameCore::UnitOperationTypes(-1)) {
                    GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                    GameCore::Rules::Espionage::Get().AbortMission(operation, pkUnit);
                }
            } else if (pkUnit->GetDefinition()->IsMakeTradeRoute()) {
                if (pkUnit->GetTrade().IsOnActiveRoute()) {
                    GameCore::Trade::Manager::Edit().CancelRoute(
                        pkUnit->GetTrade().GetLastOriginTradeCity(),
                        pkUnit->GetTrade().GetLastDestinationTradeCity());
                } else {
                    GameCore::PlotCoord alternateLocation;
                    alternateLocation.SetInvalid();
                    GameCore::Trade::Manager::Edit().RelocateTrader(pkUnit, alternateLocation);
                }
            } else {
                GameCore::PlotCoord kPreferredLocation;
                if (GameCore::Unit::Placement::IsValidLocation(
                    pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &kPreferredLocation, 0x7fffffff,
                    std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*, const GameCore::Definition::Unit*)>()) == 2)
                    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), kPreferredLocation, 1, 0);
            }
        }
    }
    GameCore::Map::Terrain::Builder& kTerrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    kTerrainBuilder.SetFeatureType(pkPlot, GameCore::FeatureTypes(-1), GameCore::DirectionTypes(-1));
    kTerrainBuilder.SetTerrainType(pkPlot, GameCore::TerrainTypes(15));
    GameCore::Map::Resource::Builder& kResourceBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    GameCore::ResourceTypes eOldResource = pkPlot->GetResourceType();
    kResourceBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes(-1), 0);
    if (eOldResource != GameCore::ResourceTypes(-1)) {
        const GameCore::Definition::Resource* pkOldResource = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<unsigned int>(eOldResource));
        if (pkOldResource && pkOldResource->GetSeaFrequency() > 0)
            kResourceBuilder.SetResourceType(pkPlot, eOldResource, 1);
    }
    GameCore::Game::GetInstance().GetSignals().OnPlotSubmergedStateChanged.Dispatch(kPlotLocation, true);
}

// Linux XP2 RVA 0x2defd80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::City::Instance * pkCity) {
    if (!pkCity) return;

    auto cityID = pkCity->GetComponentID();
    auto& lowlands = Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2df1d10
    auto visit = [&lowlands, cityID](GameCore::PlotCoord location) {
        const auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(location);
        if (!plot || !(plot->GetCityAttributes().GetOwningCity() == cityID)) return;

        if (lowlands.IsFlooded(plot->GetIndex())) lowlands.SetFlooded(plot->GetIndex(), false);
    };
    lowlands.EnumerateCityCoastalLowlands(cityID, visit);
}

// Linux XP2 RVA 0x2defe80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    ClearCoastalFlooding(City::CManager::GetCity(kCityID));
}

} // namespace GameCore::Map::Terrain
