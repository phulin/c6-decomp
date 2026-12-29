#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "au/GameCore/Unit/Operations/NodeText.cpp.h"

namespace GameCore::Unit::Operations {

} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2da6990
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::Node & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
