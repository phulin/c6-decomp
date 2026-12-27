#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetGold : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1762537510, };
protected:
    GameCore::FixedPoint m_xAmount;
    GameCore::FixedPoint m_xPrevAmount;
public:
    // XP2 declaration 0x2d6e9a0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d7b0
    CommandSetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d830
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d8b0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d8c0
    virtual bool Undo();
    // XP2 declaration 0x2d6d840
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d850
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
