#include "GameCore/Reporting/Notification/ConsiderDisloyalCity.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ConsiderDisloyalCity.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2b300
ConsiderDisloyalCity::ConsiderDisloyalCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_DISLOYAL_CITY) {}

// Linux XP2 RVA 0x2d2b410
bool ConsiderDisloyalCity::IsValidForPhase() const {
    return Phase::Processor::IsAllowTacticalCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2b320
void ConsiderDisloyalCity::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_CONSIDER_DISLOYAL_CITY;
}

// Linux XP2 RVA 0x2d2b440
void ConsiderDisloyalCity::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CONSIDER_DISLOYAL_CITY, &Create);
}

// Linux XP2 RVA 0x2d2b470
void ConsiderDisloyalCity::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2b420
Instance* ConsiderDisloyalCity::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderDisloyalCity.cpp",
            66, 51, 0) ConsiderDisloyalCity();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2b350
bool ConsiderDisloyalCity::IsExpired() const {
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city)
        if (city->GetJustRebelledFrom() != PlayerTypes::NO_PLAYER) return false;
    return true;
}

} // namespace GameCore::Reporting::Notification
