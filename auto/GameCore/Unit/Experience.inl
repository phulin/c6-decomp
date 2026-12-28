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
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Player/Instance.inl"
namespace GameCore::Unit {
inline const GameCore::Player::Instance& Experience::GetPlayer() const {
    return GameCore::Player::Manager::Get().GetPlayer(m_pUnit->GetOwner());
}
}
namespace GameCore::Unit {
inline GameCore::Player::Instance& Experience::EditPlayer() {
    return GameCore::Player::Manager::Edit().EditPlayer(m_pUnit->GetOwner());
}
}
namespace GameCore::Unit {
inline int Experience::GetExperiencePoints() const {
    return m_iExperience;
}
}
