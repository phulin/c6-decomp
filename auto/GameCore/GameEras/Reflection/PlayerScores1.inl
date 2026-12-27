#pragma once
#include "GameCore/GameEras/Reflection/PlayerScores1.hpp"
namespace GameCore::GameEras::Reflection {
inline bool PlayerScores1::operator!=(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    return !(*this == rhs);
}
}
