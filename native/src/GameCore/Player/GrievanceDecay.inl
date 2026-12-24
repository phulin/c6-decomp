#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Diplomacy.hpp"

// Linux XP2 RVA 0x2988960
inline bool GameCore::Player::Diplomacy::IsGrievanceDecayDisabled() const {
    return m_bGrievanceDecayDisabled.get();
}

// Linux XP2 RVA 0x2988a10
inline int GameCore::Player::Diplomacy::GetGrievanceDecayModifier() const {
    return m_iGrievanceDecayModifier.get();
}
