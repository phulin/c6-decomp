#pragma once

#include "Libraries.hpp"

#include "GameCore/EraTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetEra : public GameCore::WorldBuilder::Player::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1984518311, };
protected:
    GameCore::EraTypes m_eNewEra;
    GameCore::EraTypes m_ePrevEra;
public:
    // XP2 declaration 0x2d6e910
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d1f0
    CommandSetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eType);
    // XP2 declaration 0x2d6d280
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d310
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d320
    virtual bool Undo();
    // XP2 declaration 0x2d6d290
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d2a0
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
