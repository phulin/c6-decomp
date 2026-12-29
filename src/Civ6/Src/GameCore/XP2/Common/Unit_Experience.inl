#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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

// Linux XP2 RVA 0x26b0c40
inline void Experience::ResetCanPromote(bool bPromote) {
    m_bCanPromote = bPromote;
    m_bExperienceLocked = bPromote;
}

} // namespace GameCore::Unit

namespace GameCore::Unit {

// Linux XP2 RVA 0x213cfe0
inline const Experience::NameString& Experience::GetVeteranName() const {
    return m_sVeteranName;
}

} // namespace GameCore::Unit
