#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "au/GameCore/City/FreePowerSourceText.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x28bfaf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FreePowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
