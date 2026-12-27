#include "GameCore/GameEras/Reflection/PlayerThresholds1.hpp"
#include "uint.hpp"

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c620
bool PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    return !(*this == rhs);
}

// Linux XP2 RVA 0x274c940
bool PlayerThresholds1::operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    if (vThresholdShifts.size() != rhs.vThresholdShifts.size()) return false;
    for (uint i = 0; i < vThresholdShifts.size(); ++i)
        if (vThresholdShifts[i] != rhs.vThresholdShifts[i]) return false;
    return iGoldenAgeThreshold == rhs.iGoldenAgeThreshold &&
           iDarkAgeThreshold == rhs.iDarkAgeThreshold &&
           iGoldenAgeBaseThreshold == rhs.iGoldenAgeBaseThreshold &&
           iDarkAgeBaseThreshold == rhs.iDarkAgeBaseThreshold &&
           iBaseline == rhs.iBaseline;
}

} // namespace GameCore::GameEras::Reflection
