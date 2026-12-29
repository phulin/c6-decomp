#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
namespace GameCore::AI::Operation {
inline OperationTarget::OperationTarget()
    : Enemy(PlayerTypes::NO_PLAYER), TargetType(AiTargetType::NO_AI_TARGET) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI::Operation {
inline AutoVariableString OperationTarget::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Enemy %d, Target %d, Loc %d,%d, ID %d",
        Enemy, TargetType, Location.x, Location.y, TargetId.GetID());
    return text;
}
}
