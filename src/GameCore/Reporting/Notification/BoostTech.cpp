#include "GameCore/Reporting/Notification/BoostTech.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/BoostTech.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d29210
BoostTech::BoostTech() : Instance(Notifications::Types::NOTIFICATION_TECH_BOOST) {}

// Linux XP2 RVA 0x2d29230
bool BoostTech::IsDuplicate(const Instance& kCompareTo) const {
    return GetType() == kCompareTo.GetType() &&
        int(GetParameters().GetVariant(0x772a31a3)) == int(kCompareTo.GetParameters().GetVariant(0x772a31a3));
}

// Linux XP2 RVA 0x2d292c0
void BoostTech::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_TECH_BOOST, &Create);
}

// Linux XP2 RVA 0x2d292f0
void BoostTech::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d292a0
Instance* BoostTech::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_BoostTech.cpp",
            46, 51, 0) BoostTech();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
