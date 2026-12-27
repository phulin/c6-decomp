#include "GameCore/Reporting/Notification/ChooseTech.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseTech.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a2d0
ChooseTech::ChooseTech() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_TECH) {}

// Linux XP2 RVA 0x2d2a320
bool ChooseTech::IsExpired() const {
    const auto& player = GetPlayer();
    const auto tech = player.GetTechs().GetResearchingTech();
    if (player.GetCities().GetCount() && player.IsHuman() && player.GetTechs().MoreToResearch() &&
        (tech == TechTypes(-1) || !player.GetTechs().CanResearch(tech))) {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2a3a0
bool ChooseTech::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2a2f0
void ChooseTech::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_RESEARCH;
}

// Linux XP2 RVA 0x2d2a3d0
void ChooseTech::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_TECH, &Create);
}

// Linux XP2 RVA 0x2d2a400
void ChooseTech::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2a3b0
Instance* ChooseTech::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseTech.cpp",
            65, 51, 0) ChooseTech();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
