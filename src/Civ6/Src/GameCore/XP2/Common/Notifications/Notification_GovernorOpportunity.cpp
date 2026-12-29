#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorOpportunity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/GovernorOpportunity.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2d2b0
bool GovernorOpportunity::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2d220
void GovernorOpportunity::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GOVERNOR_OPPORTUNITY;
}

// Linux XP2 RVA 0x2d2d2e0
void GovernorOpportunity::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_OPPORTUNITY_AVAILABLE, &Create);
}

// Linux XP2 RVA 0x2d2d310
void GovernorOpportunity::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2d2c0
Instance* GovernorOpportunity::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON_NOTIFICATIONS("Notification_GovernorOpportunity.cpp"),
            66, 51, 0) GovernorOpportunity();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2d250
bool GovernorOpportunity::IsExpired() const {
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
