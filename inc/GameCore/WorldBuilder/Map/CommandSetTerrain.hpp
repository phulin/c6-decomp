#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetTerrain : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1048894043, };
protected:
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::ContinentTypes m_eContinentType;
public:
    // XP2 declaration 0x2d62180
    virtual uint GetType() const;
    // XP2 declaration 0x2d5ebf0
    CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5ec20
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5ec50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5ec60
    virtual bool Undo();
    // XP2 declaration 0x2d5ec30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5ec40
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map
