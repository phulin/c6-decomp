#include "GameCore/Reporting/Notification/ChooseBelief.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseBelief.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d295e0
ChooseBelief::ChooseBelief() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_BELIEF) {}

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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseBelief.cpp",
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
