#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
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
