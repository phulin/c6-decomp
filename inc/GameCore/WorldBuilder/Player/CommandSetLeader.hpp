#pragma once

#include "Libraries.hpp"

#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandSetLeader : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    static const uint COMMAND_TYPE = 407464319;
private:
    GameCore::LeaderTypes m_eLeader;
    GameCore::CivilizationTypes m_eCiv;
    GameCore::CivilizationLevelTypes m_eCivLevel;
public:
    // XP2 declaration 0x2d6cfd0
    CommandSetLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCiv, GameCore::CivilizationLevelTypes eCivLevel);
    // XP2 declaration 0x2d6e8e0
    virtual uint GetType() const;
    // XP2 declaration 0x2d6d010
    virtual const char * GetName() const;
    // XP2 declaration 0x2d6d1d0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d6d1e0
    virtual bool Undo();
    // XP2 declaration 0x2d6d020
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d6d030
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Player
