#pragma once
#include "GameCore/GameEras/Reflection/PlayerChoices1.hpp"
namespace GameCore::GameEras::Reflection {
inline bool PlayerChoices1::operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    return !(*this == rhs);
}
}
namespace GameCore::GameEras::Reflection {
inline bool PlayerChoices1::operator==(const PlayerChoices1& rhs) const {
    return vCommemorateOptions == rhs.vCommemorateOptions &&
           vComplimentOptions == rhs.vComplimentOptions &&
           vActiveCommemorations == rhs.vActiveCommemorations &&
           iNumAllowedCommemorations == rhs.iNumAllowedCommemorations;
}
}
