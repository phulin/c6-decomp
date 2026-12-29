#pragma once
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/Localization/String.hpp"
inline void GameCore::Reporting::Notification::Instance::RegisterDefault() {
}
inline GameCore::Notifications::Severity::Types GameCore::Reporting::Notification::Instance::GetSeverity() const { return m_eSeverity; }
inline int GameCore::Reporting::Notification::Instance::GetCount() const { return m_iCount; }
inline bool GameCore::Reporting::Notification::Instance::HasBeenActivated() const { return m_bHasBeenActivated; }
inline const GameCore::Reporting::Notification::ParameterMap & GameCore::Reporting::Notification::Instance::GetParameters() const { return m_kParameters; }
inline const GameCore::PlotCoord & GameCore::Reporting::Notification::Instance::GetLocation() const { return m_kLocation; }
inline const GameCore::Player::ComponentID & GameCore::Reporting::Notification::Instance::GetTarget() const { return m_kTarget; }
inline bool GameCore::Reporting::Notification::Instance::IsDismissed() const { return m_bDismissed; }
inline int GameCore::Reporting::Notification::Instance::GetAddedTurn() const { return m_iAddedOnTurn; }
namespace GameCore::Reporting::Notification {
inline PlayerTypes Instance::GetPlayerID() const {
    return m_ID.GetPlayer();
}
}
namespace GameCore::Reporting::Notification {
inline Player::NotificationID Instance::GetID() const {
    return m_ID;
}
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetMessage(const Localization::String& szMessage) {
    m_szMessage = szMessage;
}
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetSummary(const Localization::String& szSummary) {
    m_szSummary = szSummary;
}
}
namespace GameCore::Reporting::Notification {
inline bool Instance::IsLocked() const {
    return m_iLockCount > 0;
}
}
namespace GameCore::Reporting::Notification {
inline bool Instance::IsTargetValid() const {
    return m_kTarget.IsValid();
}
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.parts/Notification.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
inline void GameCore::Reporting::Notification::Instance::ExpireIfSupersededBy(const GameCore::Reporting::Notification::Instance &) {}
inline void GameCore::Reporting::Notification::Instance::OnAdd() {}
namespace GameCore::Reporting::Notification {
inline void Instance::SetPool(PoolType* pkPool) { m_pkParent = pkPool; }
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetLocation(const PlotCoord& kLocation) {
    m_kLocation = kLocation;
}
}
namespace GameCore::Reporting::Notification {
inline void Instance::SetTarget(const Player::ComponentID& kTarget) {
    m_kTarget = kTarget;
}
}
