#include "GameCore/Map/Terrain/Builder.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CostProgressionModels.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "Localization/String.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/LandmassContinentPair.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "RecycledIDContainer.hpp"

namespace Localization { String Lookup(const char* key); }
template<class T> Localization::String& operator<<(Localization::String&, T);

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_FOOD, YIELD_GOLD, YIELD_PRODUCTION, YIELD_SCIENCE; }

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2cce6d0
Builder::FeatureCheckOptions::CheckMultiTiled::CheckMultiTiled(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value value)
    : bValue(value) {}

// Linux XP2 RVA 0x2cce6e0
Builder::FeatureCheckOptions::IgnoreExistingFeature::IgnoreExistingFeature(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value value)
    : bValue(value) {}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2cce660
GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature & Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool state) {
    bValue = Value(state);
    return *this;
}

// Linux XP2 RVA 0x2cce670
GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled & Builder::FeatureCheckOptions::CheckMultiTiled::operator=(bool state) {
    bValue = Value(state);
    return *this;
}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map {

// Linux XP2 RVA 0x2d15ea0
bool Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature) {
    return _SetFeatureType(pkPlot, kFeature, 0);
}

// Linux XP2 RVA 0x2d19ba0
Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions(CheckMultiTiled checkMultiTiled, IgnoreExistingFeature ignoreExistingFeature)
    : eCheckMultiTiled(checkMultiTiled), eIgnoreExistingFeature(ignoreExistingFeature) {}

// Linux XP2 RVA 0x2d19c90
Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::operator bool() const {
    return static_cast<bool>(bValue);
}

// Linux XP2 RVA 0x2d19bb0
Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator bool() const {
    return static_cast<bool>(bValue);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d14690
GameCore::Random & Terrain::Builder::GetRandom() {
    return Generator::GetRandom();
}

// Linux XP2 RVA 0x2cce690
Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()
    : eCheckMultiTiled(decltype(CheckMultiTiled::bValue)::True),
      eIgnoreExistingFeature(decltype(IgnoreExistingFeature::bValue)::False) {}

// Linux XP2 RVA 0x2d73af0
Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions(CheckMultiTiled checkMultiTiled)
    : eCheckMultiTiled(checkMultiTiled), eIgnoreExistingFeature(decltype(IgnoreExistingFeature::bValue)::False) {}

// Linux XP2 RVA 0x2cce650
Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes feature) : eFeature(feature), eDirection(DirectionTypes::NO_DIRECTION) {}

// Linux XP2 RVA 0x2cce680
Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes feature, GameCore::DirectionTypes direction) : eFeature(feature), eDirection(direction) {}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d146a0
void Builder::SetTerrainType(int iX, int iY, TerrainTypes eNewValue) {
    SetTerrainType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue);
}

// Linux XP2 RVA 0x2d15910
void Builder::SetTerrainType(int iX, int iY, TerrainTypes eNewValue, ContinentTypes eNewContinentValue) {
    SetTerrainType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eNewContinentValue);
}

