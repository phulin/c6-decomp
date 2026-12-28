#include "AutoVariableString.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "au/GameCore/Unit/SightModifiers.cpp.h"

namespace GameCore::Unit {











} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29cb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::SightModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
