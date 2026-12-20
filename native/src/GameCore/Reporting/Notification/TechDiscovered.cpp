#include "GameCore/Reporting/Notification/TechDiscovered.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType techDiscoveredPool;
}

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
    techDiscoveredPool.Clear();
}

// Linux XP2 RVA 0x2d32100
Instance* TechDiscovered::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new TechDiscovered(); },
        &techDiscoveredPool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
