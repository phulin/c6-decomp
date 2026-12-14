#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandSetEra : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6d1f0
    CommandSetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eType);
    // XP2 declaration 0x2d6d280
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d290
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d2a0
    virtual bool Redo();
    // XP2 declaration 0x2d6d310
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d320
    virtual bool Undo();
    // XP2 declaration 0x2d6e8f0
    virtual ~CommandSetEra();
    // XP2 declaration 0x2d6e910
    virtual unsigned int GetType() const;
private:
    GameCore::EraTypes m_eNewEra;  // 0xc
    GameCore::EraTypes m_ePrevEra;  // 0x10
};

} // namespace xp2::GameCore::WorldBuilder::Player
