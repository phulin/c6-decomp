#pragma once

#include "XP2/Types.hpp"
#include <EASTL/vector.h>
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetFeature : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5edc0
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ee40
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eec0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5eed0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5eee0
    virtual bool Redo();
    // XP2 declaration 0x2d5f060
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f070
    virtual bool Undo();
    // XP2 declaration 0x2d62190
    // XP2 declaration 0x2d621c0
    virtual ~CommandSetFeature();
    // XP2 declaration 0x2d621e0
    virtual unsigned int GetType() const;
private:
    GameCore::FeatureTypes m_eFeatureType;  // 0x10
    GameCore::DirectionTypes m_eDirection;  // 0x14
    GameCore::Map::Terrain::PlotIndexArray m_aFeaturePlots;  // 0x18
    GameCore::Map::Terrain::TerrainTypesArray m_aTerrainTypes;  // 0x38
    GameCore::FeatureTypes m_ePrevFeatureType;  // 0x58
    GameCore::DirectionTypes m_ePrevFeatureDirection;  // 0x5c
};

} // namespace GameCore::WorldBuilder::Map
