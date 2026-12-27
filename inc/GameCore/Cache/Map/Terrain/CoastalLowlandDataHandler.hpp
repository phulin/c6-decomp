#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class IInstance; }

#include "GameCore/Cache/Map/Terrain/CoastalLowland.hpp"
#include "GameCore/Cache/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"

namespace GameCore::Cache::Map::Terrain {

class CoastalLowlandDataHandler : public GameCore::Cache::Map::Terrain::CoastalLowlandDataModel {
    using ParentType = GameCore::Map::IInstance;
public:
    // XP2 declaration 0x2817210
    CoastalLowlandDataHandler(GameCore::Cache::Map::Terrain::CoastalLowlandDataHandler::ParentType * pkParent);
    // XP2 declaration 0x2817220
    void Update(const GameCore::Map::Terrain::CoastalLowlandDataModel & kSource);
    // XP2 declaration 0x2817230
    void Update(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource);
    // XP2 declaration 0x2817290
    void Add(const GameCore::Cache::Map::Terrain::CoastalLowland & kSource);
    // XP2 declaration 0x28172b0
    void Remove(int iPlotIndex);
};

} // namespace GameCore::Cache::Map::Terrain
