#include "AutoVariableString.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "au/GameCore/Unit/Operations/NodeText.cpp.h"

namespace GameCore::Unit::Operations {



} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2da6990
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::Node & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
