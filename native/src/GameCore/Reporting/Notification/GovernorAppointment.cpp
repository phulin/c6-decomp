#include "GameCore/Reporting/Notification/GovernorAppointment.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType governorAppointmentPool;
}

// Linux XP2 RVA 0x2d2cf40
bool GovernorAppointment::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2ceb0
void GovernorAppointment::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GOVERNOR_APPOINTMENT;
}

// Linux XP2 RVA 0x2d2cf70
void GovernorAppointment::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_APPOINTMENT_AVAILABLE, &Create);
}

// Linux XP2 RVA 0x2d2cfa0
void GovernorAppointment::Unregister() {
    governorAppointmentPool.Clear();
}

// Linux XP2 RVA 0x2d2cf50
Instance* GovernorAppointment::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new GovernorAppointment(); },
        &governorAppointmentPool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2cee0
bool GovernorAppointment::IsExpired() const {
    const auto& player = GetPlayer();
    if (!player.IsHuman()) return true;
    const auto& governors = Player::Governors::Get(player);
    return governors.GetGovernorPoints() <= governors.GetGovernorPointsSpent() ||
        governors.HasTitleBeenConsidered();
}

} // namespace GameCore::Reporting::Notification
