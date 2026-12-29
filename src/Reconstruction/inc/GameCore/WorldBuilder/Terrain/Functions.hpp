#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_TerrainUtilities.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_TerrainUtilities.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_TerrainUtilities.h"

namespace GameCore::WorldBuilder::Terrain {

// XP2 declaration 0x2d73930
GameCore::WorldBuilder::Terrain::PlacementResult GetCustomPlacementPlots(const GameCore::Map::Instance * pkMap, const GameCore::Map::Plot::Instance * pkPlot, GameCore::FeatureTypes eFeatureType, const char * szCustomPlacementType, GameCore::WorldBuilder::Terrain::PlotIndexArray * pOutputPlotList, GameCore::WorldBuilder::Terrain::ResultsType * pResults);

} // namespace GameCore::WorldBuilder::Terrain
