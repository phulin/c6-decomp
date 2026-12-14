#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI::DiploActions {

enum class ActionScaling : int { MINOR, MODERATE, MAJOR };

GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action);
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action);
GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive);
GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * diplo, GameCore::AI::DiplomaticActions action, GameCore::AI::DiploActions::ActionScaling scaling, bool isPositive);
} // namespace GameCore::AI::DiploActions
