#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Analysis {

class Economy {
public:
    // XP2 declaration 0x21e1420
    Economy();
    // XP2 declaration 0x21e1430
    GameCore::FixedPoint CalculateBuildingValue(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x21e1580
    GameCore::FixedPoint CalculateYieldValue(GameCore::YieldTypes yieldType, GameCore::FixedPoint amount) const;
    // XP2 declaration 0x21e15e0
    GameCore::FixedPoint CalculatePlayerYieldGrossRate(const GameCore::Player::Instance * player, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x21e1700
    GameCore::FixedPoint CalculatePlayerYieldNetRate(const GameCore::Player::Instance * player, GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x21e1840
    int CountOutgoingTradeRoutes(const GameCore::Player::Instance * player) const;
    // XP2 declaration 0x21e1860
    int GetOutgoingTradeRouteCapacity(const GameCore::Player::Instance * player) const;
    // XP2 declaration 0x21e1880
    int CountEnvoysActive(const GameCore::Player::Instance * player) const;
};

} // namespace GameCore::Analysis
