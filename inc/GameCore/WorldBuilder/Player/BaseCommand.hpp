#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

namespace GameCore::WorldBuilder::Player {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    GameCore::PlayerTypes m_ePlayer;
public:
    // XP2 declaration 0x2d6c8c0
    BaseCommand(GameCore::PlayerTypes ePlayer);
    GameCore::PlayerTypes GetPlayerID() const;
    // XP2 declaration 0x2d6c8f0
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d6c910
    bool IsValidPlayerID() const;
    // XP2 declaration 0x2d6c930
    GameCore::Player::Instance * GetPlayer();
};

} // namespace GameCore::WorldBuilder::Player
