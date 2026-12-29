#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_BoostCivic.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/BoostCivic.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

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
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d29100
Instance* BoostCivic::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_BoostCivic.cpp"),
            47, 51, 0) BoostCivic();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
