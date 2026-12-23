#include "FixedPointT.inl"
#include "GameCore/AI/DeclareWarEvaluator.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2092b70
GameCore::FixedPoint DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}

} // namespace GameCore::AI
