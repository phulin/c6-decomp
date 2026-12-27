#include "GameCore/Reporting/Notification/ConsiderRazeCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ConsiderRazeCity.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2b710
ConsiderRazeCity::ConsiderRazeCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_RAZE_CITY) {}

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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderRazeCity.cpp",
            66, 51, 0) ConsiderRazeCity();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
