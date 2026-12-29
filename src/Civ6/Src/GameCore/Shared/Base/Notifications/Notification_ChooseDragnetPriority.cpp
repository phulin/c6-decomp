#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseDragnetPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseDragnetPriority.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d29c70
bool ChooseDragnetPriority::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d29c10
void ChooseDragnetPriority::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_SPY_CHOOSE_DRAGNET_PRIORITY;
}

// Linux XP2 RVA 0x2d29ca0
void ChooseDragnetPriority::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_SPY_CHOOSE_DRAGNET_PRIORITY, &Create);
}

// Linux XP2 RVA 0x2d29cd0
void ChooseDragnetPriority::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d29c80
Instance* ChooseDragnetPriority::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ChooseDragnetPriority.cpp"),
            70, 51, 0) ChooseDragnetPriority();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d29c40
bool ChooseDragnetPriority::IsExpired() const {
    const auto& player = GetPlayer();
    // XP2 overwrites the spy query result with true on both paths.
    if (player.IsHuman()) player.GetEspionage().IsTrackingSpy();
    return true;
}

} // namespace GameCore::Reporting::Notification
