#pragma once
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
namespace GameCore::Reporting::Notification {
inline const Instance* PlayerNotifications::Find(uint uiID) const {
    for (auto* entry : m_lstNotifications)
        if (entry->GetID().GetID() == uiID) return entry;
    return nullptr;
}
}
namespace GameCore::Reporting::Notification {
inline bool PlayerNotifications::CanUserDismiss(uint uiID) {
    auto* entry = Find(uiID);
    return entry && entry->CanUserDismiss();
}
}
namespace GameCore::Reporting::Notification {
inline void PlayerNotifications::ExpireAllSupersededBy(const Instance& kAddedEntry) {
    for (auto* entry : m_lstNotifications)
        if (entry != &kAddedEntry) entry->ExpireIfSupersededBy(kAddedEntry);
}
}
