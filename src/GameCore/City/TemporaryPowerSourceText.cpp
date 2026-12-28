#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "au/GameCore/City/TemporaryPowerSourceText.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x28bfb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TemporaryPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
