#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "GameCore/AI/DiploActions/ActionScaling.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/FixedPoint.hpp"

namespace GameCore::AI::DiploActions {

// XP2 declaration 0x20844d0
GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action);
// XP2 declaration 0x2084750
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action);
// XP2 declaration 0x20849e0
GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive);
// XP2 declaration 0x2084be0
GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive);

} // namespace GameCore::AI::DiploActions
