#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/CommandInitializeBase.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandInitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
public:
    // XP2 declaration 0x2d6cb60
    CommandInitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb80
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6cb90
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6cba0
    virtual bool Redo();
    // XP2 declaration 0x2d6cd90
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6cda0
    virtual bool Undo();
    // XP2 declaration 0x2d6e810
    virtual ~CommandInitialize();
    // XP2 declaration 0x2d6e830
    virtual unsigned int GetType() const;
};

} // namespace xp2::GameCore::WorldBuilder::Player
