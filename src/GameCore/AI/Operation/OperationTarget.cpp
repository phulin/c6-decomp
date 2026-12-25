#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215e040
OperationTarget::OperationTarget()
    : Enemy(PlayerTypes::NO_PLAYER), TargetType(AiTargetType::NO_AI_TARGET) {}

// Linux XP2 RVA 0x215cc70
AutoVariableString OperationTarget::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Enemy %d, Target %d, Loc %d,%d, ID %d",
        Enemy, TargetType, Location.x, Location.y, TargetId.GetID());
    return text;
}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x215cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTarget & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
