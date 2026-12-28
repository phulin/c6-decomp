#include "AutoVariableString.hpp"
#include "GameCore/Unit/WMDBlastResistance.inl"
#include "GameCore/Unit/DamageReduction.inl"
#include "GameCore/Unit/ForceRetreat.inl"
#include "GameCore/Unit/EnvironmentalResistance.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "au/GameCore/Unit/CombatModifiers.cpp.h"

#include <algorithm>
#include <cstdint>

namespace GameCore::Unit {





} // namespace GameCore::Unit

















































































































































// Linux XP2 RVA 0x2c29b70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::CombatModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
