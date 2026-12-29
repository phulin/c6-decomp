#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
#include "au/GameCore/Unit/AttackRangeModifiers.cpp.h"

namespace GameCore::Unit {

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29d00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::AttackRangeModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
