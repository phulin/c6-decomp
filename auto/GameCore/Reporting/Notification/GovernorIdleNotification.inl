#pragma once
#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
namespace GameCore::Reporting::Notification {
inline void GovernorIdleNotification::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE, &Create);
}
}
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Governors.hpp"
namespace GameCore::Reporting::Notification {
inline GovernorIdleNotification::GovernorIdleNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE) {}
}
namespace GameCore::Reporting::Notification {
inline bool GovernorIdleNotification::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}
}
namespace GameCore::Reporting::Notification {
inline void GovernorIdleNotification::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GOVERNOR_IDLE;
}
}
namespace GameCore::Reporting::Notification {
inline bool GovernorIdleNotification::IsExpired() const {
    const auto& player = GetPlayer();
    if (player.IsHuman()) {
        const auto& governors = Player::Governors::Get(player);
        if (governors.HaveIdleGovernors() && !governors.HasTitleBeenConsidered()) {
            return false;
        }
    }
    return true;
}
}
