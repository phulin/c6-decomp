#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Interfaces/ICity1.hpp"
#include "GameCore/Interfaces/ICityBuildQueue1.hpp"
#include "GameCore/Interfaces/ICityBuildings1.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Map/Terrain/CoastalLowlandDataModel.cpp.h"

namespace GameCore::Map {



} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2df1ec0
const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & Terrain::CoastalLowlandDataModel::GetParent() const {
    return *m_pkParent;
}

} // namespace GameCore::Map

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

#include "AutoVariableBodies.hpp"
