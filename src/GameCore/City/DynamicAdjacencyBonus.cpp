#include "AutoVariableString.hpp"
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "au/GameCore/City/DynamicAdjacencyBonus.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x2899330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::DynamicAdjacencyBonus & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
