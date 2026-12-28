#include "AutoVariableString.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "au/GameCore/Unit/HealthModifiers.cpp.h"

namespace GameCore::Unit {



















} // namespace GameCore::Unit





// Linux XP2 RVA 0x2c29bc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