// Linux XP2 RVA 0x2d146e0
void Builder::SetTerrainType(Map::Plot::Instance * pkPlot, TerrainTypes eNewValue) {
    if (!_SetTerrainType(pkPlot, eNewValue)) return;
    if (Context::Globals::GetMap()->GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) return;
    Reporting::Event::Send(Reporting::Event::Type(0x13ae3a55), pkPlot->GetLocation(), static_cast<int>(eNewValue));
    Rules::Appeal::Get().Update(pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2d15950
void Builder::SetTerrainType(Map::Plot::Instance * pkPlot, TerrainTypes eNewValue, ContinentTypes eNewContinentValue) {
    if (!_SetTerrainType(pkPlot, eNewValue)) return;
    SetContinentType(pkPlot, eNewContinentValue);
    if (Context::Globals::GetMap()->GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) return;
    Reporting::Event::Send(Reporting::Event::Type(0x13ae3a55), pkPlot->GetLocation(), static_cast<int>(eNewValue));
    Rules::Appeal::Get().Update(pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2d159f0
void Builder::SetContinentType(Map::Plot::Instance * pkPlot, ContinentTypes eType) {
    if (pkPlot->IsWater() && !pkPlot->IsLake()) {
        pkPlot->m_kConstants.m_eContinentType = ContinentTypes{-1};
        return;
    }

    pkPlot->m_kConstants.m_eContinentType = eType;
    auto * pkContinent = Context::Globals::EditMap()->AddContinentInUse(eType);
    if (!pkContinent) return;

    auto boundaries = pkContinent->GetBoundaries();
    if (boundaries.m_iWestEdge == -1 || pkPlot->GetX() < boundaries.m_iWestEdge)
        boundaries.m_iWestEdge = pkPlot->GetX();
    if (boundaries.m_iEastEdge == -1 || pkPlot->GetX() > boundaries.m_iEastEdge)
        boundaries.m_iEastEdge = pkPlot->GetX();
    if (boundaries.m_iSouthEdge == -1 || pkPlot->GetY() < boundaries.m_iSouthEdge)
        boundaries.m_iSouthEdge = pkPlot->GetY();
    if (boundaries.m_iNorthEdge == -1 || pkPlot->GetY() > boundaries.m_iNorthEdge)
        boundaries.m_iNorthEdge = pkPlot->GetY();
    pkContinent->SetBoundaries(boundaries);
}

// Linux XP2 RVA 0x2d16df0
void Builder::SendCliffChangedEvent(const Map::Plot::Instance * pkPlot, DirectionTypes eEdge, bool bAdded) {
    if (Context::Globals::GetMap()->GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) return;
    const auto location = pkPlot->GetLocation();
    const auto adjacent = Map::GetInstance().GetAdjacentPlotLocation(location, eEdge);
    const Reporting::Event::Type event(bAdded ? 0x1ee4173au : 0xbad6985fu);
    const int adjacentX = adjacent.x;
    const int adjacentY = adjacent.y;
    Reporting::Event::Send(event, location, static_cast<int>(eEdge), adjacentX, adjacentY);
}

// Linux XP2 RVA 0x2d16ac0
void Builder::SendRiverChangedEvent(const Map::Plot::Instance * pkPlot, DirectionTypes eEdge, bool bAdded) {
    if (Context::Globals::GetMap()->GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) return;
    const auto location = pkPlot->GetLocation();
    const auto adjacent = Map::GetInstance().GetAdjacentPlotLocation(location, eEdge);
    const Reporting::Event::Type event(bAdded ? 0x2d1591e5u : 0x932ee748u);
    const int adjacentX = adjacent.x;
    const int adjacentY = adjacent.y;
    Reporting::Event::Send(event, location, static_cast<int>(eEdge), adjacentX, adjacentY);
}

// Linux XP2 RVA 0x2d15af0
bool Builder::SetFeatureType(int iX, int iY, FeatureTypes eNewValue, DirectionTypes eDirection) {
    return SetFeatureType(Map::EditInstance().EditPlot(iX, iY), eNewValue, eDirection);
}

// Linux XP2 RVA 0x2d15b30
bool Builder::SetFeatureType(Map::Plot::Instance * pkPlot, FeatureTypes eNewValue, DirectionTypes eDirection) {
    FeatureParam feature(eNewValue, eDirection);
    return _SetFeatureType(pkPlot, feature, 0);
}

// Linux XP2 RVA 0x2d15e60
bool Builder::SetFeatureType(int iX, int iY, Builder::FeatureParam kFeature) {
    return SetFeatureType(Map::EditInstance().EditPlot(iX, iY), kFeature);
}

// Linux XP2 RVA 0x2d161c0
bool Builder::GetFeaturePlacementPlotList(int iX, int iY, Builder::FeatureParam kFeature, Builder::FeatureCheckOptions kOptions, PlotIndexArray & aPlots) const {
    return GetFeaturePlacementPlotList(Map::Get().GetPlot(iX, iY), kFeature, kOptions, aPlots);
}

// Linux XP2 RVA 0x2d16520
bool Builder::GetFeaturePlotList(int iX, int iY, PlotIndexArray & aPlots) const {
    return GetFeaturePlotList(Map::Get().GetPlot(iX, iY), aPlots);
}

// Linux XP2 RVA 0x2d16550
bool Builder::GetFeaturePlotList(const Map::Plot::Instance * pkPlot, PlotIndexArray & aPlots) const {
    aPlots.clear();
    if (pkPlot->GetFeatureType() == FeatureTypes{-1}) return false;
    const auto feature = pkPlot->GetFeature();
    const auto* layout = feature.GetLayout();
    if (!layout) {
        aPlots.push_back(pkPlot->GetIndex());
        return true;
    }
    const auto& plots = layout->GetPlots();
    for (auto plot = plots.begin(), end = plots.end(); plot != end; ++plot)
        aPlots.push_back(static_cast<int>(*plot));
    return true;
}

// Linux XP2 RVA 0x2d16210
bool Builder::GetFeaturePlacementPlotList(const Map::Plot::Instance * pkPlot, Builder::FeatureParam kFeature, Builder::FeatureCheckOptions kOptions, PlotIndexArray & aPlots) const {
    aPlots.clear();
    if (kFeature.eFeature == FeatureTypes{-1}) return false;
    const auto* feature = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(kFeature.eFeature));
    if (!feature) return false;
    if (feature->GetTiles() >= 2) return GetMultiTileFeaturePlotList(pkPlot, kFeature, kOptions, aPlots);
    aPlots.push_back(pkPlot->GetIndex());
    return true;
}

// Linux XP2 RVA 0x2d15eb0
bool Builder::SetMultiTiledFeatureType(Map::Plot::Instance * pkPlot, Builder::FeatureParam kFeature) {
    PlotIndexArray plots;
    const auto* feature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(kFeature.eFeature));
    if (!feature) return false;
    feature->GetTiles();
    FeatureCheckOptions options;
    options.eIgnoreExistingFeature = true;
    return GetMultiTileFeaturePlotList(pkPlot, kFeature, options, plots) && SetMultiTiledFeatureType(plots, kFeature);
}

// Linux XP2 RVA 0x2d17390
int Builder::GetFractalFlags() const {
    const auto* map = Context::Globals::GetMap();
    const int flags = map->IsWrapX();
    return flags + 2 * map->IsWrapY();
}

// Linux XP2 RVA 0x2d173c0
void Builder::AnalyzeChokepoints() {
    Context::Globals::EditMap()->GetRegionBuilder().Recalculate();
}

// Linux XP2 RVA 0x2d17620
void Builder::StampContinentsByArea(int iDesiredNumContinents, int iMinContinentSize, const ContinentTypesArray aSelectedContinentTypes) {
    Context::Globals::EditMap()->GetRegionBuilder().BuildContinents(
        iDesiredNumContinents, iMinContinentSize, aSelectedContinentTypes);
}

// Linux XP2 RVA 0x2d17660
bool Builder::CanHaveFeature(const Map::Plot::Instance * pkPlot, FeatureTypes eFeature) const {
    FeatureParam feature(eFeature);
    using Check = FeatureCheckOptions::CheckMultiTiled;
    using Ignore = FeatureCheckOptions::IgnoreExistingFeature;
    FeatureCheckOptions options{Check(decltype(Check::bValue)::True), Ignore(decltype(Ignore::bValue)::False)};
    return CanHaveFeature(pkPlot, feature, options);
}

// Linux XP2 RVA 0x2d17e70
bool Builder::CanHaveMultiTiled(const Map::Plot::Instance * pkPlot, Builder::FeatureParam kFeature, Builder::FeatureCheckOptions kOptions) const {
    PlotIndexArray plots;
    return GetMultiTileFeaturePlotList(pkPlot, kFeature, kOptions, plots);
}

// Linux XP2 RVA 0x2d16920
bool Builder::HasCoastAtSECorner(const Map::Plot::Instance * pkPlot) const {
    if (pkPlot->IsWater()) return true;
    const auto* map = Context::Globals::GetMap();
    const auto* neighbor = map->GetAdjacentPlot(
        pkPlot->GetX(), pkPlot->GetY(), DirectionTypes::DIRECTION_EAST);
    if (neighbor && neighbor->IsWater()) return true;
    neighbor = map->GetAdjacentPlot(
        pkPlot->GetX(), pkPlot->GetY(), DirectionTypes::DIRECTION_SOUTHEAST);
    if (neighbor && neighbor->IsWater()) return true;
    return false;
}

// Linux XP2 RVA 0x2d180d0
bool Builder::CanPlayerRemoveFeature(const Map::Plot::Instance* pkPlot, const GameCore::Player::Instance& kPlayer, bool, Unit::Operations::ResultsType* pkResults) const {
    if (!pkPlot) return false;
    const auto eFeature = pkPlot->GetFeatureType();
    if (eFeature == FeatureTypes{-1}) return false;
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
    if (!pkFeature || !pkFeature->IsRemovable()) return false;
    if (Context::Globals::GetGame() && Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
    if (Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !Rules::Players::Get().IsAllowedToWorkFallout(kPlayer.GetID(), pkPlot->GetIndex())) return false;
    if (const auto* pkRemoveTech = pkFeature->GetRemoveTechReference()) {
        const auto iTech = pkRemoveTech->GetCollectionIndex();
        if (!kPlayer.GetTechs().HasTech(TechTypes(static_cast<int>(iTech)))) {
            if (!pkResults) return false;
            Localization::String text = Localization::Lookup("LOC_OPERATION_HARVEST_REQUIRES_TECH");
            text << Definitions::GetTechnologyDefinitions().At(iTech)->GetName();
            Reporting::AddString(*pkResults, 0x87150719u, text);
            return false;
        }
    }
    if (kPlayer.IsChopBanned(eFeature)) {
        if (!pkResults) return false;
        Localization::String text;
        text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_BANNED"));
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
        return false;
    }
    if (!pkResults) return true;
    pkResults->SetVariant(0x947248c1u, static_cast<uint>(eFeature));
    Localization::String text;
    pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
    if (pkPlot->HasFeatureBeenAdded()) {
        text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_SECOND_GROWTH"));
        text << pkFeature->GetName();
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
        return true;
    }

    const auto& removals = pkFeature->GetFeatureRemoveCollection();
    for (auto it = removals.begin(), end = removals.end(); it != end; ++it) {
        if (!(*it)->GetYieldReference()) continue;
        const auto* pkYield = (*it)->GetYieldReference();
        const int iBaseYield = (*it)->GetYield();
        const uint iYield = pkYield->GetCollectionIndex();
        int iProgress = kPlayer.GetTechs().GetPercentCompleteAllTechs();
        const int iCivicProgress = kPlayer.GetCulture().GetPercentCompleteAllCivics();
        if (iProgress < iCivicProgress) iProgress = iCivicProgress;
        int iAmount = Rules::Economic::Get().ComputeCostEscalation(
            CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iBaseYield,
            Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iProgress, &kPlayer);
        iAmount = Rules::Economic::Get().AdjustForGameSpeed(iAmount);
        if (const auto* pkCity = kPlayer.GetCities().FindClosest(pkPlot, true, kPlayer.GetID())) {
            iAmount = (pkCity->GetResources().GetHarvestBonusModifier() + 100) * iAmount / 100;
        }
        if (iYield == static_cast<uint>(GameCore::YIELD_CULTURE)) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_CULTURE_AMOUNT"));
            text << iAmount;
            text << Definitions::GetYieldDefinitions().At(iYield)->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        } else if (iYield == static_cast<uint>(GameCore::YIELD_FAITH)) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_FAITH_AMOUNT"));
            text << iAmount;
            text << Definitions::GetYieldDefinitions().At(iYield)->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        } else if (iYield == static_cast<uint>(GameCore::YIELD_FOOD)) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_FOOD_AMOUNT"));
            text << iAmount;
            text << Definitions::GetYieldDefinitions().At(iYield)->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        } else if (iYield == static_cast<uint>(GameCore::YIELD_GOLD)) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_GOLD_AMOUNT"));
            text << iAmount;
            text << Definitions::GetYieldDefinitions().At(iYield)->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        } else if (iYield == static_cast<uint>(GameCore::YIELD_PRODUCTION)) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_PRODUCTION_AMOUNT"));
            text << iAmount;
            text << Definitions::GetYieldDefinitions().At(iYield)->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        } else if (iYield == static_cast<uint>(GameCore::YIELD_SCIENCE)) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_SCIENCE_AMOUNT"));
            text << iAmount;
            text << Definitions::GetYieldDefinitions().At(iYield)->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
        }
    }
    text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_REMOVES_FEATURE"));
    text << Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature))->GetName();
    Reporting::AddString(*pkResults, 0xa3540d8du, text);
    return true;
}

