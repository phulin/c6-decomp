#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Notification/PlayerNotifications.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Reporting/Notification/PlayerNotifications.cpp.h"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d30cd0
const Instance* PlayerNotifications::Find(uint uiID) const {
    for (auto* entry : m_lstNotifications)
        if (entry->GetID().GetID() == uiID) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d30940
Instance* PlayerNotifications::Find(uint uiID) {
    for (auto* entry : m_lstNotifications)
        if (entry->GetID().GetID() == uiID) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d30d80
Instance* PlayerNotifications::FindEndTurnBlocking(EndTurnBlockingTypes eBlockingType) {
    for (auto* entry : m_lstNotifications)
        if (entry->GetEndTurnBlocking() == eBlockingType) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d30e20
bool PlayerNotifications::HasEndTurnBlocking(EndTurnBlockingTypes eBlockingType) const {
    for (auto* entry : m_lstNotifications)
        if (entry->GetEndTurnBlocking() == eBlockingType) return entry != nullptr;
    return false;
}

// Linux XP2 RVA 0x2d30ec0
Instance* PlayerNotifications::FindAutoActivate(Notifications::Severity::Types eAtOrAbove) {
    Instance* first = nullptr;
    for (auto* entry : m_lstNotifications) {
        if (!entry || !entry->IsAutoActivate()) continue;
        const bool force = Utilities::FindVariant(entry->GetParameters(), 0xc362976f) && bool(*Utilities::FindVariant(entry->GetParameters(), 0xc362976f));
        if (int(entry->GetSeverity()) < int(eAtOrAbove) && !force) continue;
        if (entry->IsLocked()) return entry;
        if (!first && !entry->HasBeenActivated()) first = entry;
    }
    return first;
}

// Linux XP2 RVA 0x2d30fd0
Instance* PlayerNotifications::FindType(Notifications::Types eType) {
    for (auto* entry : m_lstNotifications)
        if (entry->GetType() == eType) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d31060
EndTurnBlockingTypes PlayerNotifications::GetEndTurnBlocking() const {
    Instance* best = nullptr;
    for (auto* entry : m_lstNotifications) {
        if (!entry->IsValidForPhase() ||
            entry->GetEndTurnBlocking() == EndTurnBlockingTypes::NO_ENDTURN_BLOCKING) continue;
        if (!best || entry->GetSeverity() > best->GetSeverity()) best = entry;
    }
    return best ? best->GetEndTurnBlocking() : EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
}

// Linux XP2 RVA 0x2d30840
void PlayerNotifications::Initialize(PlayerTypes ePlayer) {
    m_ePlayer = ePlayer;
    m_uiNextID = 0;
}

// Linux XP2 RVA 0x2d307a0
void PlayerNotifications::Uninitialize() {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it)
        (*it)->Release();
    m_lstNotifications.clear();
}

// Linux XP2 RVA 0x2d30850
bool PlayerNotifications::Dismiss(uint uiID) {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it) {
        if ((*it)->GetID().GetID() != uiID) continue;
        if (!(*it)->IsDismissed()) (*it)->Dismiss();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d30920
bool PlayerNotifications::CanUserDismiss(uint uiID) {
    auto* entry = Find(uiID);
    return entry && entry->CanUserDismiss();
}

// Linux XP2 RVA 0x2d309f0
bool PlayerNotifications::Activate(uint uiID, bool bByUser) {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it) {
        if ((*it)->GetID().GetID() != uiID) continue;
        if (!(*it)->IsDismissed()) (*it)->Activate(bByUser);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d30ad0
bool PlayerNotifications::IsRedundant(const Instance& kEntry) const {
    if (kEntry.IsNeeded()) {
        for (auto* entry : m_lstNotifications)
            if (!entry->IsDismissed() && kEntry.IsDuplicate(*entry)) return true;
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d30b90
Player::ComponentID PlayerNotifications::Add(Instance* pkEntry) {
    if (pkEntry->GetAddedTurn() == -1) pkEntry->SetAddedTurn();
    pkEntry->SetID(m_ePlayer, m_uiNextID++);
    m_lstNotifications.push_back(pkEntry);
    pkEntry->OnAdd();
    const auto id = pkEntry->GetID();
    Event::Send(0xf26f3acf, id);
    ExpireAllSupersededBy(*pkEntry);
    return id;
}

// Linux XP2 RVA 0x2d31130
void PlayerNotifications::DismissExpired() {
    for (auto* entry : m_lstNotifications)
        if (!entry->IsDismissed() && entry->IsExpired()) entry->Dismiss();
}

// Linux XP2 RVA 0x2d30c40
void PlayerNotifications::ExpireAllSupersededBy(const Instance& kAddedEntry) {
    for (auto* entry : m_lstNotifications)
        if (entry != &kAddedEntry) entry->ExpireIfSupersededBy(kAddedEntry);
}

// Linux XP2 RVA 0x2d311e0
void PlayerNotifications::Cleanup() {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end();) {
        if ((*it)->IsDismissed()) {
            (*it)->Release();
            it = m_lstNotifications.erase(it);
        } else {
            ++it;
        }
    }
}

// Linux XP2 RVA 0x2d312b0
void PlayerNotifications::RestoreVisualState() {
    Reporting::Event::Send(0xb93df1b5u);
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it)
        if (!(*it)->IsDismissed()) Reporting::Event::Send(0xf26f3acfu, (*it)->GetID());
}

} // namespace GameCore::Reporting::Notification
