#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandSetGold : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6d7b0
    CommandSetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d830
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d840
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d850
    virtual bool Redo();
    // XP2 declaration 0x2d6d8b0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d8c0
    virtual bool Undo();
    // XP2 declaration 0x2d6e980
    virtual ~CommandSetGold();
    // XP2 declaration 0x2d6e9a0
    virtual unsigned int GetType() const;
private:
    GameCore::FixedPoint m_xAmount;  // 0xc
    GameCore::FixedPoint m_xPrevAmount;  // 0x10
};

} // namespace xp2::GameCore::WorldBuilder::Player