// Linux XP2 RVA 0x2d18040
bool Builder::CanCityRemoveFeature(const Map::Plot::Instance * pkPlot, const City::Instance & kCity, bool bIgnorePlotOwner) const {
    if (!pkPlot) return false;
    if (!bIgnorePlotOwner && kCity.GetComponentID() != pkPlot->GetCityAttributes().GetOwningCity()) return false;
    return CanPlayerRemoveFeature(pkPlot, Context::Globals::GetPlayer(kCity.GetOwner()), false, nullptr);
}

// Linux XP2 RVA 0x2d188e0
bool Builder::CanUnitRemoveFeature(const Map::Plot::Instance * pkPlot, const Unit::Instance * pkUnit, bool bIsExclusionTest, Unit::Operations::ResultsType * pkResults) const {
    if (!pkPlot || !pkUnit || pkPlot->GetCityAttributes().GetDistrictType() != DistrictTypes{-1} ||
        pkPlot->GetImprovementType() != ImprovementTypes{-1}) return false;
    return CanPlayerRemoveFeature(pkPlot, Context::Globals::GetPlayer(pkUnit->GetOwner()), false, pkResults);
}

// Linux XP2 RVA 0x2d18950
bool Builder::CanUnitAddFeature(FeatureTypes eFeature, const Map::Plot::Instance * pkPlot, const Unit::Instance * pkUnit, bool bIsExclusionTest, Unit::Operations::ResultsType * pkResults) const {
    if (!pkPlot || !pkUnit || pkUnit->GetOwner() != pkPlot->GetOwner() ||
        Manager::Get().IsFlooded(pkPlot->GetIndex())) return false;
    return CanPlayerAddFeature(eFeature, pkPlot, Context::Globals::GetPlayer(pkUnit->GetOwner()), false, pkResults);
}

