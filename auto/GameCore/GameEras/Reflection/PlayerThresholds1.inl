#pragma once
#include "GameCore/GameEras/Reflection/PlayerThresholds1.hpp"
namespace GameCore::GameEras::Reflection {
inline bool PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    return !(*this == rhs);
}
}
