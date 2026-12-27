#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetTech : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-933793292), };
protected:
    GameCore::TechTypes m_eTech;
    int m_iProgress;
    int m_iPrevProgress;
public:
    // XP2 declaration 0x2d6e940
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d390
    CommandSetTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eType, int iProgress);
    // XP2 declaration 0x2d6d410
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d520
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d530
    virtual bool Undo();
    // XP2 declaration 0x2d6d420
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d430
    virtual bool Redo();
    // XP2 declaration 0x2d6d570
    virtual bool IsValid() const;
};

} // namespace GameCore::WorldBuilder::Player
