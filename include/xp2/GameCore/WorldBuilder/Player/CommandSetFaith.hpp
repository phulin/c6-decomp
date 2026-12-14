#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandSetFaith : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6d920
    CommandSetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d9a0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d9b0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d9c0
    virtual bool Redo();
    // XP2 declaration 0x2d6da20
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6da30
    virtual bool Undo();
    // XP2 declaration 0x2d6e9b0
    virtual ~CommandSetFaith();
    // XP2 declaration 0x2d6e9d0
    virtual unsigned int GetType() const;
private:
    GameCore::FixedPoint m_xAmount;  // 0xc
    GameCore::FixedPoint m_xPrevAmount;  // 0x10
};

} // namespace xp2::GameCore::WorldBuilder::Player
