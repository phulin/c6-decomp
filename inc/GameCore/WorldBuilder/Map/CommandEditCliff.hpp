#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandEditCliff : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    static const uint COMMAND_TYPE = 949842354;
private:
    GameCore::DirectionTypes m_eSide;
    bool m_bAdd;
public:
    // XP2 declaration 0x2d5fcf0
    CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d622d0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5fd30
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fdd0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fde0
    virtual bool Undo();
    // XP2 declaration 0x2d5fd40
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5fd50
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map
