#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class Units; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Player/UnitID.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

namespace GameCore::WorldBuilder::Unit {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    GameCore::Player::UnitID m_eID;
    GameCore::UnitTypes m_eUnitType;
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
};

} // namespace GameCore::WorldBuilder::Unit
