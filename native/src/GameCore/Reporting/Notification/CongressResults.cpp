#include "GameCore/Reporting/Notification/CongressResults.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

// Linux XP2 RVA 0x2d2aff0
bool GameCore::Reporting::Notification::CongressResults::IsExpired() const { return false; }

// Linux XP2 RVA 0x2d2b000
bool GameCore::Reporting::Notification::CongressResults::IsValidForPhase() const { return true; }

namespace GameCore::Reporting::Notification {

namespace {
PoolType congressResultsPool;
}

// Linux XP2 RVA 0x2d2afd0
void CongressResults::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_WORLD_CONGRESS_RESULTS;
}

// Linux XP2 RVA 0x2d2af90
void CongressResults::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_RESULTS, &Create);
}

// Linux XP2 RVA 0x2d2afc0
void CongressResults::Unregister() {
    congressResultsPool.Clear();
}

// Linux XP2 RVA 0x2d2af70
Instance* CongressResults::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new CongressResults(); },
        &congressResultsPool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
