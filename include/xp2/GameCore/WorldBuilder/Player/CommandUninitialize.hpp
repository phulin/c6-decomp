#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/CommandInitializeBase.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandUninitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
public:
    // XP2 declaration 0x2d6ceb0
    CommandUninitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ced0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6cee0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6cef0
    virtual bool Redo();
    // XP2 declaration 0x2d6cf80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6cf90
    virtual bool Undo();
    // XP2 declaration 0x2d6e890
    virtual ~CommandUninitialize();
    // XP2 declaration 0x2d6e8b0
    virtual unsigned int GetType() const;
};

} // namespace xp2::GameCore::WorldBuilder::Player
