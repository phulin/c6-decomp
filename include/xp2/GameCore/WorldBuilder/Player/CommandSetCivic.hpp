#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandSetCivic : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6d5a0
    CommandSetCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eType, int iProgress);
    // XP2 declaration 0x2d6d620
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d630
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d640
    virtual bool Redo();
    // XP2 declaration 0x2d6d730
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d740
    virtual bool Undo();
    // XP2 declaration 0x2d6d780
    virtual bool IsValid() const;
    // XP2 declaration 0x2d6e950
    virtual ~CommandSetCivic();
    // XP2 declaration 0x2d6e970
    virtual unsigned int GetType() const;
private:
    GameCore::CivicTypes m_eCivic;  // 0xc
    int m_iProgress;  // 0x10
    int m_iPrevProgress;  // 0x14
};

} // namespace xp2::GameCore::WorldBuilder::Player
