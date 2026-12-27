#include "GameCore/Reporting/Notification/ChooseEscapeRoute.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseEscapeRoute.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d29d80
ChooseEscapeRoute::ChooseEscapeRoute() : Instance(Notifications::Types::NOTIFICATION_SPY_CHOOSE_ESCAPE_ROUTE) {}

// Linux XP2 RVA 0x2d29e10
bool ChooseEscapeRoute::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d29da0
void ChooseEscapeRoute::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_SPY_CHOOSE_ESCAPE_ROUTE;
}

// Linux XP2 RVA 0x2d29e40
void ChooseEscapeRoute::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_SPY_CHOOSE_ESCAPE_ROUTE, &Create);
}

// Linux XP2 RVA 0x2d29e70
void ChooseEscapeRoute::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d29e20
Instance* ChooseEscapeRoute::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseEscapeRoute.cpp",
            67, 51, 0) ChooseEscapeRoute();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d29dd0
bool ChooseEscapeRoute::IsExpired() const {
    const auto& player = GetPlayer();
    if (player.IsHuman() && player.GetEspionage().HasEscapingSpy()) {
        return false;
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
