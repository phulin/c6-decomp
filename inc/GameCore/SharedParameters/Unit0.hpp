#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::SharedParameters {

struct Unit0 {
protected:
    GameCore::Player::UnitID kUnit0;
public:
    // XP2 declaration 0x2d81820
    GameCore::Player::UnitID AsUnitID() const;
    // XP2 declaration 0x2d819a0
    void SetAsUnitID(const GameCore::Player::UnitID & kID);
    // XP2 declaration 0x2d819b0
    void SetAsUnitID(GameCore::PlayerTypes ePlayer, uint id);
};

} // namespace GameCore::SharedParameters
