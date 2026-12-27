#include "GameCore/Reporting/Notification/CongressResults.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/CongressResults.cpp.h"

// Linux XP2 RVA 0x2d2af50
GameCore::Reporting::Notification::CongressResults::CongressResults() : Instance(GameCore::Notifications::Types::NOTIFICATION_WORLD_CONGRESS_RESULTS) {}

// Linux XP2 RVA 0x2d2aff0
bool GameCore::Reporting::Notification::CongressResults::IsExpired() const { return false; }

// Linux XP2 RVA 0x2d2b000
bool GameCore::Reporting::Notification::CongressResults::IsValidForPhase() const { return true; }

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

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
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2af70
Instance* CongressResults::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CongressResults.cpp",
            35, 51, 0) CongressResults();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
