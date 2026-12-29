#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderRazeCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ConsiderRazeCity.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2b760
bool ConsiderRazeCity::IsExpired() const {
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city)
        if (city->GetJustConqueredFrom() != PlayerTypes::NO_PLAYER) return false;
    return true;
}

// Linux XP2 RVA 0x2d2b820
bool ConsiderRazeCity::IsValidForPhase() const {
    return Phase::Processor::IsAllowTacticalCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2b730
void ConsiderRazeCity::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_CONSIDER_RAZE_CITY;
}

// Linux XP2 RVA 0x2d2b850
void ConsiderRazeCity::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CONSIDER_RAZE_CITY, &Create);
}

// Linux XP2 RVA 0x2d2b880
void ConsiderRazeCity::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2b830
Instance* ConsiderRazeCity::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ConsiderRazeCity.cpp"),
            66, 51, 0) ConsiderRazeCity();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
