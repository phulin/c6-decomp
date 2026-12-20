#include "GameCore/Reporting/Notification/BoostCivic.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType boostCivicPool;
}

// Linux XP2 RVA 0x2d29090
bool BoostCivic::IsDuplicate(const Instance& kCompareTo) const {
    return GetType() == kCompareTo.GetType() &&
        int(GetParameters().GetVariant(0xe4d94f18)) == int(kCompareTo.GetParameters().GetVariant(0xe4d94f18));
}

// Linux XP2 RVA 0x2d29120
void BoostCivic::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CIVIC_BOOST, &Create);
}

// Linux XP2 RVA 0x2d29150
void BoostCivic::Unregister() {
    boostCivicPool.Clear();
}

// Linux XP2 RVA 0x2d29100
Instance* BoostCivic::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new BoostCivic(); },
        &boostCivicPool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
