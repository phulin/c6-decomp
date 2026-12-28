#include "AutoVariableString.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "au/GameCore/Unit/HealthReligionModifiers.cpp.h"

namespace GameCore::Unit {



















} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29c10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthReligionModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
