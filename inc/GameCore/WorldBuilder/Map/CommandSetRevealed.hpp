#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetRevealed : public GameCore::WorldBuilder::Map::BaseCommand {
public:
    static const uint COMMAND_TYPE = 879429372;
private:
    GameCore::PlayerTypes m_ePlayer;
    bool m_bRevealed;
public:
    // XP2 declaration 0x2d5fdf0
    CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d62300
    virtual uint GetType() const;
    // XP2 declaration 0x2d5fe30
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5fec0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5fed0
    virtual bool Undo();
    // XP2 declaration 0x2d5fe40
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5fe50
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map
