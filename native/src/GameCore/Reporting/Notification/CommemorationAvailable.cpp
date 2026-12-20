#include "GameCore/Reporting/Notification/CommemorationAvailable.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType commemorationAvailablePool;
}

// Linux XP2 RVA 0x2d2ac40
bool CommemorationAvailable::IsExpired() const {
    return !Context::Globals::GetGame() ||
        Game::Eras::Get().GetPlayerNumAllowedCommemorations(GetPlayer().GetID()) <= 0;
}

// Linux XP2 RVA 0x2d2ac90
bool CommemorationAvailable::IsValidForPhase() const {
    return Phase::Processor::IsAllowTacticalCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2ac10
void CommemorationAvailable::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_COMMEMORATION_AVAILABLE;
}

// Linux XP2 RVA 0x2d2acc0
void CommemorationAvailable::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_COMMEMORATION_AVAILABLE, &Create);
}

// Linux XP2 RVA 0x2d2acf0
void CommemorationAvailable::Unregister() {
    commemorationAvailablePool.Clear();
}

// Linux XP2 RVA 0x2d2aca0
Instance* CommemorationAvailable::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new CommemorationAvailable(); },
        &commemorationAvailablePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
