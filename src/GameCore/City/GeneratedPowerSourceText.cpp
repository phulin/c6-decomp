#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "au/GameCore/City/GeneratedPowerSourceText.cpp.h"

namespace GameCore::City {



} // namespace GameCore::City

// Linux XP2 RVA 0x28bfbe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::GeneratedPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
