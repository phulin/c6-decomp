#include "GameCore/Reporting/Notification/GovernorPromotionNotification.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/GovernorPromotionNotification.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2d3c0
GovernorPromotionNotification::GovernorPromotionNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_PROMOTION_AVAILABLE) {}

// Linux XP2 RVA 0x2d2d470
bool GovernorPromotionNotification::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2d3e0
void GovernorPromotionNotification::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GOVERNOR_PROMOTION;
}

// Linux XP2 RVA 0x2d2d4a0
void GovernorPromotionNotification::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_PROMOTION_AVAILABLE, &Create);
}

// Linux XP2 RVA 0x2d2d4d0
void GovernorPromotionNotification::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2d480
Instance* GovernorPromotionNotification::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorPromotion.cpp",
            66, 51, 0) GovernorPromotionNotification();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2d410
bool GovernorPromotionNotification::IsExpired() const {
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
