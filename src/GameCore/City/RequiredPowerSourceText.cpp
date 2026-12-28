#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "au/GameCore/City/RequiredPowerSourceText.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x28bfb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::RequiredPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
