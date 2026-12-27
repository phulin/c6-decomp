#include "GameCore/Reporting/Notification/TechDiscovered.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/TechDiscovered.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d32070
TechDiscovered::TechDiscovered() : Instance(Notifications::Types::NOTIFICATION_TECH_DISCOVERED) {}

// Linux XP2 RVA 0x2d32090
bool TechDiscovered::IsDuplicate(const Instance& kCompareTo) const {
    return GetType() == kCompareTo.GetType() &&
        int(GetParameters().GetVariant(0x772a31a3)) == int(kCompareTo.GetParameters().GetVariant(0x772a31a3));
}

// Linux XP2 RVA 0x2d32120
void TechDiscovered::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_TECH_DISCOVERED, &Create);
}

// Linux XP2 RVA 0x2d32150
void TechDiscovered::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d32100
Instance* TechDiscovered::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_TechDiscovered.cpp",
            46, 51, 0) TechDiscovered();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
