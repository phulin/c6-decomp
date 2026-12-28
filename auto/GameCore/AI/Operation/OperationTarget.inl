#pragma once
#include "GameCore/AI/Operation/OperationTarget.hpp"
namespace GameCore::AI::Operation {
inline OperationTarget::OperationTarget()
    : Enemy(PlayerTypes::NO_PLAYER), TargetType(AiTargetType::NO_AI_TARGET) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::AI::Operation {
inline AutoVariableString OperationTarget::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Enemy %d, Target %d, Loc %d,%d, ID %d",
        Enemy, TargetType, Location.x, Location.y, TargetId.GetID());
    return text;
}
}
