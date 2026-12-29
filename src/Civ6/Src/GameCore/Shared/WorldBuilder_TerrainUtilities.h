#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Terrain {

using PlotIndexArray = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::WorldBuilder::Terrain

namespace Data { class TypedVariantMap; }

namespace GameCore::WorldBuilder::Terrain {

using ResultsType = ::Data::TypedVariantMap;

enum class PlacementResult : int { NO_CUSTOM_PLACEMENT_RULE = 0, CUSTOM_PLACEMENT_RULE_SUCCEEDED = 1, CUSTOM_PLACEMENT_RULE_FAILED = 2, };

} // namespace GameCore::WorldBuilder::Terrain

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::WorldBuilder::Terrain {

// XP2 declaration 0x2d73930
GameCore::WorldBuilder::Terrain::PlacementResult GetCustomPlacementPlots(const GameCore::Map::Instance * pkMap, const GameCore::Map::Plot::Instance * pkPlot, GameCore::FeatureTypes eFeatureType, const char * szCustomPlacementType, GameCore::WorldBuilder::Terrain::PlotIndexArray * pOutputPlotList, GameCore::WorldBuilder::Terrain::ResultsType * pResults);

} // namespace GameCore::WorldBuilder::Terrain
