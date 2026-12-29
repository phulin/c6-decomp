#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorIdle.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/GovernorIdleNotification.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2d150
void GovernorIdleNotification::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2d100
Instance* GovernorIdleNotification::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON_NOTIFICATIONS("Notification_GovernorIdle.cpp"),
            66, 51, 0) GovernorIdleNotification();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

void GovernorIdleNotification::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE, &Create);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

void GovernorIdleNotification::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GOVERNOR_IDLE;
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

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
