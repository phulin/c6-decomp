#include "GameCore/Reporting/Notification/ChooseCityProduction.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseCityProduction.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d297a0
ChooseCityProduction::ChooseCityProduction() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_CITY_PRODUCTION) {}

// Linux XP2 RVA 0x2d297f0
bool ChooseCityProduction::IsDuplicate(const Instance& kCompareTo) const {
    return Instance::IsDuplicate(kCompareTo);
}

// Linux XP2 RVA 0x2d29800
bool ChooseCityProduction::IsExpired() const {
    const auto* city = GetPlayer().GetCities().Find(m_kTarget.GetID());
    if (city && !city->IsDelayedDeath() && city->GetBuildQueue().IsEmpty())
        return false;
    return true;
}

// Linux XP2 RVA 0x2d29870
bool ChooseCityProduction::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d297c0
void ChooseCityProduction::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_PRODUCTION;
}

// Linux XP2 RVA 0x2d298a0
void ChooseCityProduction::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_CITY_PRODUCTION, &Create);
}

// Linux XP2 RVA 0x2d298d0
void ChooseCityProduction::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d29880
Instance* ChooseCityProduction::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCityProduction.cpp",
            71, 51, 0) ChooseCityProduction();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
