#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2d050
GovernorIdleNotification::GovernorIdleNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE) {}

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
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2d100
Instance* GovernorIdleNotification::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorIdle.cpp",
            66, 51, 0) GovernorIdleNotification();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2d0a0
bool GovernorIdleNotification::IsExpired() const {
    const auto& player = GetPlayer();
    if (player.IsHuman()) {
        const auto& governors = Player::Governors::Get(player);
        if (governors.HaveIdleGovernors() && !governors.HasTitleBeenConsidered()) {
            return false;
        }
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
