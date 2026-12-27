#pragma once

#include "Libraries.hpp"

#include "GameCore/CivicTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetCivic : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-180095642), };
protected:
    GameCore::CivicTypes m_eCivic;
    int m_iProgress;
    int m_iPrevProgress;
public:
    // XP2 declaration 0x2d6e970
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d5a0
    CommandSetCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eType, int iProgress);
    // XP2 declaration 0x2d6d620
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d730
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d740
    virtual bool Undo();
    // XP2 declaration 0x2d6d630
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d640
    virtual bool Redo();
    // XP2 declaration 0x2d6d780
    virtual bool IsValid() const;
};

} // namespace GameCore::WorldBuilder::Player
