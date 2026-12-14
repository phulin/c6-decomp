#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Command/Instance.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    BaseCommand() = default;
public:
    // XP2 declaration 0x2d73b00
    BaseCommand(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73b80
    bool IsValidID() const;
    // XP2 declaration 0x2d73be0
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d73c10
    GameCore::Player::Instance * GetPlayer();
    // XP2 declaration 0x2d73c60
    GameCore::Player::Units * GetPlayerUnits();
    // XP2 declaration 0x2d73c80
    GameCore::Unit::Instance * GetUnit();
    // XP2 declaration 0x2d74420
    virtual ~BaseCommand();
private:
    xp2::Type<"GameCore::Player::UnitID"> m_eID;  // 0x8
    GameCore::UnitTypes m_eUnitType;  // 0x10
};

} // namespace xp2::GameCore::WorldBuilder::Unit
