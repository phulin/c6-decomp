#pragma once

#include "xp2/types.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetLeader : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    // XP2 declaration 0x2d6cfd0
    CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel);
    // XP2 declaration 0x2d6d010
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d020
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d030
    virtual bool Redo();
    // XP2 declaration 0x2d6d1d0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d1e0
    virtual bool Undo();
    // XP2 declaration 0x2d6e8c0
    virtual ~CommandSetLeader();
    // XP2 declaration 0x2d6e8e0
    virtual unsigned int GetType() const;
private:
    static const unsigned int COMMAND_TYPE = 407464319U;
    GameCore::LeaderTypes m_eLeader;  // 0xc
    GameCore::CivilizationTypes m_eCiv;  // 0x10
    GameCore::CivilizationLevelTypes m_eCivLevel;  // 0x14
};

} // namespace GameCore::WorldBuilder::Player
