#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType governorIdleNotificationPool;
}

// Linux XP2 RVA 0x2d2d0f0
bool GovernorIdleNotification::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2d070
void GovernorIdleNotification::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GOVERNOR_IDLE;
}

// Linux XP2 RVA 0x2d2d120
void GovernorIdleNotification::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE, &Create);
}

// Linux XP2 RVA 0x2d2d150
void GovernorIdleNotification::Unregister() {
    governorIdleNotificationPool.Clear();
}

// Linux XP2 RVA 0x2d2d100
Instance* GovernorIdleNotification::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new GovernorIdleNotification(); },
        &governorIdleNotificationPool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2d0a0
bool GovernorIdleNotification::IsExpired() const {
    const auto& player = GetPlayer();
    if (!player.IsHuman()) return true;
    const auto& governors = Player::Governors::Get(player);
    return !governors.HaveIdleGovernors() ||
        governors.HasTitleBeenConsidered();
}

} // namespace GameCore::Reporting::Notification
