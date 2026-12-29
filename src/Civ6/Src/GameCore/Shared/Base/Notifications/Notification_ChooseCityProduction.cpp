#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCityProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseCityProduction.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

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
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ChooseCityProduction.cpp"),
            71, 51, 0) ChooseCityProduction();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
