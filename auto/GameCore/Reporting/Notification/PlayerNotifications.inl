#pragma once
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.inl"
#include "GameCore/Reporting/Notification/Instance.hpp"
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
