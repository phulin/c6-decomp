#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "GameCore/Map/Terrain/Desert.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "GameCore/Definition/FeatureRemovalTech.inl"
#include <algorithm>
#include "Types/ArrayWrapper.inl"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/FeatureCheckOptions.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Terrain/LandmassContinentPair.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/City/Resources.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Feature_Remove.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Map/Plot/FeatureAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Definition/Continent.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/WorldBuilder/Terrain/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/CostProgressionModels.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/CostEscalation.inl"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/LandmassContinentPair.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/ShuffleArray.inl"
#include "GameCore/Unit/Instance.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameCore/Map/Terrain/Builder.cpp.h"

namespace Platform { int strcmp(const char*, const char*); }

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
    Reporting::Event::Send(0x13ae3a55, pkPlot->GetLocation(), static_cast<int>(eNewValue));
    Rules::Appeal::Get().Update(pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2d15950
void Builder::SetTerrainType(Map::Plot::Instance * pkPlot, TerrainTypes eNewValue, ContinentTypes eNewContinentValue) {
    if (!_SetTerrainType(pkPlot, eNewValue)) return;
    SetContinentType(pkPlot, eNewContinentValue);
    if (Context::Globals::GetMap()->GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) return;
    Reporting::Event::Send(0x13ae3a55, pkPlot->GetLocation(), static_cast<int>(eNewValue));
    Rules::Appeal::Get().Update(pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2d159f0
void Builder::SetContinentType(Map::Plot::Instance * pkPlot, ContinentTypes eType) {
    if (pkPlot->IsWater() && !pkPlot->IsLake()) {
        pkPlot->m_kConstants.m_eContinentType = static_cast<ContinentTypes>(-1);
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
    if (pkPlot->GetFeatureType() == static_cast<FeatureTypes>(-1)) return false;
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
    if (kFeature.eFeature != static_cast<FeatureTypes>(-1)) {
        const auto* feature = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(kFeature.eFeature));
        if (!feature) return false;
        if (feature->GetTiles() > 1) return GetMultiTileFeaturePlotList(pkPlot, kFeature, kOptions, aPlots);
        aPlots.push_back(pkPlot->GetIndex());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d15eb0
bool Builder::SetMultiTiledFeatureType(Map::Plot::Instance * pkPlot, Builder::FeatureParam kFeature) {
    PlotIndexArray plots;
    const auto* feature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(kFeature.eFeature));
    if (!feature) return false;
    feature->GetTiles();
    FeatureCheckOptions options;
    options.eIgnoreExistingFeature = true;
    if (GetMultiTileFeaturePlotList(pkPlot, kFeature, options, plots)) return SetMultiTiledFeatureType(plots, kFeature);
    return false;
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
    GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
    if (eFeature == static_cast<FeatureTypes>(-1)) return false;
    {
        const auto* const pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
        if (!pkFeature || !pkFeature->IsRemovable()) return false;
        if (Context::Globals::GetGame() && Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
        if (Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
            !Rules::Players::Get().IsAllowedToWorkFallout(kPlayer.GetID(), pkPlot->GetIndex())) return false;
        if (const auto* const pkRemoveTech = pkFeature->GetRemoveTechReference()) {
            const GameCore::TechTypes eTech =
                static_cast<GameCore::TechTypes>(pkRemoveTech->GetCollectionIndex());
            if (!kPlayer.GetTechs().HasTech(eTech)) {
                if (!pkResults) return false;
                Localization::String text = Localization::Lookup("LOC_OPERATION_HARVEST_REQUIRES_TECH");
                text << Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech))->GetName();
                Reporting::AddString(*pkResults, 0x87150719u, text);
                return false;
            }
        }
    }
    if (kPlayer.IsChopBanned(eFeature)) {
        if (!pkResults) return false;
        Localization::String text;
        text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_BANNED"));
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
        return false;
    }
    if (pkResults) {
        pkResults->SetVariant(0x947248c1u, static_cast<uint>(eFeature));
        Localization::String text;
        const auto* const pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
        if (pkPlot->HasFeatureBeenAdded()) {
            text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_SECOND_GROWTH"));
            text << pkFeature->GetName();
            Reporting::AddString(*pkResults, 0xa3540d8du, text);
            return true;
        }

        const auto& kFeatureRemoveCollection = pkFeature->GetFeatureRemoveCollection();
        for (const auto* const& pkFeatureRemove : kFeatureRemoveCollection) {
            if (!pkFeatureRemove->GetYieldReference()) continue;
            const auto* const pYield = pkFeatureRemove->GetYieldReference();
            int iValue = pkFeatureRemove->GetYield();
            GameCore::YieldTypes eYield = static_cast<GameCore::YieldTypes>(pYield->GetCollectionIndex());
            int iPercentResearched = std::max(kPlayer.GetTechs().GetPercentCompleteAllTechs(),
                kPlayer.GetCulture().GetPercentCompleteAllCivics());
            iValue = Rules::Economic::Get().ComputeCostEscalation(
                CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS, iValue,
                Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, &kPlayer);
            iValue = Rules::Economic::Get().AdjustForGameSpeed(iValue);
            auto* pkCity = kPlayer.GetCities().FindClosest(pkPlot, true, kPlayer.GetID());
            if (pkCity) {
                int iBonusModifier = pkCity->GetResources().GetHarvestBonusModifier();
                iValue = iValue * (100 + iBonusModifier) / 100;
            }
            if (eYield == GameCore::YIELD_CULTURE) {
                text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_CULTURE_AMOUNT"));
                text << iValue;
                text << Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            } else if (eYield == GameCore::YIELD_FAITH) {
                text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_FAITH_AMOUNT"));
                text << iValue;
                text << Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            } else if (eYield == GameCore::YIELD_FOOD) {
                text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_FOOD_AMOUNT"));
                text << iValue;
                text << Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            } else if (eYield == GameCore::YIELD_GOLD) {
                text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_GOLD_AMOUNT"));
                text << iValue;
                text << Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            } else if (eYield == GameCore::YIELD_PRODUCTION) {
                text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_PRODUCTION_AMOUNT"));
                text << iValue;
                text << Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            } else if (eYield == GameCore::YIELD_SCIENCE) {
                text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_YIELDS_SCIENCE_AMOUNT"));
                text << iValue;
                text << Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield))->GetName();
                Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }
        }
        text = static_cast<const Localization::String&>(Localization::Lookup("LOC_OPERATION_REMOVE_FEATURE_REMOVES_FEATURE"));
        text << Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature))->GetName();
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
        return true;
    }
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
    if (!pkPlot || !pkUnit || pkPlot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1) ||
        pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) return false;
    return CanPlayerRemoveFeature(pkPlot, Context::Globals::GetPlayer(pkUnit->GetOwner()), false, pkResults);
}

// Linux XP2 RVA 0x2d18950
bool Builder::CanUnitAddFeature(FeatureTypes eFeature, const Map::Plot::Instance * pkPlot, const Unit::Instance * pkUnit, bool bIsExclusionTest, Unit::Operations::ResultsType * pkResults) const {
    if (!pkPlot) return false;
    if (!pkUnit) return false;
    if (pkUnit->GetOwner() == pkPlot->GetOwner() ||
        Manager::Get().IsFlooded(pkPlot->GetIndex())) return CanPlayerAddFeature(eFeature, pkPlot, Context::Globals::GetPlayer(pkUnit->GetOwner()), false, pkResults);
    return false;
}