// Linux XP2 RVA 0x2d169c0
void Builder::SetNEOfRiver(Map::Plot::Instance * pkPlot, bool bNewValue, FlowDirectionTypes eRiverDir) {
    auto& data = pkPlot->m_kConstants;
    if (pkPlot->IsNEOfRiver() == bNewValue && data.m_eRiverSWFlowDirection == static_cast<int>(eRiverDir)) return;
    if (pkPlot->IsNEOfRiver() != bNewValue) {
        data.m_bNEOfRiver = bNewValue;
        pkPlot->UpdateRiverCrossing();
        auto* map = Context::Globals::EditMap();
        for (int i = 0; i < 6; ++i)
            if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), DirectionTypes{i}))
                adjacent->UpdateRiverCrossing();
        if (pkPlot->GetArea()) pkPlot->GetArea()->ChangeRiverEdgeCount(pkPlot->IsNEOfRiver() ? 1 : -1);
        SendRiverChangedEvent(pkPlot, DirectionTypes::DIRECTION_SOUTHWEST, bNewValue);
    }
    data.m_eRiverSWFlowDirection = static_cast<char>(eRiverDir);
}

// Linux XP2 RVA 0x2d16d50
void Builder::SetNEOfCliff(Map::Plot::Instance * pkPlot, bool bNewValue) {
    if (pkPlot->IsNEOfCliff() == bNewValue) return;
    pkPlot->m_kConstants.m_bNEOfCliff = bNewValue;
    pkPlot->UpdateCliffCrossing();
    auto* map = Context::Globals::EditMap();
    constexpr auto direction = DirectionTypes::DIRECTION_SOUTHWEST;
    if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), direction))
        adjacent->UpdateCliffCrossing();
    SendCliffChangedEvent(pkPlot, direction, bNewValue);
}

