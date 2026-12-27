#pragma once
#include "GameEffects/Objects/Player.hpp"
namespace GameEffects::Objects {
inline Player::~Player() = default;
}
inline GameEffects::PlayerSubType GameEffects::Objects::Player::GetPlayerSubType() const { return m_SubType; }
namespace GameEffects::Objects {
inline int32_t Player::GetPlayerSubValue() const {
    return m_SubValue;
}
}
