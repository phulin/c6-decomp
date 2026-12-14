#pragma once

#include "xp2/types.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

namespace GameCore::WorldBuilder::Player {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    BaseCommand() = default;
public:
    // XP2 declaration 0x2d6c8c0
    BaseCommand(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6c8f0
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d6c910
    bool IsValidPlayerID() const;
    // XP2 declaration 0x2d6c930
    GameCore::Player::Instance * GetPlayer();
    // XP2 declaration 0x2d6ea10
    virtual ~BaseCommand();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x8
};

} // namespace GameCore::WorldBuilder::Player
