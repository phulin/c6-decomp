#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/CommandInitializeBase.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandInitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-967690762), };
public:
    // XP2 declaration 0x2d6e830
    virtual uint GetType() const;
    // XP2 declaration 0x2d6cb60
    CommandInitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb80
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6cd90
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6cda0
    virtual bool Undo();
    // XP2 declaration 0x2d6cb90
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6cba0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
