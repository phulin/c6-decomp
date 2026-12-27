#pragma once
#include "GameCore/GameEras/Reflection/PlayerChoices1.hpp"
namespace GameCore::GameEras::Reflection {
inline bool PlayerChoices1::operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    return !(*this == rhs);
}
}
