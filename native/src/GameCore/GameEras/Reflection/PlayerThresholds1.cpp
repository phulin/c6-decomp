#include "GameCore/GameEras/Reflection/PlayerThresholds1.hpp"

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c620
bool PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    return !(*this == rhs);
}

// Linux XP2 RVA 0x274c940
bool PlayerThresholds1::operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    return vThresholdShifts == rhs.vThresholdShifts &&
           iGoldenAgeThreshold == rhs.iGoldenAgeThreshold &&
           iDarkAgeThreshold == rhs.iDarkAgeThreshold &&
           iGoldenAgeBaseThreshold == rhs.iGoldenAgeBaseThreshold &&
           iDarkAgeBaseThreshold == rhs.iDarkAgeBaseThreshold &&
           iBaseline == rhs.iBaseline;
}

} // namespace GameCore::GameEras::Reflection
