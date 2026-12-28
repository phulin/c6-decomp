#include "GameCore/Map/Functions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetFeature.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetFeature.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5eec0
const char * CommandSetFeature::GetName() const {
    return "Change Feature";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5eed0
bool CommandSetFeature::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f060
bool CommandSetFeature::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f070
bool CommandSetFeature::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        auto& instance = GameCore::Map::EditInstance();
        auto& terrainBuilder = instance.GetTerrainBuilder();
        if (m_eFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
            terrainBuilder.SetFeatureType(plot, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
            for (int i2 = 0; i2 < m_aFeaturePlots.size(); ++i2) {
                auto* plot2 = instance.EditPlot(m_aFeaturePlots[i2]);
                if (plot2) terrainBuilder.SetTerrainType(plot2, m_aTerrainTypes[i2]);
            }
        }
        if (m_ePrevFeatureType != static_cast<GameCore::FeatureTypes>(-1)) return terrainBuilder.SetFeatureType(plot, GameCore::Map::Terrain::Builder::FeatureParam(m_ePrevFeatureType, m_ePrevFeatureDirection));
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map
