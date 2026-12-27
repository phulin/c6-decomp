#include "GameCore/GameEras/Reflection/PlayerChoices1.hpp"

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c610
bool PlayerChoices1::operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    return !(*this == rhs);
}

// Linux XP2 RVA 0x274c7a0
bool PlayerChoices1::operator==(const PlayerChoices1& rhs) const {
    return vCommemorateOptions == rhs.vCommemorateOptions &&
           vComplimentOptions == rhs.vComplimentOptions &&
           vActiveCommemorations == rhs.vActiveCommemorations &&
           iNumAllowedCommemorations == rhs.iNumAllowedCommemorations;
}

} // namespace GameCore::GameEras::Reflection
