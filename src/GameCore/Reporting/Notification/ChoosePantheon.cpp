#include "GameCore/Reporting/Notification/ChoosePantheon.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChoosePantheon.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d29f20
ChoosePantheon::ChoosePantheon() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_PANTHEON) {}

// Linux XP2 RVA 0x2d29fc0
bool ChoosePantheon::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d29f40
void ChoosePantheon::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_PANTHEON;
}

// Linux XP2 RVA 0x2d29ff0
void ChoosePantheon::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_PANTHEON, &Create);
}

// Linux XP2 RVA 0x2d2a020
void ChoosePantheon::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d29fd0
Instance* ChoosePantheon::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChoosePantheon.cpp",
            60, 51, 0) ChoosePantheon();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d29f70
bool ChoosePantheon::IsExpired() const {
    const auto& player = GetPlayer();
    if (player.IsHuman() && !player.GetReligion().HasCreatedPantheon() &&
        player.GetReligion().CanCreatePantheon(true)) {
        return false;
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
