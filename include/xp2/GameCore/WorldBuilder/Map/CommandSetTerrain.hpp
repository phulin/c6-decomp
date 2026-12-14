#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

class CommandSetTerrain : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5ebf0
    CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ec20
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5ec30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5ec40
    virtual bool Redo();
    // XP2 declaration 0x2d5ec50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5ec60
    virtual bool Undo();
    // XP2 declaration 0x2d62160
    virtual ~CommandSetTerrain();
    // XP2 declaration 0x2d62180
    virtual unsigned int GetType() const;
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0x10
    GameCore::ContinentTypes m_eContinentType;  // 0x14
};

} // namespace xp2::GameCore::WorldBuilder::Map
