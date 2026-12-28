#include "AutoVariableString.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "au/GameCore/District/AdjacencyBonusMirror.cpp.h"

namespace GameCore::District {



} // namespace GameCore::District

// Linux XP2 RVA 0x2920b00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AdjacencyBonusMirror & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
