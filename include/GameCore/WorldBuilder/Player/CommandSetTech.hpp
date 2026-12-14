#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetTech : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6d390
    CommandSetTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eType, int iProgress);
    // XP2 declaration 0x2d6d410
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d420
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d430
    virtual bool Redo();
    // XP2 declaration 0x2d6d520
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d530
    virtual bool Undo();
    // XP2 declaration 0x2d6d570
    virtual bool IsValid() const;
    // XP2 declaration 0x2d6e920
    virtual ~CommandSetTech();
    // XP2 declaration 0x2d6e940
    virtual unsigned int GetType() const;
private:
    GameCore::TechTypes m_eTech;  // 0xc
    int m_iProgress;  // 0x10
    int m_iPrevProgress;  // 0x14
};

} // namespace GameCore::WorldBuilder::Player
