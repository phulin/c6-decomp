#pragma once
#include "GameCore/AI/Operation/OperationTarget.hpp"
namespace GameCore::AI::Operation {
inline OperationTarget::OperationTarget()
    : Enemy(PlayerTypes::NO_PLAYER), TargetType(AiTargetType::NO_AI_TARGET) {}
}
