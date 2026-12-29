#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"
#include "au/GameCore/Unit/SightModifiers.cpp.h"

namespace GameCore::Unit {

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29cb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::SightModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
