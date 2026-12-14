#pragma once

#include "xp2/types.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetRevealed : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    // XP2 declaration 0x2d5fdf0
    CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d5fe30
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fe40
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5fe50
    virtual bool Redo();
    // XP2 declaration 0x2d5fec0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fed0
    virtual bool Undo();
    // XP2 declaration 0x2d622e0
    virtual ~CommandSetRevealed();
    // XP2 declaration 0x2d62300
    virtual unsigned int GetType() const;
private:
    static const unsigned int COMMAND_TYPE = 879429372U;
    GameCore::PlayerTypes m_ePlayer;  // 0x10
    bool m_bRevealed;  // 0x14
};

} // namespace GameCore::WorldBuilder::Map
