#include "AutoVariableString.hpp"
#include "GameCore/City/HappinessModifiers.hpp"
#include "au/GameCore/City/HappinessModifiers.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x28993d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::HappinessModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
