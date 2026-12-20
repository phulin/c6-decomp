#include "GameCore/Reporting/Notification/ChooseEscapeRoute.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType chooseEscapeRoutePool;
}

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
    chooseEscapeRoutePool.Clear();
}

// Linux XP2 RVA 0x2d29e20
Instance* ChooseEscapeRoute::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new ChooseEscapeRoute(); },
        &chooseEscapeRoutePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d29dd0
bool ChooseEscapeRoute::IsExpired() const {
    const auto& player = GetPlayer();
    return !player.IsHuman() || !player.GetEspionage().HasEscapingSpy();
}

} // namespace GameCore::Reporting::Notification
