#include "GameCore/Reporting/Notification/CommemorationAvailable.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/CommemorationAvailable.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2abf0
CommemorationAvailable::CommemorationAvailable() : Instance(Notifications::Types::NOTIFICATION_COMMEMORATION_AVAILABLE) {}

// Linux XP2 RVA 0x2d2ac40
bool CommemorationAvailable::IsExpired() const {
    if (Context::Globals::GetGame() &&
        Game::Eras::Get().GetPlayerNumAllowedCommemorations(GetPlayer().GetID()) > 0) {
        return false;
    }
    return true;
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
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2aca0
Instance* CommemorationAvailable::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CommemorationAvailable.cpp",
            65, 51, 0) CommemorationAvailable();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
