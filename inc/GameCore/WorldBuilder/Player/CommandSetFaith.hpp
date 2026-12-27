#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetFaith : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 12315806, };
protected:
    GameCore::FixedPoint m_xAmount;
    GameCore::FixedPoint m_xPrevAmount;
public:
    // XP2 declaration 0x2d6e9d0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d920
    CommandSetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6d9a0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6da20
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6da30
    virtual bool Undo();
    // XP2 declaration 0x2d6d9b0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d9c0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
