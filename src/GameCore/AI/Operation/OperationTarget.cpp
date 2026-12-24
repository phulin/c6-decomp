#include "GameCore/AI/Operation/OperationTarget.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215e040
OperationTarget::OperationTarget()
    : Enemy(PlayerTypes::NO_PLAYER), TargetType(AiTargetType::NO_AI_TARGET) {}

} // namespace GameCore::AI::Operation
