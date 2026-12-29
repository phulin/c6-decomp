#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
namespace GameCore::GameEras::Reflection {
inline bool PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    return !(*this == rhs);
}
}
namespace GameCore::GameEras::Reflection {
inline bool PlayerThresholds1::operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    if (vThresholdShifts.size() != rhs.vThresholdShifts.size()) return false;
    for (uint i = 0; i < vThresholdShifts.size(); ++i)
        if (vThresholdShifts[i] != rhs.vThresholdShifts[i]) return false;
    return iGoldenAgeThreshold == rhs.iGoldenAgeThreshold &&
           iDarkAgeThreshold == rhs.iDarkAgeThreshold &&
           iGoldenAgeBaseThreshold == rhs.iGoldenAgeBaseThreshold &&
           iDarkAgeBaseThreshold == rhs.iDarkAgeBaseThreshold &&
           iBaseline == rhs.iBaseline;
}
}
