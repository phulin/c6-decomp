#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/CommandInitializeBase.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandUninitialize : public GameCore::WorldBuilder::Player::CommandInitializeBase {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-443371441), };
public:
    // XP2 declaration 0x2d6e8b0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6ceb0
    CommandUninitialize(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ced0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6cf80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6cf90
    virtual bool Undo();
    // XP2 declaration 0x2d6cee0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6cef0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
