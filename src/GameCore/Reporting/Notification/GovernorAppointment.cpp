#include "GameCore/Reporting/Notification/GovernorAppointment.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/GovernorAppointment.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2ce90
GovernorAppointment::GovernorAppointment() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_APPOINTMENT_AVAILABLE) {}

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
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2cf50
Instance* GovernorAppointment::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorAppointment.cpp",
            66, 51, 0) GovernorAppointment();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2cee0
bool GovernorAppointment::IsExpired() const {
    const auto& player = GetPlayer();
    if (player.IsHuman()) {
        const auto& governors = Player::Governors::Get(player);
        if (governors.GetGovernorPoints() > governors.GetGovernorPointsSpent() &&
            !governors.HasTitleBeenConsidered()) {
            return false;
        }
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
