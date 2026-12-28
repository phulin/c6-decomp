#include "AutoVariableString.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "au/GameCore/Unit/Operations/OperationQueue.cpp.h"

namespace GameCore::Unit::Operations {


} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2da69e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::OperationQueue & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit::Operations {
OperationQueue::OperationQueue() = default;
}
