#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/District/Instance.hpp"

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c459f0
uint Manager::GetSightPlotBufferSize(int iSightRange) {
    uint count = 1;
    for (uint ring = 1; ring <= static_cast<uint>(iSightRange); ++ring) count += 6 * ring;
    return count;
}

// Linux XP2 RVA 0x2c46bb0
int Manager::GetSightDistanceModifier(PlayerTypes ePlayer, int iPlotX, int iPlotY) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iPlotX, iPlotY);
    if (!plot) return 0;
    int modifier = 0;
    if (plot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
        const auto& terrains = Definitions::GetTerrainDefinitions();
        modifier = terrains.At(static_cast<uint>(plot->GetTerrainType()))->GetSightModifier();
    }
    const auto* district = City::CManager::GetDistrictAt(plot->GetIndex());
    return district && district->IsDefensible() ? 1 : modifier;
}

// Linux XP2 RVA 0x2c46c40
int Manager::GetSightThroughDistanceModifer(int iPlotX, int iPlotY, bool bIncludeFeatures, bool bIncludeTerrain) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iPlotX, iPlotY);
    if (!plot) return 0;
    int modifier = 0;
    if (bIncludeTerrain && plot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
        const auto& terrains = Definitions::GetTerrainDefinitions();
        modifier = terrains.At(static_cast<uint>(plot->GetTerrainType()))->GetSightThroughModifier();
    }
    if (bIncludeFeatures && plot->GetFeatureType() != FeatureTypes::NO_FEATURE) {
        const auto& features = Definitions::GetFeatureDefinitions();
        modifier += features.At(static_cast<uint>(plot->GetFeatureType()))->GetSightThroughModifier();
    }
    return modifier;
}

} // namespace GameCore::Unit::Sight
