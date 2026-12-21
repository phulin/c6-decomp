#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Reporting/Value.hpp"

// Linux XP2 RVA 0x2d2e650
void GameCore::Reporting::Notification::Instance::RegisterDefault() {
}

// Linux XP2 RVA 0x2722dc0
GameCore::Notifications::Types GameCore::Reporting::Notification::Instance::GetType() const { return m_eType; }

// Linux XP2 RVA 0x2cd05c0
GameCore::Notifications::Severity::Types GameCore::Reporting::Notification::Instance::GetSeverity() const { return m_eSeverity; }

// Linux XP2 RVA 0x2cd0420
int GameCore::Reporting::Notification::Instance::GetCount() const { return m_iCount; }

// Linux XP2 RVA 0x2d313c0
bool GameCore::Reporting::Notification::Instance::HasBeenActivated() const { return m_bHasBeenActivated; }

// Linux XP2 RVA 0x2cd0330
const GameCore::Reporting::Notification::ParameterMap & GameCore::Reporting::Notification::Instance::GetParameters() const { return m_kParameters; }

// Linux XP2 RVA 0x2cd02f0
const GameCore::PlotCoord & GameCore::Reporting::Notification::Instance::GetLocation() const { return m_kLocation; }

// Linux XP2 RVA 0x2cd0300
const GameCore::Player::ComponentID & GameCore::Reporting::Notification::Instance::GetTarget() const { return m_kTarget; }

// Linux XP2 RVA 0x2722dd0
bool GameCore::Reporting::Notification::Instance::IsDismissed() const { return m_bDismissed; }

// Linux XP2 RVA 0x2cd0410
int GameCore::Reporting::Notification::Instance::GetAddedTurn() const { return m_iAddedOnTurn; }

// Linux XP2 RVA 0x2d29200
bool GameCore::Reporting::Notification::Instance::IsValidForPhase() const { return true; }

// Linux XP2 RVA 0x2d2e2c0
bool GameCore::Reporting::Notification::Instance::CanUserDismiss() const { return m_bCanUserDismiss; }

// Linux XP2 RVA 0x2d2e4c0
void GameCore::Reporting::Notification::Instance::ExpireIfSupersededBy(const GameCore::Reporting::Notification::Instance &) {}

// Linux XP2 RVA 0x2d2e4b0
void GameCore::Reporting::Notification::Instance::OnAdd() {}

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2d6a0
Instance::Instance(Notifications::Types eType) : m_eType(eType), m_eSeverity(Notifications::Severity::Types::LOW),
      m_eGroup(Notifications::Group::Types(0xb6fa1284)), m_pkParent(nullptr),
      m_iAddedOnTurn(-1), m_iExpireOnTurnDelta(0), m_iCount(-1), m_iLockCount(0),
      m_bDismissed(false), m_bCanUserDismiss(true), m_bBlocksTurnAdvancement(false),
      m_bIsExpired(false), m_bIsAutoActivate(false), m_bHasBeenActivated(false) {}

// Linux XP2 RVA 0x2d2e1e0
const Player::Instance& Instance::GetPlayer() const {
    return Context::Globals::GetPlayer(GetPlayerID());
}

// Linux XP2 RVA 0x2cd0560
PlayerTypes Instance::GetPlayerID() const {
    return m_ID.GetPlayer();
}

// Linux XP2 RVA 0x2722e10
Player::NotificationID Instance::GetID() const {
    return m_ID;
}

// Linux XP2 RVA 0x2d2e1f0
bool Instance::IsAutoActivate() const {
    if (m_bHasBeenActivated) return true;
    if (!Context::Globals::GetConfiguration()->IsNetworkMultiplayer()) {
        const auto* row = Definitions::GetNotificationDefinitions().Find(uint(m_eType));
        if (row && !row->IsShowIconSinglePlayer()) return true;
    }
    return m_bIsAutoActivate;
}

// Linux XP2 RVA 0x2cd1450
void Instance::SetMessage(const Localization::String& szMessage) {
    m_szMessage = szMessage;
}

// Linux XP2 RVA 0x2cd1460
void Instance::SetSummary(const Localization::String& szSummary) {
    m_szSummary = szSummary;
}

// Linux XP2 RVA 0x2ab70e0
bool Instance::IsLocked() const {
    return m_iLockCount > 0;
}

// Linux XP2 RVA 0x2d2e4d0
int Instance::GetLock() const {
    return ++const_cast<Instance*>(this)->m_iLockCount;
}

// Linux XP2 RVA 0x2d2e4e0
int Instance::ReleaseLock() const {
    auto& count = const_cast<Instance*>(this)->m_iLockCount;
    count = count > 1 ? count - 1 : 0;
    return count;
}

// Linux XP2 RVA 0x2d28fe0
void Instance::SetLocation(const PlotCoord& kLocation) {
    m_kLocation = kLocation;
}

// Linux XP2 RVA 0x2cd0660
bool Instance::IsTargetValid() const {
    return m_kTarget.IsValid();
}