// Linux XP2 RVA 0x2d16b50
void Builder::SetWOfRiver(Map::Plot::Instance * pkPlot, bool bNewValue, FlowDirectionTypes eRiverDir) {
    auto& data = pkPlot->m_kConstants;
    if (pkPlot->IsWOfRiver() == bNewValue && data.m_eRiverEFlowDirection == static_cast<int>(eRiverDir)) return;
    if (pkPlot->IsWOfRiver() != bNewValue) {
        data.m_bWOfRiver = bNewValue;
        pkPlot->UpdateRiverCrossing();
        auto* map = Context::Globals::EditMap();
        for (int i = 0; i < 6; ++i)
            if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), DirectionTypes{i}))
                adjacent->UpdateRiverCrossing();
        if (pkPlot->GetArea()) pkPlot->GetArea()->ChangeRiverEdgeCount(pkPlot->IsWOfRiver() ? 1 : -1);
        SendRiverChangedEvent(pkPlot, DirectionTypes::DIRECTION_EAST, bNewValue);
    }
    data.m_eRiverEFlowDirection = static_cast<char>(eRiverDir);
}

// Linux XP2 RVA 0x2d16e80
void Builder::SetWOfCliff(Map::Plot::Instance * pkPlot, bool bNewValue) {
    if (pkPlot->IsWOfCliff() == bNewValue) return;
    pkPlot->m_kConstants.m_bWOfCliff = bNewValue;
    pkPlot->UpdateCliffCrossing();
    auto* map = Context::Globals::EditMap();
    constexpr auto direction = DirectionTypes::DIRECTION_EAST;
    if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), direction))
        adjacent->UpdateCliffCrossing();
    SendCliffChangedEvent(pkPlot, direction, bNewValue);
}

