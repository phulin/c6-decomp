#include "FixedPointT.inl"
#include "GameCore/AI/DefaultDiplomaticActionEvaluator.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2092340
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{10};
}

// Linux XP2 RVA 0x2092360
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

// Linux XP2 RVA 0x20923a0
GameCore::FixedPoint DefaultDiplomaticActionEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &,
    int &,
    unsigned int &,
    GameCore::AI::DealDirection) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
