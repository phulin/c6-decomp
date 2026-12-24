#pragma once

#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x1fe6b40
inline const GameCore::Map::Player::Visibility::RevealedStateArray & Player::Visibility::Instance::GetGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    return m_pbPlayerRevealed.get();
}

} // namespace GameCore::Map
