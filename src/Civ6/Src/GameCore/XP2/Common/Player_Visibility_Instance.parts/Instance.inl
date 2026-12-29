#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x1fe6b40
inline const GameCore::Map::Player::Visibility::RevealedStateArray & Player::Visibility::Instance::GetGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const {
    return m_pbPlayerRevealed.get();
}

} // namespace GameCore::Map