// Linux XP2 RVA 0x2d28ff0
void Instance::SetTarget(const Player::ComponentID& kTarget) {
    m_kTarget = kTarget;
}

// Linux XP2 RVA 0x2d2de80
Instance& Instance::operator=(const Instance& rhs) {
    m_ID = rhs.m_ID;
    m_eType = rhs.m_eType;
    m_eSeverity = rhs.m_eSeverity;
    m_szMessage = rhs.m_szMessage;
    m_szSummary = rhs.m_szSummary;
    m_kLocation = rhs.m_kLocation;
    m_kTarget = rhs.m_kTarget;
    m_iAddedOnTurn = rhs.m_iAddedOnTurn;
    m_iExpireOnTurnDelta = rhs.m_iExpireOnTurnDelta;
    m_bDismissed = rhs.m_bDismissed;
    m_bCanUserDismiss = rhs.m_bCanUserDismiss;
    m_bBlocksTurnAdvancement = rhs.m_bBlocksTurnAdvancement;
    m_bIsExpired = rhs.m_bIsExpired;
    m_bIsAutoActivate = rhs.m_bIsAutoActivate;
    m_bHasBeenActivated = rhs.m_bHasBeenActivated;
    return *this;
}

// Linux XP2 RVA 0x2d2de30
void Instance::Release() {
    if (m_pkParent) {
        m_pkParent->push_back(this);
        m_pkParent = nullptr;
    } else {
        delete this;
    }
}

// Linux XP2 RVA 0x2d2e250
bool Instance::IsExpired() const {
    return AutoExpires() &&
        Context::Globals::GetGame()->GetCurrentGameTurn() >= m_iAddedOnTurn + m_iExpireOnTurnDelta;
}

// Linux XP2 RVA 0x2d2e290
bool Instance::IsNeeded() const {
    if (m_bBlocksTurnAdvancement) {
        if (IsExpired()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2e2b0
bool Instance::AutoExpires() const {
    return m_iExpireOnTurnDelta > 0;
}

// Linux XP2 RVA 0x2d2e3b0
EndTurnBlockingTypes Instance::GetEndTurnBlocking() const {
    return m_bDismissed || IsExpired() ? EndTurnBlockingTypes::NO_ENDTURN_BLOCKING
                                      : m_eDefaultEndTurnBlockingType;
}

// Linux XP2 RVA 0x2d2e2d0
bool Instance::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() != kCompareTo.GetType() || !(GetLocation() == kCompareTo.GetLocation()) ||
        !(GetTarget() == kCompareTo.GetTarget())) return false;
    const auto* unique = m_kParameters.FindVariant(0x42fc7f19);
    if (unique && bool(*unique)) return false;
    const auto* subtype = m_kParameters.FindVariant(0x55c7a3f8);
    const auto* other = kCompareTo.m_kParameters.FindVariant(0x55c7a3f8);
    if (subtype != nullptr && other != nullptr) {
        return int(*subtype) == int(*other);
    }
    if (subtype == nullptr && other == nullptr) return true;
    return false;
}

// Linux XP2 RVA 0x2d2dd10
void Instance::InitializeText() {
    const auto* row = Definitions::GetNotificationDefinitions().Find(uint(m_eType));
    if (!row) return;
    if (row->GetMessageA()) m_szMessage = row->GetMessageA();
    if (row->GetSummary()) m_szSummary = row->GetSummary();
}

// Linux XP2 RVA 0x2d2dd80
void Instance::Activate(bool bByUser) {
    m_bHasBeenActivated = true;
    Event::Send(Event::Type(0x25f6cfd), Value(0xeab69e5a, GetID()), Value(0x78a2f946, bByUser));
}

// Linux XP2 RVA 0x2d2e660
void Instance::UnregisterDefault() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2e5b0
Instance* Instance::Create(Instance *(* fnCreator)(Notifications::Types), PoolType* pkPool, Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance* entry;
    if (pkPool->size()) {
        entry = pkPool->back();
        pkPool->pop_back();
    } else {
        entry = fnCreator(eType);
    }
    entry->Initialize(eType, ePlayer, bIsAuto, pkParameters);
    entry->SetPool(pkPool);
    return entry;
}

// Linux XP2 RVA 0x2d2e450
void Instance::Dismiss() {
    m_bDismissed = true;
    Event::Send(Event::Type(0x9ad1c020), GetID());
}

// Linux XP2 RVA 0x2d2dd00
void Instance::SetPlayerID(PlayerTypes ePlayer) {
    m_ID.SetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2d2e3e0
void Instance::SetID(PlayerTypes ePlayer, uint uiID) {
    m_ID.SetPlayer(ePlayer);
    m_ID.SetID(uiID);
}

// Linux XP2 RVA 0x2d2e410
void Instance::SetAddedTurn() {
    m_iAddedOnTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
}

} // namespace GameCore::Reporting::Notification
