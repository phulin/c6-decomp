#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_AcknowledgeEmergency.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/AcknowledgeEmergency.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d28ea0
bool AcknowledgeEmergency::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d28e30
void AcknowledgeEmergency::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_EMERGENCY_NEEDS_ATTENTION;
}

// Linux XP2 RVA 0x2d28ed0
void AcknowledgeEmergency::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_EMERGENCY_NEEDS_ATTENTION, &Create);
}

// Linux XP2 RVA 0x2d28f00
void AcknowledgeEmergency::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d28eb0
Instance* AcknowledgeEmergency::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON_NOTIFICATIONS("Notification_AcknowledgeEmergency.cpp"),
            66, 51, 0) AcknowledgeEmergency();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d28e60
bool AcknowledgeEmergency::IsExpired() const {
    PlayerTypes target;
    EmergencyTypes emergency;
    return !Emergency::Manager::Get().GetNextEmergencyThatNeedsPlayerAttention(
        GetPlayer().GetID(), target, emergency);
}

} // namespace GameCore::Reporting::Notification
