#include "GameCore/Reporting/Notification/ChooseReligion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseReligion.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a0d0
ChooseReligion::ChooseReligion() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_RELIGION) {}

// Linux XP2 RVA 0x2d2a1c0
bool ChooseReligion::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2a0f0
void ChooseReligion::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_RELIGION;
}

// Linux XP2 RVA 0x2d2a1f0
void ChooseReligion::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_RELIGION, &Create);
}

// Linux XP2 RVA 0x2d2a220
void ChooseReligion::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2a1d0
Instance* ChooseReligion::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseReligion.cpp",
            73, 51, 0) ChooseReligion();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2a120
bool ChooseReligion::IsExpired() const {
    const auto& player = GetPlayer();
    auto* religion = player.GetReligion().GetReligionCreated();
    if (player.IsHuman() && (religion == nullptr) && player.GetReligion().GetNumBeliefsEarned() > 0) {
        if (player.GetReligion().GetReligionTypeCreated() <= ReligionTypes::RELIGION_PANTHEON) return false;
        const int beliefs = player.GetReligion().GetReligionCreated()->m_Beliefs.size();
        if (beliefs < player.GetReligion().GetNumBeliefsEarned()) return false;
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
