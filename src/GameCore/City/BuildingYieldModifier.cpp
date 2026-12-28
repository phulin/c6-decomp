#include "AutoVariableString.hpp"
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "au/GameCore/City/BuildingYieldModifier.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x2868800
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::BuildingYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