// Linux XP2 RVA 0x2d169c0
void Builder::SetNEOfRiver(Map::Plot::Instance * pkPlot, bool bNewValue, FlowDirectionTypes eRiverDir) {
    if (pkPlot->IsNEOfRiver() == bNewValue && static_cast<int>(eRiverDir) == pkPlot->m_kConstants.m_eRiverSWFlowDirection) return;
    if (pkPlot->IsNEOfRiver() != bNewValue) {
        pkPlot->m_kConstants.m_bNEOfRiver = bNewValue;
        pkPlot->UpdateRiverCrossing();
        auto* map = Context::Globals::EditMap();
        for (int i = 0; i < 6; ++i)
            if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(i)))
                adjacent->UpdateRiverCrossing();
        if (pkPlot->GetArea()) pkPlot->GetArea()->ChangeRiverEdgeCount(pkPlot->IsNEOfRiver() ? 1 : -1);
        SendRiverChangedEvent(pkPlot, DirectionTypes::DIRECTION_SOUTHWEST, bNewValue);
    }
    pkPlot->m_kConstants.m_eRiverSWFlowDirection = static_cast<char>(eRiverDir);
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
    if (pkPlot->IsWOfRiver() == bNewValue && static_cast<int>(eRiverDir) == pkPlot->m_kConstants.m_eRiverEFlowDirection) return;
    if (pkPlot->IsWOfRiver() != bNewValue) {
        pkPlot->m_kConstants.m_bWOfRiver = bNewValue;
        pkPlot->UpdateRiverCrossing();
        auto* map = Context::Globals::EditMap();
        for (int i = 0; i < 6; ++i)
            if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(i)))
                adjacent->UpdateRiverCrossing();
        if (pkPlot->GetArea()) pkPlot->GetArea()->ChangeRiverEdgeCount(pkPlot->IsWOfRiver() ? 1 : -1);
        SendRiverChangedEvent(pkPlot, DirectionTypes::DIRECTION_EAST, bNewValue);
    }
    pkPlot->m_kConstants.m_eRiverEFlowDirection = static_cast<char>(eRiverDir);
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
    if (pkPlot->IsNWOfRiver() == bNewValue && static_cast<int>(eRiverDir) == pkPlot->m_kConstants.m_eRiverSEFlowDirection) return;
    if (pkPlot->IsNWOfRiver() != bNewValue) {
        pkPlot->m_kConstants.m_bNWOfRiver = bNewValue;
        pkPlot->UpdateRiverCrossing();
        auto* map = Context::Globals::EditMap();
        for (int i = 0; i < 6; ++i)
            if (auto* adjacent = map->EditAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(i)))
                adjacent->UpdateRiverCrossing();
        if (pkPlot->GetArea()) pkPlot->GetArea()->ChangeRiverEdgeCount(pkPlot->IsNWOfRiver() ? 1 : -1);
        SendRiverChangedEvent(pkPlot, DirectionTypes::DIRECTION_SOUTHEAST, bNewValue);
    }
    pkPlot->m_kConstants.m_eRiverSEFlowDirection = static_cast<char>(eRiverDir);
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


// Linux XP2 RVA 0x2d19650
static bool ContainsIndex(int iIndex, const PlotIndexArray& aPlots) {
    for (auto it = aPlots.begin(), end = aPlots.end(); it != end; ++it)
        if (*it == iIndex) return true;
    return false;
}

