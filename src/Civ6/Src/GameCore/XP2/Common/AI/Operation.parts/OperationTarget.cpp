#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "au/GameCore/AI/Operation/OperationTarget.cpp.h"

namespace GameCore::AI::Operation {

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x215cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTarget & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
