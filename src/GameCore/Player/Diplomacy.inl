#pragma once

#include "GameCore/Player/Diplomacy.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2423810
inline DiplomacyBlackboard& Diplomacy::EditBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x2910560
inline GameCore::Player::DiplomacyBlackboard & Diplomacy::GetBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x206da50
inline const GameCore::Player::DiplomacyBlackboard & Diplomacy::GetBlackboard() const {
    return m_blackboard.get();
}

} // namespace GameCore::Player
