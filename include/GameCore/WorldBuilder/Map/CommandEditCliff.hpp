#pragma once

#include "xp2/types.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandEditCliff : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5fcf0
    CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5fd30
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fd40
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5fd50
    virtual bool Redo();
    // XP2 declaration 0x2d5fdd0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fde0
    virtual bool Undo();
    // XP2 declaration 0x2d622b0
    virtual ~CommandEditCliff();
    // XP2 declaration 0x2d622d0
    virtual unsigned int GetType() const;
private:
    static const unsigned int COMMAND_TYPE = 949842354U;
    GameCore::DirectionTypes m_eSide;  // 0x10
    bool m_bAdd;  // 0x14
};

} // namespace GameCore::WorldBuilder::Map
