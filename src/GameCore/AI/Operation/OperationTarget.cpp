#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "au/GameCore/AI/Operation/OperationTarget.cpp.h"

namespace GameCore::AI::Operation {





} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x215cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTarget & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
