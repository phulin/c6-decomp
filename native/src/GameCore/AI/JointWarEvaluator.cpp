#include "FixedPointT.inl"
#include "GameCore/AI/JointWarEvaluator.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2088990
GameCore::FixedPoint JointWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

} // namespace GameCore::AI
