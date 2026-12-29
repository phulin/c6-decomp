#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "au/GameCore/Unit/Operations/OperationQueue.cpp.h"

// Linux XP2 RVA 0x2da69e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::OperationQueue & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit::Operations {
OperationQueue::OperationQueue() = default;
}
