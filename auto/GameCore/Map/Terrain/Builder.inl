#pragma once
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "GameCore/Map/Terrain/Desert.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "GameCore/Definition/FeatureRemovalTech.inl"
#include "Types/ArrayWrapper.inl"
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
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/ShuffleArray.inl"
#include "GameCore/Unit/Instance.hpp"
#include "RecycledIDContainer.hpp"
namespace GameCore::Map::Terrain {
inline bool Builder::GetFeaturePlotList(int iX, int iY, PlotIndexArray & aPlots) const {
    return GetFeaturePlotList(Map::Get().GetPlot(iX, iY), aPlots);
}
}
namespace GameCore::Map::Terrain {
inline bool Builder::GetFeaturePlotList(const Map::Plot::Instance * pkPlot, PlotIndexArray & aPlots) const {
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
}
namespace GameCore::Map::Terrain {
inline void Builder::StampContinentsByArea(int iDesiredNumContinents, int iMinContinentSize, const ContinentTypesArray aSelectedContinentTypes) {
    Context::Globals::EditMap()->GetRegionBuilder().BuildContinents(
        iDesiredNumContinents, iMinContinentSize, aSelectedContinentTypes);
}
}
namespace GameCore::Map::Terrain {
inline ContinentTypes Builder::FindClosestPrimaryContinent(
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
}
namespace GameCore::Map::Terrain {
inline void Builder::SetTerrainType(int iX, int iY, TerrainTypes eNewValue) {
    SetTerrainType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue);
}
}
namespace GameCore::Map::Terrain {
inline void Builder::SetTerrainType(int iX, int iY, TerrainTypes eNewValue, ContinentTypes eNewContinentValue) {
    SetTerrainType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eNewContinentValue);
}
}
namespace GameCore::Map::Terrain {
inline bool Builder::SetFeatureType(int iX, int iY, FeatureTypes eNewValue, DirectionTypes eDirection) {
    return SetFeatureType(Map::EditInstance().EditPlot(iX, iY), eNewValue, eDirection);
}
}
namespace GameCore::Map::Terrain {
inline bool Builder::SetFeatureType(int iX, int iY, Builder::FeatureParam kFeature) {
    return SetFeatureType(Map::EditInstance().EditPlot(iX, iY), kFeature);
}
}
