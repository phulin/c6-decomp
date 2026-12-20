#include "GameCore/Reporting/Notification/CongressInSession.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

// Linux XP2 RVA 0x2d2ae90
bool GameCore::Reporting::Notification::CongressInSession::IsValidForPhase() const { return true; }

namespace GameCore::Reporting::Notification {

namespace {
PoolType congressInSessionPool;
}

// Linux XP2 RVA 0x2d2ae20
void CongressInSession::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_WORLD_CONGRESS_SESSION;
}

// Linux XP2 RVA 0x2d2ade0
void CongressInSession::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_BLOCKING, &Create);
}

// Linux XP2 RVA 0x2d2ae10
void CongressInSession::Unregister() {
    congressInSessionPool.Clear();
}

// Linux XP2 RVA 0x2d2adc0
Instance* CongressInSession::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new CongressInSession(); },
        &congressInSessionPool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2ae50
bool CongressInSession::IsExpired() const {
    return Player::Congress::Get(GetPlayerID()).GetCongressCompletedTurn() ==
            Context::Globals::GetGame()->GetCurrentGameTurn() ||
        !Congress::Manager::Get().IsInSession();
}

} // namespace GameCore::Reporting::Notification
