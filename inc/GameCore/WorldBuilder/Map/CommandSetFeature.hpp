#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Map/Terrain/PlotIndexArray.hpp"
#include "GameCore/Map/Terrain/TerrainTypesArray.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetFeature : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-383386484), };
protected:
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::DirectionTypes m_eDirection;
    GameCore::Map::Terrain::PlotIndexArray m_aFeaturePlots;
    GameCore::Map::Terrain::TerrainTypesArray m_aTerrainTypes;
    GameCore::FeatureTypes m_ePrevFeatureType;
    GameCore::DirectionTypes m_ePrevFeatureDirection;
public:
    // XP2 declaration 0x2d621e0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5edc0
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ee40
    CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5eec0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f060
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f070
    virtual bool Undo();
    // XP2 declaration 0x2d5eed0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5eee0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map
