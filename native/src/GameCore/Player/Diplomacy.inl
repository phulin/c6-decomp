#pragma once

#include "GameCore/Player/Diplomacy.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2423810
inline DiplomacyBlackboard& Diplomacy::EditBlackboard() {
    return m_blackboard.edit();
}

} // namespace GameCore::Player
