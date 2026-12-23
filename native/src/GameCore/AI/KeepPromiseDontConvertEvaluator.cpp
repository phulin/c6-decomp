#include "FixedPointT.inl"
#include "GameCore/AI/KeepPromiseDontConvertEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2093530
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}

} // namespace GameCore::AI
