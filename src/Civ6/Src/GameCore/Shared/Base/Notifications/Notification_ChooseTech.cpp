#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseTech.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseTech.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a320
bool ChooseTech::IsExpired() const {
    const auto& player = GetPlayer();
    const auto tech = player.GetTechs().GetResearchingTech();
    if (player.GetCities().GetCount() > 0 && player.IsHuman() && player.GetTechs().MoreToResearch() &&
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
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ChooseTech.cpp"),
            65, 51, 0) ChooseTech();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
