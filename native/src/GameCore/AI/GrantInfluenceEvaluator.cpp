#include "FixedPointT.inl"
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20935c0
GameCore::FixedPoint GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

} // namespace GameCore::AI
