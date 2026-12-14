#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Map::Terrain {

// Native base: public GameCore::Cache::Map::Terrain::CoastalLowlandDataModel
class CoastalLowlandDataHandler {
public:
    // XP2 declaration 0x2817210
    // DWARF: CoastalLowlandDataHandler(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::ParentType * pkParent);
    CoastalLowlandDataHandler(xp2::Type<"GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::ParentType"> * pkParent);
    // XP2 declaration 0x2817220
    void Update(const GameCore::Map::Terrain::CoastalLowlandDataModel & kSource);
    // XP2 declaration 0x2817230
    void Update(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource);
    // XP2 declaration 0x2817290
    void Add(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource);
    // XP2 declaration 0x28172b0
    void Remove(int iPlotIndex);
};

} // namespace xp2::GameCore::Cache::Map::Terrain
