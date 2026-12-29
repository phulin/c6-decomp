#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderGovernmentChange.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ConsiderGovernmentChange.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2b570
bool ConsiderGovernmentChange::IsExpired() const {
    const auto& player = GetPlayer();
    const auto& culture = player.GetCulture();
    const bool starting = Player::Initializer::GetStartingGovernmentNotification(
        *Context::Globals::GetConfiguration(), player);
    if (player.GetCities().GetCount() && culture.CivicCompletedThisTurn() &&
        (starting | culture.CivicUnlocksGovernment(culture.GetCivicCompletedThisTurn())) &&
        !culture.GovernmentChangeConsidered()) return false;
    return true;
}

// Linux XP2 RVA 0x2d2b5f0
bool ConsiderGovernmentChange::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2b600
bool ConsiderGovernmentChange::IsNeeded() const {
    return Instance::IsNeeded();
}

// Linux XP2 RVA 0x2d2b540
void ConsiderGovernmentChange::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_CONSIDER_GOVERNMENT_CHANGE;
}

// Linux XP2 RVA 0x2d2b630
void ConsiderGovernmentChange::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CONSIDER_GOVERNMENT_CHANGE, &Create);
}

// Linux XP2 RVA 0x2d2b660
void ConsiderGovernmentChange::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2b610
Instance* ConsiderGovernmentChange::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ConsiderGovernmentChange.cpp"),
            84, 51, 0) ConsiderGovernmentChange();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
