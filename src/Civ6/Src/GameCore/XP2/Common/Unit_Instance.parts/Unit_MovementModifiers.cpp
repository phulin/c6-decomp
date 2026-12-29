#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "au/GameCore/Unit/MovementModifiers.cpp.h"
#include <algorithm>

namespace GameCore::Unit {

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::MovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