// Linux XP2 RVA 0x2d195a0
static bool HasAdjacentLake(const Map::Instance* pkMap, const PlotIndexArray& aPlots) {
    for (auto it = aPlots.begin(), end = aPlots.end(); it != end; ++it) {
        const PlotCoord location = pkMap->GetPlotXY(*it);
        for (int iDirection = 0; iDirection < 6; ++iDirection) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(location, static_cast<DirectionTypes>(iDirection));
            if (pkAdjacentPlot && !ContainsIndex(pkAdjacentPlot->GetIndex(), aPlots) && pkAdjacentPlot->IsLake())
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d16800
const Map::Plot::Instance* Builder::GetInlandCorner(const Map::Plot::Instance* pkPlot) {
    int aiShuffle[4];
    Utilities::MakeShuffledArray(aiShuffle, 4, GetRandom());
    const auto* pkMap = Context::Globals::GetMap();
    for (int i = 0; i < 4; ++i) {
        const Map::Plot::Instance* pkCandidate = nullptr;
        switch (aiShuffle[i]) {
        case 0:
            pkCandidate = pkMap->GetPlotCheckInvalid(pkPlot->GetX(), pkPlot->GetY());
            break;
        case 1:
            pkCandidate = pkMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(0));
            break;
        case 2:
            pkCandidate = pkMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(5));
            break;
        case 3:
            pkCandidate = pkMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(4));
            break;
        }
        if (pkCandidate && !HasCoastAtSECorner(pkCandidate)) return pkCandidate;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d16fc0
void Builder::SetCliffOnEdge(Map::Plot::Instance* pkPlot, DirectionTypes eDirection, bool bNewValue) {
    if (!pkPlot || eDirection == static_cast<DirectionTypes>(-1)) return;
    auto* pkMap = &Map::EditInstance();
    const DirectionTypes eOppositeDirection = Hexspace::Direction::TurnAround(static_cast<int>(eDirection));
    auto* pkOppositePlot = pkMap->EditAdjacentPlot(pkPlot->GetLocation(), eOppositeDirection);
    if (!pkOppositePlot) return;
    switch (eDirection) {
    case static_cast<DirectionTypes>(0):
        SetNEOfCliff(pkOppositePlot, bNewValue);
        break;
    case static_cast<DirectionTypes>(1):
        SetWOfCliff(pkPlot, bNewValue);
        break;
    case static_cast<DirectionTypes>(2):
        SetNWOfCliff(pkPlot, bNewValue);
        break;
    case static_cast<DirectionTypes>(3):
        SetNEOfCliff(pkPlot, bNewValue);
        break;
    case static_cast<DirectionTypes>(4):
        SetWOfCliff(pkOppositePlot, bNewValue);
        break;
    case static_cast<DirectionTypes>(5):
        SetNWOfCliff(pkOppositePlot, bNewValue);
        break;
    }
}

// Linux XP2 RVA 0x2d17090
ContinentTypes Builder::GetClosestContinentType(PlotCoord kLocation) const {
    const auto* pkMap = Context::Globals::GetMap();
    const uint uiLargestDimension = pkMap->GetGridWidth() > pkMap->GetGridHeight()
        ? pkMap->GetGridWidth() : pkMap->GetGridHeight();
    const uint uiRingCount = (uiLargestDimension & 1) + uiLargestDimension / 2;
    ContinentTypes eType = static_cast<ContinentTypes>(-1);
    for (uint uiRing = 1; uiRing <= uiRingCount; ++uiRing) {
        // Linux XP2 RVA 0x2d19770
        pkMap->IterateRing(kLocation, uiRing, [&eType](const Map::Plot::Instance* pkPlot) {
            if (eType == static_cast<ContinentTypes>(-1) &&
                pkPlot->GetContinentType() != static_cast<ContinentTypes>(-1))
                eType = pkPlot->GetContinentType();
        });
        if (eType != static_cast<ContinentTypes>(-1)) break;
    }
    return eType;
}

// Linux XP2 RVA 0x2d17170
PlotCoord Builder::GetClosestWater(PlotCoord kLocation, WaterSearchOptions eOptions, int iRange) const {
    const auto* pkMap = Context::Globals::GetMap();
    uint uiLargestDimension;
    if (pkMap->GetGridWidth() > pkMap->GetGridHeight()) uiLargestDimension = pkMap->GetGridWidth();
    else uiLargestDimension = pkMap->GetGridHeight();
    uint uiRingCount = (uiLargestDimension & 1) + uiLargestDimension / 2;
    if (iRange > 0 && static_cast<uint>(iRange) < uiRingCount) uiRingCount = static_cast<uint>(iRange);

    const uint uiOptions = static_cast<uint>(eOptions);
    const bool bCanBeLake = (uiOptions & 2) != 0;
    const bool bCanBeOcean = (uiOptions & 1) != 0;
    const bool bCanBeShallow = (uiOptions & 4) != 0;
    const bool bCanBeDeep = (uiOptions & 8) != 0;
    const bool bFavorOcean = (uiOptions & 16) != 0;
    const bool bFavorLake = (uiOptions & 32) != 0;
    const Map::Plot::Instance* pkBest = nullptr;
    const Map::Plot::Instance* pkPossibleBest = nullptr;

    for (uint uiRing = 1; uiRing <= uiRingCount; ++uiRing) {
        const Map::Plot::Instance* pkBestLake = nullptr;
        const Map::Plot::Instance* pkBestOcean = nullptr;
        pkMap->IterateRing(kLocation, uiRing,
            // Linux XP2 RVA 0x2d19880
            [bCanBeLake, bCanBeOcean, bCanBeShallow, bCanBeDeep, &pkBestLake, &pkBestOcean](const Map::Plot::Instance* pkPlot) {
                if (!pkPlot->IsWater()) return;
                if (pkPlot->IsLake()) {
                    if (!bCanBeLake || pkBestLake) return;
                    if (pkPlot->IsShallowWater()) {
                        if (!bCanBeShallow) return;
                    } else if (!bCanBeDeep) return;
                    pkBestLake = pkPlot;
                } else {
                    if (!bCanBeOcean || pkBestOcean) return;
                    if (pkPlot->IsShallowWater()) {
                        if (!bCanBeShallow) return;
                    } else if (!bCanBeDeep) return;
                    pkBestOcean = pkPlot;
                }
            });

        if (pkBestOcean) {
            if (bFavorLake) {
                // XP2 keeps the lake candidate as fallback even in the ocean branch.
                if (!pkPossibleBest) pkPossibleBest = pkBestLake;
            } else {
                pkBest = pkBestOcean;
                break;
            }
        }
        if (pkBestLake) {
            if (bFavorOcean) {
                if (!pkPossibleBest) pkPossibleBest = pkBestLake;
            } else {
                pkBest = pkBestLake;
                break;
            }
        }
    }
    if (pkBest) return pkBest->GetLocation();
    if (pkPossibleBest) return pkPossibleBest->GetLocation();
    return PlotCoord();
}

// Linux XP2 RVA 0x2d194c0
ContinentTypes Builder::FindClosestPrimaryContinent(
    Map::Landmass::Instance* pkLandmass,
    eastl::vector<LandmassContinentPair, eastl::allocator>& aLargestLandmasses) {
    const auto* pkMap = Context::Globals::GetMap();
    int iClosestDistance = 0x7fffffff;
    ContinentTypes eClosestContinent = static_cast<ContinentTypes>(-1);
    const PlotCoord kCentroid = pkLandmass->GetCentroid();
    for (const auto kLandmass : aLargestLandmasses) {
        const int iLandmassID = kLandmass.m_iLandmassID;
        const ContinentTypes eContinentType = kLandmass.m_eContinentType;
        const auto* pkThisLandmass = pkMap->GetLandmasses().Get(iLandmassID);
        if (!pkThisLandmass) continue;
        const PlotCoord kThisCentroid = pkThisLandmass->GetCentroid();
        const int iDistance = pkMap->GetPlotDistance(kCentroid, kThisCentroid);
        if (iDistance < iClosestDistance) {
            eClosestContinent = eContinentType;
            iClosestDistance = iDistance;
        }
    }
    return eClosestContinent;
}

// Linux XP2 RVA 0x2d18b10
bool Builder::GetMultiTileFeaturePlotList_Shape_TwoAdjacent(
    PlotCoord kAnchorLocation, const Definition::FeatureReference pkFeature,
    FeatureParam kFeature, FeatureCheckOptions kOptions, PlotIndexArray& aOutputPlots) const {
    const auto* pkMap = &Map::Get();
    const bool bIsLake = pkFeature->IsLake();
    const auto check = [kAnchorLocation, kOptions, bIsLake, pkMap, &aOutputPlots, this](
        FeatureTypes eFeature, DirectionTypes eDirection) {
        const auto* pkNewPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eDirection);
        if (!pkNewPlot || !CanHaveFeature(pkNewPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        aOutputPlots.push_back(pkNewPlot->GetIndex());
        if (bIsLake) HasAdjacentLake(pkMap, aOutputPlots);
        return true;
    };
    if (kFeature.eDirection != static_cast<DirectionTypes>(-1)) return check(kFeature.eFeature, kFeature.eDirection);
    for (int iDirection = 0; iDirection < 6; ++iDirection)
        if (check(kFeature.eFeature, static_cast<DirectionTypes>(iDirection))) return true;
    return false;
}

// Linux XP2 RVA 0x2d18c70
bool Builder::GetMultiTileFeaturePlotList_Shape_ThreeAdjacent(
    PlotCoord kAnchorLocation, const Definition::FeatureReference,
    FeatureParam kFeature, FeatureCheckOptions kOptions, PlotIndexArray& aOutputPlots) const {
    const auto* pkMap = &Map::Get();
    const auto check = [kAnchorLocation, kOptions, pkMap, &aOutputPlots, this](
        FeatureTypes eFeature, DirectionTypes eDirection) {
        const auto* pkFirstPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eDirection);
        if (!pkFirstPlot || !CanHaveFeature(pkFirstPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        const auto* pkSecondPlot = pkMap->GetAdjacentPlot(pkFirstPlot->GetX(), pkFirstPlot->GetY(), eDirection);
        if (!pkSecondPlot || !CanHaveFeature(pkSecondPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        aOutputPlots.push_back(pkFirstPlot->GetIndex());
        aOutputPlots.push_back(pkSecondPlot->GetIndex());
        return true;
    };
    if (kFeature.eDirection != static_cast<DirectionTypes>(-1)) return check(kFeature.eFeature, kFeature.eDirection);
    for (int iDirection = 0; iDirection < 6; ++iDirection)
        if (check(kFeature.eFeature, static_cast<DirectionTypes>(iDirection))) return true;
    return false;
}

// Linux XP2 RVA 0x2d18e40
bool Builder::GetMultiTileFeaturePlotList_Shape_ThreeTriangle(
    PlotCoord kAnchorLocation, const Definition::FeatureReference pkFeature,
    FeatureParam kFeature, FeatureCheckOptions kOptions, PlotIndexArray& aOutputPlots) const {
    const auto* pkMap = &Map::Get();
    const bool bIsLake = pkFeature->IsLake();
    const auto check = [kAnchorLocation, kOptions, bIsLake, pkMap, &aOutputPlots, this](
        FeatureTypes eFeature, DirectionTypes eDirection) {
        const auto* pkFirstPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eDirection);
        if (!pkFirstPlot || !CanHaveFeature(pkFirstPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        const DirectionTypes eTurnRight = Hexspace::Direction::TurnRight(static_cast<int>(eDirection));
        const auto* pkSecondPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eTurnRight);
        if (!pkSecondPlot || !CanHaveFeature(pkSecondPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        aOutputPlots.push_back(pkFirstPlot->GetIndex());
        aOutputPlots.push_back(pkSecondPlot->GetIndex());
        if (bIsLake) HasAdjacentLake(pkMap, aOutputPlots);
        return true;
    };
    if (kFeature.eDirection != static_cast<DirectionTypes>(-1)) return check(kFeature.eFeature, kFeature.eDirection);
    for (int iDirection = 0; iDirection < 6; ++iDirection)
        if (check(kFeature.eFeature, static_cast<DirectionTypes>(iDirection))) return true;
    return false;
}

// Linux XP2 RVA 0x2d19020
bool Builder::GetMultiTileFeaturePlotList_Shape_FourL(
    PlotCoord kAnchorLocation, const Definition::FeatureReference,
    FeatureParam kFeature, FeatureCheckOptions kOptions, PlotIndexArray& aOutputPlots) const {
    const auto* pkMap = &Map::Get();
    const auto check = [kAnchorLocation, kOptions, pkMap, &aOutputPlots, this](
        FeatureTypes eFeature, DirectionTypes eDirection) {
        const auto* pkFirstPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eDirection);
        if (!pkFirstPlot || !CanHaveFeature(pkFirstPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        const auto* pkSecondPlot = pkMap->GetAdjacentPlot(pkFirstPlot->GetX(), pkFirstPlot->GetY(), eDirection);
        if (!pkSecondPlot || !CanHaveFeature(pkSecondPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        const DirectionTypes eTurnLeft = Hexspace::Direction::TurnLeft(static_cast<int>(eDirection));
        const auto* pkThirdPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eTurnLeft);
        if (!pkThirdPlot || !CanHaveFeature(pkThirdPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        aOutputPlots.push_back(pkFirstPlot->GetIndex());
        aOutputPlots.push_back(pkSecondPlot->GetIndex());
        aOutputPlots.push_back(pkThirdPlot->GetIndex());
        return true;
    };
    if (kFeature.eDirection != static_cast<DirectionTypes>(-1)) return check(kFeature.eFeature, kFeature.eDirection);
    for (int iDirection = 0; iDirection < 6; ++iDirection)
        if (check(kFeature.eFeature, static_cast<DirectionTypes>(iDirection))) return true;
    return false;
}

// Linux XP2 RVA 0x2d19260
bool Builder::GetMultiTileFeaturePlotList_Shape_FourParallelogram(
    PlotCoord kAnchorLocation, const Definition::FeatureReference pkFeature,
    FeatureParam kFeature, FeatureCheckOptions kOptions, PlotIndexArray& aOutputPlots) const {
    const auto* pkMap = &Map::Get();
    const bool bIsLake = pkFeature->IsLake();
    const auto check = [kAnchorLocation, kOptions, bIsLake, pkMap, &aOutputPlots, this](
        FeatureTypes eFeature, DirectionTypes eDirection) {
        const auto* pkFirstPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eDirection);
        if (!pkFirstPlot || !CanHaveFeature(pkFirstPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        const DirectionTypes eTurnRight = Hexspace::Direction::TurnRight(static_cast<int>(eDirection));
        const auto* pkSecondPlot = pkMap->GetAdjacentPlot(kAnchorLocation.x, kAnchorLocation.y, eTurnRight);
        if (!pkSecondPlot || !CanHaveFeature(pkSecondPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        const auto* pkThirdPlot = pkMap->GetAdjacentPlot(pkSecondPlot->GetX(), pkSecondPlot->GetY(), eDirection);
        if (!pkThirdPlot || !CanHaveFeature(pkThirdPlot, FeatureParam(eFeature, static_cast<DirectionTypes>(-1)), kOptions))
            return false;
        aOutputPlots.push_back(pkFirstPlot->GetIndex());
        aOutputPlots.push_back(pkSecondPlot->GetIndex());
        aOutputPlots.push_back(pkThirdPlot->GetIndex());
        if (bIsLake) HasAdjacentLake(pkMap, aOutputPlots);
        return true;
    };
    if (kFeature.eDirection != static_cast<DirectionTypes>(-1)) return check(kFeature.eFeature, kFeature.eDirection);
    for (int iDirection = 0; iDirection < 6; ++iDirection)
        if (check(kFeature.eFeature, static_cast<DirectionTypes>(iDirection))) return true;
    return false;
}

} // namespace GameCore::Map::Terrain


namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d162b0
bool Builder::GetMultiTileFeaturePlotList(const Map::Plot::Instance* pkPlot, FeatureParam kFeature,
                                          FeatureCheckOptions kOptions, PlotIndexArray& aOutputPlots) const {
    aOutputPlots.clear();
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(kFeature.eFeature));
    const int iTiles = pkFeature->GetTiles();
    const auto* pkMap = Context::Globals::GetMap();
    kOptions.eCheckMultiTiled = false;
    if (CanHaveFeature(pkPlot, kFeature, kOptions)) {
        aOutputPlots.push_back(pkPlot->GetIndex());
        const char* szCustomPlacement = pkFeature->GetCustomPlacement();
        if (kFeature.eDirection == static_cast<DirectionTypes>(-1) && szCustomPlacement &&
            Context::Globals::GetConfiguration()->GetMapConfiguration().IsWorldBuilder()) {
            const auto eResult = WorldBuilder::Terrain::GetCustomPlacementPlots(
                pkMap, pkPlot, kFeature.eFeature, szCustomPlacement, &aOutputPlots, nullptr);
            if (eResult != WorldBuilder::Terrain::PlacementResult::NO_CUSTOM_PLACEMENT_RULE)
                return eResult == WorldBuilder::Terrain::PlacementResult::CUSTOM_PLACEMENT_RULE_SUCCEEDED;
        }
        const PlotCoord kThisPlotLocation = pkPlot->GetLocation();
        if (iTiles == 2)
            return GetMultiTileFeaturePlotList_Shape_TwoAdjacent(kThisPlotLocation, pkFeature, kFeature, kOptions, aOutputPlots);
        if (iTiles == 3) {
            if (szCustomPlacement && Platform::strcmp(szCustomPlacement, "PLACEMENT_ZHANGYE_DANXIA") == 0)
                return GetMultiTileFeaturePlotList_Shape_ThreeAdjacent(kThisPlotLocation, pkFeature, kFeature, kOptions, aOutputPlots);
            return GetMultiTileFeaturePlotList_Shape_ThreeTriangle(kThisPlotLocation, pkFeature, kFeature, kOptions, aOutputPlots);
        }
        if (iTiles == 4) {
            if (szCustomPlacement && Platform::strcmp(szCustomPlacement, "PLACEMENT_RORAIMA") == 0)
                return GetMultiTileFeaturePlotList_Shape_FourL(kThisPlotLocation, pkFeature, kFeature, kOptions, aOutputPlots);
            return GetMultiTileFeaturePlotList_Shape_FourParallelogram(kThisPlotLocation, pkFeature, kFeature, kOptions, aOutputPlots);
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d15b60
bool Builder::_SetFeatureType(Map::Plot::Instance* pkPlot, FeatureParam kFeature, uint uiMultiTileIndex) {
    const Definition::Feature* pkDefinition = nullptr;
    if (kFeature.eFeature != static_cast<FeatureTypes>(-1)) {
        pkDefinition = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(kFeature.eFeature));
        if (!pkDefinition) return false;
        kFeature.eFeature = FeatureTypes(static_cast<int>(pkDefinition->GetCollectionIndex()));
        if (kFeature.eFeature != static_cast<FeatureTypes>(-1) && pkDefinition->GetTiles() > 1 && !uiMultiTileIndex)
            return SetMultiTiledFeatureType(pkPlot, kFeature);
    }
    if (kFeature.eFeature != static_cast<FeatureTypes>(-1) && pkDefinition->GetTiles() == 1 && pkDefinition->IsLake())
        SetTerrainType(pkPlot, static_cast<TerrainTypes>(15));

    const FeatureTypes eOldFeature = pkPlot->GetFeatureType();
    if (eOldFeature != kFeature.eFeature) {
        if (eOldFeature != static_cast<FeatureTypes>(-1)) RemoveFeature(pkPlot, 0);
        pkPlot->m_kVariants.m_eFeatureType = static_cast<int16>(kFeature.eFeature);
        Feature::Manager::Edit().OnFeatureChanged(pkPlot->GetIndex(), kFeature.eFeature, eOldFeature);
        if (kFeature.eFeature != static_cast<FeatureTypes>(-1)) {
            pkPlot->EditFeature().SetDirection(kFeature.eDirection);
            if (uiMultiTileIndex <= 1 && pkDefinition->IsNaturalWonder()) {
                Map::EditInstance().ChangeNaturalWonderCount(1);
                if (auto* pkArea = pkPlot->GetArea()) pkArea->ChangeNaturalWonderCount(1);
            }
        }
        OnTerrainOrFeatureChanged(pkPlot);
        Context::Globals::GetGame()->GetSignals().OnFeaturePlaced.Dispatch(pkPlot, kFeature.eFeature);
        Context::Globals::GetGame()->GetSignals().OnFeatureRemoved.Dispatch(pkPlot, eOldFeature);
        if (!Map::GetInstance().GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled() &&
            kFeature.eFeature != static_cast<FeatureTypes>(-1)) {
            Reporting::Event::Send(0xb39c906a, pkPlot->GetLocation(), static_cast<int>(kFeature.eFeature));
            Reporting::Event::Send(0xf7807ff9, pkPlot->GetLocation(), static_cast<int>(kFeature.eFeature));
            const auto& kVisibility = Map::GetInstance().GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver());
            const auto eState = kVisibility.GetRevealedState(pkPlot->GetIndex());
            if (eState == RevealedState::VISIBLE)
                Reporting::Event::Send(0x878cd252, pkPlot->GetLocation(), static_cast<int>(eState));
            Rules::Appeal::Get().Update(pkPlot->GetLocation());
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d15f60
void Builder::RemoveFeature(Map::Plot::Instance* pkPlot, uint uiMultiTileIndex) {
    if (pkPlot->GetFeatureType() == static_cast<FeatureTypes>(-1)) return;
    const FeatureTypes eOldFeature = pkPlot->GetFeatureType();
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eOldFeature));
    if (!pkFeature) return;
    const auto* pkLayout = pkPlot->GetFeatureLayout();
    if (!uiMultiTileIndex && pkLayout) {
        const uint uiFeatureLayoutIndex = pkPlot->GetFeatureLayoutIndex();
        uint uiPlotLayoutIndex = 1;
        for (const auto iPlot : pkLayout->GetPlots()) {
            if (auto* pkLoopPlot = Map::EditInstance().EditPlot(iPlot))
                RemoveFeature(pkLoopPlot, uiPlotLayoutIndex);
            ++uiPlotLayoutIndex;
        }
        Map::EditInstance().EditFeaturePlots();
        FeaturePlots::DeallocateLayout(uiFeatureLayoutIndex);
        return;
    }
    pkPlot->m_kVariants.m_eFeatureType = -1;
    pkPlot->SetFeatureLayoutIndex(0);
    pkPlot->EditFeature().SetDirection(static_cast<DirectionTypes>(-1));
    if (uiMultiTileIndex <= 1 && pkFeature->IsNaturalWonder()) {
        Map::EditInstance().ChangeNaturalWonderCount(-1);
        if (auto* pkArea = pkPlot->GetArea()) pkArea->ChangeNaturalWonderCount(-1);
    }
    if (pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) {
        const auto* pkImprovement = Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(pkPlot->GetImprovementType()));
        if (pkImprovement->GetValidFeatures().Contains(pkFeature))
            Map::EditInstance().GetImprovementBuilder().SetImprovementType(
                pkPlot, static_cast<ImprovementTypes>(-1), static_cast<PlayerTypes>(-1), static_cast<DirectionTypes>(-1), false);
    }
    OnTerrainOrFeatureChanged(pkPlot);
    if (!Context::Globals::GetMap()->GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
        Reporting::Event::Send(0xda20b653, pkPlot->GetLocation(), static_cast<int>(eOldFeature));
        Rules::Appeal::Get().Update(pkPlot->GetLocation());
    }
}

// Linux XP2 RVA 0x2d16610
bool Builder::SetMultiTiledFeatureType(const PlotIndexArray& aPlots, FeatureParam kFeature) {
    const auto* pkFeature = Definitions::GetFeatureDefinitions().Find(static_cast<uint>(kFeature.eFeature));
    if (pkFeature) {
        const int iTiles = pkFeature->GetTiles();
        const int iSize = static_cast<int>(aPlots.size());
        static_cast<void>(iTiles);
        static_cast<void>(iSize);
        auto& kMap = Map::EditInstance();
        FeatureTypes eOldFeature = static_cast<FeatureTypes>(-1);
        if (aPlots.size()) {
            if (auto* pkOldPlot = kMap.EditPlot(aPlots[0]))
                eOldFeature = pkOldPlot->GetFeatureType();
        }
        for (int iIndex : aPlots) {
            auto* pkNewPlot = kMap.EditPlot(iIndex);
            RemoveFeature(pkNewPlot, 0);
            if (kFeature.eFeature != static_cast<FeatureTypes>(-1) && pkFeature->IsLake())
                SetTerrainType(pkNewPlot, static_cast<TerrainTypes>(15));
        }
        kMap.EditFeaturePlots();
        const uint uiFeatureLayoutIndex = FeaturePlots::AllocateLayout();
        kMap.EditFeaturePlots();
        auto* pkLayout = FeaturePlots::EditLayout(uiFeatureLayoutIndex);
        bool bResult = true;
        uint uiFeatureSectionIndex = 1;
        for (int iIndex : aPlots) {
            auto* pkNewPlot = kMap.EditPlot(iIndex);
            bResult &= _SetFeatureType(pkNewPlot, kFeature, uiFeatureSectionIndex);
            ++uiFeatureSectionIndex;
            pkLayout->Add(iIndex);
            pkNewPlot->SetFeatureLayoutIndex(uiFeatureLayoutIndex);
        }
        Feature::Manager::Edit().OnFeatureChanged(aPlots, kFeature.eFeature, eOldFeature);
        return bResult;
    }
    return false;
}

// Linux XP2 RVA 0x2d189f0
bool Builder::CanPlayerAddFeature(FeatureTypes eFeature, const Map::Plot::Instance* pkPlot,
                                  const GameCore::Player::Instance& kPlayer, bool, Unit::Operations::ResultsType* pkResults) const {
    if (!pkPlot) return false;
    if (!CanHaveFeature(pkPlot, eFeature) ||
        pkPlot->GetFeatureType() != static_cast<FeatureTypes>(-1)) return false;
    if (pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) return false;
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
    if (!pkFeature) return false;
    const auto* pkAddCivic = pkFeature->GetAddCivicReference();
    if (!pkAddCivic) return true;
    const CivicTypes eCivic = static_cast<CivicTypes>(static_cast<int>(pkAddCivic->GetCollectionIndex()));
    if (kPlayer.GetCulture().HasCivic(eCivic) || kPlayer.GetCulture().HasFeaturesModifiedUnlock(eFeature)) return true;
    if (!pkResults) return false;
    Localization::String text = Localization::Lookup("LOC_OPERATION_PLANT_REQUIRES_CIVIC");
    text << Definitions::GetCivicDefinitions().At(static_cast<uint>(eCivic))->GetName();
    Reporting::AddString(*pkResults, 0x87150719u, text);
    return false;
}

} // namespace GameCore::Map::Terrain


namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2d17d50
bool Builder::NaturalWonderDistanceCheck(const Map::Plot::Instance* pkPlot, FeatureTypes eFeature) const {
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
    const int iMinNW = pkFeature->GetMinDistanceNW();
    if (iMinNW > 0) {
        const auto* pkMap = Context::Globals::GetMap();
        const PlotCoord kLocation = pkPlot->GetLocation();
        for (int dY = -iMinNW; iMinNW >= dY; ++dY) {
            for (int dX = -iMinNW; iMinNW >= dX; ++dX) {
                const auto* pkNewPlot = pkMap->GetPlotFromDelta(kLocation, dX, dY);
                if (!pkNewPlot || !pkNewPlot->IsNaturalWonder()) continue;
                const PlotCoord kNewLocation = pkNewPlot->GetLocation();
                if (pkMap->GetPlotDistance(kLocation, kNewLocation) <= iMinNW) return false;
            }
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x2d17ee0
bool Builder::IsNearFeature(const Map::Plot::Instance* pkPlot, FeatureTypes eNearToFeature) const {
    const auto* pkMap = Context::Globals::GetMap();
    const FixedPointT<8> xAvoidance(Context::Globals::GetParameters()->AVOID_FEATURE_MAX_MULTIPLIER());
    const int iMaxThreshold = Context::Globals::GetParameters()->AVOID_FEATURE_MAX_THRESHOLD();
    int iMax = (FixedPointT<8>(pkMap->GetPlotCount()) * xAvoidance).Floor();
    if (iMax > iMaxThreshold) iMax = iMaxThreshold;
    const PlotCoord kLocation = pkPlot->GetLocation();
    for (int dY = -iMax; iMax >= dY; ++dY) {
        for (int dX = -iMax; iMax >= dX; ++dX) {
            const auto* pkNewPlot = pkMap->GetPlotFromDelta(kLocation, dX, dY);
            if (pkNewPlot && pkNewPlot != pkPlot) {
                if (pkNewPlot->GetFeatureType() == eNearToFeature) {
                    if (pkMap->GetPlotDistance(kLocation, pkNewPlot->GetLocation()) <= iMax)
                        return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d176c0
bool Builder::CanHaveFeature(const Map::Plot::Instance* pkPlot, FeatureParam kFeature,
                             FeatureCheckOptions kOptions) const {
    bool bIsRiver = false;
    if (kFeature.eFeature == static_cast<FeatureTypes>(-1)) return true;
    if (pkPlot->GetFeatureType() != static_cast<FeatureTypes>(-1) && !static_cast<bool>(kOptions.eIgnoreExistingFeature))
        return false;
    if (pkPlot->IsCity()) return false;
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(kFeature.eFeature));
    if (!pkFeature) return false;
    const bool bIsWorldBuilderMap = Context::Globals::GetConfiguration()->GetMapConfiguration().IsWorldBuilder();
    if (!bIsWorldBuilderMap || pkFeature->IsFollowRulesInWB()) {
        if (pkPlot->IsRiver() || pkPlot->IsRiverSide()) bIsRiver = true;
        const bool bIsCoastalLand = pkPlot->IsCoastalLand(-1);
        if (pkFeature->IsNoCoast() && bIsCoastalLand) return false;
        if (pkFeature->IsCoast() && !bIsCoastalLand) return false;
        if (pkFeature->IsNoRiver() && (pkPlot->IsRiver() || pkPlot->IsRiverAdjacent())) return false;
        if (!bIsRiver && pkFeature->IsRequiresRiver()) return false;
        if (pkPlot->IsLake() && !pkFeature->IsLake()) return false;

        const auto* pkMap = Context::Globals::GetMap();
        const PlotCoord kLocation = pkPlot->GetLocation();
        const Map::Plot::Instance* aAdjacentPlots[6];
        for (int iI = 0; iI < 6; ++iI)
            aAdjacentPlots[iI] = pkMap->GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(iI));

        if (pkFeature->IsNoAdjacentFeatures()) {
            for (int iI = 0; iI < 6; ++iI)
                if (aAdjacentPlots[iI] && aAdjacentPlots[iI]->GetFeatureType() != static_cast<FeatureTypes>(-1))
                    return false;
        }
        for (int iI = 0; iI < 6; ++iI)
            if (aAdjacentPlots[iI] && aAdjacentPlots[iI]->IsLake() && pkFeature->IsLake()) return false;

        const int iMax = pkFeature->GetMaxDistanceLand();
        if (iMax > 0) {
            bool bFoundValidLand = false;
            for (int dY = -iMax; iMax >= dY && !bFoundValidLand; ++dY) {
                for (int dX = -iMax; iMax >= dX; ++dX) {
                    const auto* pkNewPlot = pkMap->GetPlotFromDelta(kLocation, dX, dY);
                    if (pkNewPlot) {
                        if (!pkNewPlot->IsWater()) {
                            const int iDistance = pkMap->GetPlotDistance(kLocation, pkNewPlot->GetLocation());
                            if (iDistance <= iMax) {
                                bFoundValidLand = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (!bFoundValidLand) return false;
        }
        const int iMin = pkFeature->GetMinDistanceLand();
        if (iMin >= 2) {
            bool bInvalidLand = false;
            for (int dY = -iMin; iMin >= dY && !bInvalidLand; ++dY) {
                for (int dX = -iMin; iMin >= dX; ++dX) {
                    const auto* pkNewPlot = pkMap->GetPlotFromDelta(kLocation, dX, dY);
                    if (pkNewPlot) {
                        if (!pkNewPlot->IsWater()) {
                            const int iDistance = pkMap->GetPlotDistance(pkPlot->GetLocation(), pkNewPlot->GetLocation());
                            if (iDistance < iMin) {
                                bInvalidLand = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (bInvalidLand) return false;
        }
        if (!NaturalWonderDistanceCheck(pkPlot, kFeature.eFeature)) return false;

        const auto& kAdjacentTerrains = pkFeature->GetAdjacentTerrains();
        if (kAdjacentTerrains.GetCount()) {
            bool bHasTerrain = false;
            for (int iI = 0; static_cast<uint>(iI) < 6u && !bHasTerrain; ++iI) {
                const auto* pAdjacentPlot = aAdjacentPlots[iI];
                if (pAdjacentPlot) {
                    const TerrainTypes eAdjacentTerrainType = pAdjacentPlot->GetTerrainType();
                    for (const auto* const& pkAdjacentTerrain : kAdjacentTerrains) {
                        if (pkAdjacentTerrain) {
                            const auto eTerrain = static_cast<TerrainTypes>(pkAdjacentTerrain->GetCollectionIndex());
                            if (eTerrain == eAdjacentTerrainType) {
                                bHasTerrain = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (!bHasTerrain) return false;
        }
        const auto& kAdjacentFeatures = pkFeature->GetAdjacentFeatures();
        if (kAdjacentFeatures.GetCount()) {
            bool bHasFeature = false;
            for (int iI = 0; static_cast<uint>(iI) < 6u && !bHasFeature; ++iI) {
                const auto* pAdjacentPlot = aAdjacentPlots[iI];
                if (pAdjacentPlot) {
                    const FeatureTypes eAdjacentFeatureType = pAdjacentPlot->GetFeatureType();
                    for (const auto* const& pkAdjacentFeature : kAdjacentFeatures) {
                        if (pkAdjacentFeature) {
                            const auto eFeature = static_cast<FeatureTypes>(pkAdjacentFeature->GetCollectionIndex());
                            if (eFeature == eAdjacentFeatureType) {
                                bHasFeature = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (!bHasFeature) return false;
        }
        const auto& kNotAdjacentTerrains = pkFeature->GetNotAdjacentTerrains();
        if (kNotAdjacentTerrains.GetCount()) {
            for (int iI = 0; iI < 6; ++iI) {
                const auto* pAdjacentPlot = aAdjacentPlots[iI];
                if (!pAdjacentPlot) continue;
                const TerrainTypes eAdjacentTerrainType = pAdjacentPlot->GetTerrainType();
                for (const auto* const& pkNotAdjacentTerrain : kNotAdjacentTerrains) {
                    if (pkNotAdjacentTerrain && pkNotAdjacentTerrain->GetCollectionIndex() == static_cast<uint>(eAdjacentTerrainType))
                        return false;
                }
            }
        }
    }

    if (pkFeature->GetTiles() >= 2 && kOptions.eCheckMultiTiled) {
        if (!CanHaveMultiTiled(pkPlot, kFeature, kOptions)) return false;
    }
    const auto& kNotNearFeatures = pkFeature->GetNotNearFeatures();
    if (kNotNearFeatures.GetCount()) {
        for (const auto* const& pkNearFeature : kNotNearFeatures) {
            const FeatureTypes eExclude = FeatureTypes(static_cast<int>(pkNearFeature->GetCollectionIndex()));
            if (eExclude != static_cast<FeatureTypes>(-1) && IsNearFeature(pkPlot, eExclude)) return false;
        }
    }
    const TerrainTypes eTerrainType = pkPlot->GetTerrainType();
    const auto* pkDefinition = Definitions::GetTerrainDefinitions().At(static_cast<uint>(eTerrainType));
    if (!pkDefinition) return true;
    if (pkFeature->GetValidTerrains().Contains(pkDefinition)) return true;
    if (pkFeature->IsLake() && pkPlot->IsLake()) return true;
    return false;
}

// Linux XP2 RVA 0x2d173e0
void Builder::StampContinents() {
    auto* pkMap = Context::Globals::EditMap();
    const int iTotalLandPlots = pkMap->GetLandPlotCount();
    const auto* pkMapDefinition = Definitions::GetMapDefinitions().At(static_cast<uint>(pkMap->GetMapSize()));
    int iDesiredNumContinents = std::max(1, pkMapDefinition->GetContinents());
    eastl::fixed_vector<ContinentTypes, 100, true, eastl::allocator> aPossibleContinents;
    const auto& kContinents = Definitions::GetContinentDefinitions();
    aPossibleContinents.reserve(kContinents.size());
    for (const auto& continent : kContinents)
        aPossibleContinents.base_type::push_back(ContinentTypes(static_cast<int>(continent->GetCollectionIndex())));
    Utilities::ShuffleArray(aPossibleContinents.data(), static_cast<int>(aPossibleContinents.size()),
                            Generator::GetRandom());
    int iMinContinentSize = iTotalLandPlots / iDesiredNumContinents / 3;
    auto& kAreas = pkMap->EditAreas();
    int iAreasDecentSize = kAreas.GetCountOfSize(iMinContinentSize, true);
    if (iAreasDecentSize == 0) {
        iMinContinentSize = kAreas.GetSizeNthSmallest(iDesiredNumContinents, true);
        if (iMinContinentSize == -1) {
            Context::Globals::GetConfiguration()->GetMapConfiguration().IsWorldBuilder();
        } else {
            iAreasDecentSize = kAreas.GetCountOfSize(iMinContinentSize, true);
            if (iAreasDecentSize >= iDesiredNumContinents)
                StampContinentsByArea(iDesiredNumContinents, iMinContinentSize,
                                      ContinentTypesArray(aPossibleContinents.data(), aPossibleContinents.size()));
        }
    } else {
        StampContinentsByArea(iDesiredNumContinents, iMinContinentSize,
                              ContinentTypesArray(aPossibleContinents.data(), aPossibleContinents.size()));
    }
}

// Linux XP2 RVA 0x2d14770
bool Builder::_SetTerrainType(Map::Plot::Instance* pkPlot, TerrainTypes eNewValue) {
    if (!pkPlot) return false;
    const TerrainTypes eOldValue = pkPlot->GetTerrainType();
    if (eOldValue == eNewValue) return false;
    const Definition::Terrain* pkTerrain = nullptr;
    if (eNewValue != static_cast<TerrainTypes>(-1)) {
        eNewValue = Types::GetIndex(eNewValue);
        pkTerrain = Definitions::GetTerrainDefinitions().At(static_cast<uint>(eNewValue));
        if (!pkTerrain) {
            pkTerrain = Definitions::GetTerrainDefinitions().Find(static_cast<uint>(TerrainTypes::HASH_TERRAIN_GRASS));
            if (!pkTerrain && Definitions::GetTerrainDefinitions().size() > 0)
                pkTerrain = Definitions::GetTerrainDefinitions().At(0);
            eNewValue = pkTerrain ? TerrainTypes(static_cast<int>(pkTerrain->GetCollectionIndex())) : static_cast<TerrainTypes>(-1);
            if (eOldValue == eNewValue) return false;
        }
    }

    const bool bIsWater = pkPlot->IsWater();
    const bool bGoingToBeWater = pkTerrain && pkTerrain->IsWater();
    if (!bIsWater && eOldValue != static_cast<TerrainTypes>(-1) && bGoingToBeWater) {
        auto& kMap = Map::Edit();
        kMap.ChangeLandPlotCount(-1);
        if (!WorldBuilder::Manager::GetInstance().IsActive()) {
            int32 nEdgeCount = 0;
            const PlotCoord kLocation = pkPlot->GetLocation();
            auto* pkNWPlot = kMap.EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(5));
            auto* pkNEPlot = kMap.EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(0));
            auto* pkWPlot = kMap.EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(4));
            const auto* pkSEPlot = kMap.GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(2));
            const auto* pkSWPlot = kMap.GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(3));
            const auto* pkEPlot = kMap.GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(1));

            if (pkPlot->IsRiver()) {
                if (pkPlot->IsNEOfRiver() && pkSWPlot) {
                    pkPlot->m_kConstants.m_bNEOfRiver = false;
                    --nEdgeCount;
                    Reporting::Event::Send(0x932ee748, kLocation, 3,
                                           pkSWPlot->GetX(), pkSWPlot->GetY());
                }
                if (pkPlot->IsNWOfRiver() && pkSEPlot) {
                    pkPlot->m_kConstants.m_bNWOfRiver = false;
                    --nEdgeCount;
                    Reporting::Event::Send(0x932ee748, kLocation, 2,
                                           pkSEPlot->GetX(), pkSEPlot->GetY());
                }
                if (pkPlot->IsWOfRiver() && pkEPlot) {
                    pkPlot->m_kConstants.m_bWOfRiver = false;
                    --nEdgeCount;
                    Reporting::Event::Send(0x932ee748, kLocation, 1,
                                           pkEPlot->GetX(), pkEPlot->GetY());
                }
                if (pkNEPlot && pkNEPlot->IsNEOfRiver()) {
                    pkNEPlot->m_kConstants.m_bNEOfRiver = false;
                    --nEdgeCount;
                    // XP2 sends the X coordinate of the northeast plot twice.
                    Reporting::Event::Send(0x932ee748, kLocation, 0,
                                           pkNEPlot->GetX(), pkNEPlot->GetX());
                }
                if (pkNWPlot && pkNWPlot->IsNWOfRiver()) {
                    pkNWPlot->m_kConstants.m_bNWOfRiver = false;
                    --nEdgeCount;
                    Reporting::Event::Send(0x932ee748, kLocation, 5,
                                           pkNWPlot->GetX(), pkNWPlot->GetY());
                }
                if (pkWPlot && pkWPlot->IsWOfRiver()) {
                    pkWPlot->m_kConstants.m_bWOfRiver = false;
                    --nEdgeCount;
                    Reporting::Event::Send(0x932ee748, kLocation, 4,
                                           pkWPlot->GetX(), pkWPlot->GetY());
                }
                pkPlot->UpdateRiverCrossing();
                for (int d = 0; d < 6; ++d) {
                    auto* pkNeighborPlot = Context::Globals::EditMap()->EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(d));
                    if (pkNeighborPlot) pkNeighborPlot->UpdateRiverCrossing();
                }
                if (auto* pkArea = pkPlot->GetArea()) pkArea->ChangeRiverEdgeCount(nEdgeCount);
            }

            bool bCliffsRemoved = false;
            if (pkPlot->IsNEOfCliff() && pkSWPlot) {
                pkPlot->m_kConstants.m_bNEOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 3,
                                       pkSWPlot->GetX(), pkSWPlot->GetY());
            }
            if (pkPlot->IsNWOfCliff() && pkSEPlot) {
                pkPlot->m_kConstants.m_bNWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 2,
                                       pkSEPlot->GetX(), pkSEPlot->GetY());
            }
            if (pkPlot->IsWOfCliff() && pkEPlot) {
                pkPlot->m_kConstants.m_bWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 1,
                                       pkEPlot->GetX(), pkEPlot->GetY());
            }
            if (pkNEPlot && pkNEPlot->IsNEOfCliff()) {
                pkNEPlot->m_kConstants.m_bNEOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 0,
                                       pkNEPlot->GetX(), pkNEPlot->GetY());
            }
            if (pkNWPlot && pkNWPlot->IsNWOfCliff()) {
                pkNWPlot->m_kConstants.m_bNWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 5,
                                       pkNWPlot->GetX(), pkNWPlot->GetY());
            }
            if (pkWPlot && pkWPlot->IsWOfCliff()) {
                pkWPlot->m_kConstants.m_bWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 4,
                                       pkWPlot->GetX(), pkWPlot->GetY());
            }
            if (bCliffsRemoved) {
                pkPlot->UpdateCliffCrossing();
                for (int d = 0; d < 6; ++d) {
                    auto* pkNeighborPlot = Context::Globals::EditMap()->EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(d));
                    if (pkNeighborPlot) pkNeighborPlot->UpdateCliffCrossing();
                }
            }
        }
    } else if ((bIsWater || eOldValue == static_cast<TerrainTypes>(-1)) && !bGoingToBeWater) {
        auto& kMap = Map::Edit();
        kMap.ChangeLandPlotCount(1);
        if (!WorldBuilder::Manager::GetInstance().IsActive() && eOldValue != static_cast<TerrainTypes>(-1)) {
            const PlotCoord kLocation = pkPlot->GetLocation();
            auto* pkNWPlot = kMap.EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(5));
            auto* pkNEPlot = kMap.EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(0));
            auto* pkWPlot = kMap.EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(4));
            const auto* pkSEPlot = kMap.GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(2));
            const auto* pkSWPlot = kMap.GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(3));
            const auto* pkEPlot = kMap.GetAdjacentPlot(kLocation, static_cast<DirectionTypes>(1));

            bool bCliffsRemoved = false;
            if (pkPlot->IsNEOfCliff() && pkSWPlot) {
                pkPlot->m_kConstants.m_bNEOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 3,
                                       pkSWPlot->GetX(), pkSWPlot->GetY());
            }
            if (pkPlot->IsNWOfCliff() && pkSEPlot) {
                pkPlot->m_kConstants.m_bNWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 2,
                                       pkSEPlot->GetX(), pkSEPlot->GetY());
            }
            if (pkPlot->IsWOfCliff() && pkEPlot) {
                pkPlot->m_kConstants.m_bWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 1,
                                       pkEPlot->GetX(), pkEPlot->GetY());
            }
            if (pkNEPlot && pkNEPlot->IsNEOfCliff()) {
                pkNEPlot->m_kConstants.m_bNEOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 0,
                                       pkNEPlot->GetX(), pkNEPlot->GetY());
            }
            if (pkNWPlot && pkNWPlot->IsNWOfCliff()) {
                pkNWPlot->m_kConstants.m_bNWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 5,
                                       pkNWPlot->GetX(), pkNWPlot->GetY());
            }
            if (pkWPlot && pkWPlot->IsWOfCliff()) {
                pkWPlot->m_kConstants.m_bWOfCliff = false;
                bCliffsRemoved = true;
                Reporting::Event::Send(0xbad6985f, kLocation, 4,
                                       pkWPlot->GetX(), pkWPlot->GetY());
            }
            if (bCliffsRemoved) {
                pkPlot->UpdateCliffCrossing();
                for (int d = 0; d < 6; ++d) {
                    auto* pkNeighborPlot = Context::Globals::EditMap()->EditAdjacentPlot(kLocation, static_cast<DirectionTypes>(d));
                    if (pkNeighborPlot) pkNeighborPlot->UpdateCliffCrossing();
                }
            }
        }
    }

    pkPlot->m_kConstants.m_eTerrainType = static_cast<short>(eNewValue);
    OnTerrainOrFeatureChanged(pkPlot);
    if (static_cast<int>(pkPlot->GetResourceType()) >= 0 && !WorldBuilder::Manager::GetInstance().IsActive()) {
        const ResourceTypes eResourceType = pkPlot->GetResourceType();
        const auto& rMap = Map::GetInstance();
        const bool bResIsOk = rMap.GetResourceBuilder().CanHaveResource(pkPlot, eResourceType, true);
        if (!bResIsOk)
            Map::EditInstance().GetResourceBuilder().SetResourceType(pkPlot, static_cast<ResourceTypes>(-1), 0);
    }
    return true;
}

// Linux XP2 RVA 0x2d15250
void Builder::OnTerrainOrFeatureChanged(Map::Plot::Instance* pkPlot) {
    const TerrainTypes eTerrain = pkPlot->GetTerrainType();
    if (eTerrain == static_cast<TerrainTypes>(-1)) return;
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(static_cast<uint>(eTerrain));
    if (!pkTerrain) return;
    bool bIsImpassable = pkTerrain->IsImpassable();
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(pkPlot->GetFeatureType()));
    if (pkFeature) bIsImpassable |= pkFeature->IsImpassable();
    if (bIsImpassable == pkPlot->m_kConstants.m_bIsImpassable) return;
    pkPlot->m_kConstants.m_bIsImpassable = bIsImpassable;
    if (!Map::GetInstance().GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled())
        Reporting::Event::Send(0x73d763a3, pkPlot->GetLocation(), bIsImpassable);
    if (!bIsImpassable) return;

    Game::NationalParks::Edit().RemovePark(pkPlot->GetIndex());
    auto& kResourceBuilder = Context::Globals::EditMap()->GetResourceBuilder();
    const ResourceTypes eOldResource = pkPlot->GetResourceType();
    (void)eOldResource;
    kResourceBuilder.SetResourceType(pkPlot, static_cast<ResourceTypes>(-1), 0);
    Context::Globals::EditMap()->GetRouteBuilder().SetRouteType(pkPlot, static_cast<RouteTypes>(-1), static_cast<PlayerTypes>(-1));
    Map::Route::Manager::Edit().RemoveAllPortalsAtPlot(pkPlot->GetLocation());

    auto* city = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (city && pkPlot->GetDistrictType() != static_cast<DistrictTypes>(-1)) {
        auto* pkDistrict = city->EditDistricts().EditDistrictAt(pkPlot->GetLocation());
        if (pkDistrict) {
            if (pkDistrict->IsCityCenter()) {
                // XP2 keeps using city below, even though removing a city center can end its lifetime.
                City::Manager::DestroyCityAndMoveCapital(city, false);
            } else {
                const DistrictTypes ePlotDistrict = pkPlot->GetDistrictType();
                city->EditDistricts().RemoveDistrict(pkDistrict);
                city->EditBuildQueue().RemoveDistrict(ePlotDistrict);
            }
        }
        const BuildingTypes eBuildingType = city->GetBuildings().GetWonderAtLocation(pkPlot->GetIndex());
        if (eBuildingType != static_cast<BuildingTypes>(-1)) city->EditBuildings().RemoveBuilding(eBuildingType);
        if (!city->IsDelayedDeath()) {
            City::BuildingTypeArray eBuildingsHappening;
            city->EditBuildQueue().GetConstructionsAtLocation(pkPlot->GetIndex(), eBuildingsHappening);
            for (const BuildingTypes eBuilding : eBuildingsHappening)
                city->EditBuildQueue().RemoveBuilding(eBuilding);
        }
    }
    if (city && !city->IsDelayedDeath()) {
        const DistrictTypes eDistrictZoned = city->EditBuildQueue().GetDistrictZonedAtLocation(pkPlot->GetIndex());
        if (eDistrictZoned != static_cast<DistrictTypes>(-1)) city->EditBuildQueue().RemoveDistrict(eDistrictZoned);
    }
    if (pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) {
        auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
        kBuilder.SetImprovementType(pkPlot, static_cast<ImprovementTypes>(-1), static_cast<PlayerTypes>(-1), static_cast<DirectionTypes>(-1), false);
    }

    const Map::Instance* pkMap = Context::Globals::GetMap();
    const Map::ComponentIDFixedVector kPlotUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 0u);
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkUnit = Unit::CManager::EditUnit(*itr);
        if (pkUnit && !pkUnit->IsDelayedDeath()) Unit::Manager::Edit().DestroyUnit(pkUnit, false);
    }
    const Map::ComponentIDFixedVector kTradeUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 1u);
    for (auto itr = kTradeUnits.begin(); itr != kTradeUnits.end(); ++itr) {
        auto* pkUnit = Unit::CManager::EditUnit(*itr);
        if (pkUnit && !pkUnit->IsDelayedDeath()) Unit::Manager::Edit().DestroyUnit(pkUnit, false);
    }
    const Map::ComponentIDFixedVector kSpyUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 2u);
    for (auto itr = kSpyUnits.begin(); itr != kSpyUnits.end(); ++itr) {
        auto* pkUnit = Unit::CManager::EditUnit(*itr);
        if (pkUnit && !pkUnit->IsDelayedDeath()) Unit::Manager::Edit().DestroyUnit(pkUnit, false);
    }
    const Map::ComponentIDFixedVector kReligiousUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 3u);
    for (auto itr = kReligiousUnits.begin(); itr != kReligiousUnits.end(); ++itr) {
        auto* pkUnit = Unit::CManager::EditUnit(*itr);
        if (pkUnit && !pkUnit->IsDelayedDeath()) Unit::Manager::Edit().DestroyUnit(pkUnit, false);
    }
}

// Linux XP2 RVA 0x2df30a0
AutoVariableString CoastalLowland::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eLowland=%i, m_iPlotIndex=%i, m_bFlooded=%i, m_bSubmerged=%i, m_bProtected=%i",
        m_eLowland, m_iPlotIndex, m_bFlooded, m_bSubmerged, m_bProtected);
    return text;
}

// Linux XP2 RVA 0x2df3110
AutoVariableString Desert::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDesert=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eDesert, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}

// Linux XP2 RVA 0x2df3190
AutoVariableString MountainRange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eMountainRange=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eMountainRange, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}

// Linux XP2 RVA 0x2df3210
AutoVariableString NamedTerritory::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNamedTerritory=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eNamedTerritory, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}

} // namespace GameCore::Map::Terrain

// Linux XP2 RVA 0x2df1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::MountainRange & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2df1490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::CoastalLowland & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2df1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::NamedTerritory & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2df14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::Desert & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