// Linux XP2 RVA 0x2d16c50
void Builder::SetNWOfRiver(Map::Plot::Instance * pkPlot, bool bNewValue, FlowDirectionTypes eRiverDir) {
    auto& data = pkPlot->m_kConstants;
    if (pkPlot->IsNWOfRiver() == bNewValue && data.m_eRiverSEFlowDirection == static_cast<int>(eRiverDir)) return;
    if (pkPlot->IsNWOfRiver() != bNewValue) {
        data.m_bNWOfRiver = bNewValue;
        pkPlot->UpdateRiverCrossing();
        auto* map = Context::Globals::EditMap();
        for (int i = 0; i < 6; ++i)
            if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), DirectionTypes{i}))
                adjacent->UpdateRiverCrossing();
        if (pkPlot->GetArea()) pkPlot->GetArea()->ChangeRiverEdgeCount(pkPlot->IsNWOfRiver() ? 1 : -1);
        SendRiverChangedEvent(pkPlot, DirectionTypes::DIRECTION_SOUTHEAST, bNewValue);
    }
    data.m_eRiverSEFlowDirection = static_cast<char>(eRiverDir);
}

// Linux XP2 RVA 0x2d16f20
void Builder::SetNWOfCliff(Map::Plot::Instance * pkPlot, bool bNewValue) {
    if (pkPlot->IsNWOfCliff() == bNewValue) return;
    pkPlot->m_kConstants.m_bNWOfCliff = bNewValue;
    pkPlot->UpdateCliffCrossing();
    auto* map = Context::Globals::EditMap();
    constexpr auto direction = DirectionTypes::DIRECTION_SOUTHEAST;
    if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), direction))
        adjacent->UpdateCliffCrossing();
    SendCliffChangedEvent(pkPlot, direction, bNewValue);
}

} // namespace GameCore::Map::Terrain
