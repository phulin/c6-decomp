#pragma once
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit.inl"
namespace GameCore::Unit {
inline void Experience::ChangePromoteNoFinishMoves(int iModifier) {
    // XP2 increments once regardless of the supplied modifier.
    ++m_iPromoteNoFinishMoves;
}
}
namespace GameCore::Unit {
inline void Experience::SetExperienceLocked(bool bExpLocked) {
    m_bExperienceLocked = bExpLocked;
}
}
namespace GameCore::Unit {
inline bool Experience::GetPromoteNoFinishMoves() const {
    return m_iPromoteNoFinishMoves > 0;
}
}
inline void GameCore::Unit::Experience::ChangeStoredPromotions(int value) { this->m_iStoredPromotions += value; }
