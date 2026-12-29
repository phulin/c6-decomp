#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseBelief.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseBelief.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d29690
bool ChooseBelief::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d29600
void ChooseBelief::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_BELIEF;
}

// Linux XP2 RVA 0x2d296c0
void ChooseBelief::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_BELIEF, &Create);
}

// Linux XP2 RVA 0x2d296f0
void ChooseBelief::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d296a0
Instance* ChooseBelief::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ChooseBelief.cpp"),
            65, 51, 0) ChooseBelief();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d29630
bool ChooseBelief::IsExpired() const {
    const auto& player = GetPlayer();
    const auto* religion = player.GetReligion().GetReligionCreated();
    if (religion && player.IsHuman() &&
        player.GetReligion().GetNumBeliefsEarned() > int(religion->m_Beliefs.size())) {
        return false;
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
