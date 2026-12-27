#include "GameCore/Reporting/Notification/CivicDiscovered.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/CivicDiscovered.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a680
CivicDiscovered::CivicDiscovered() : Instance(Notifications::Types::NOTIFICATION_CIVIC_DISCOVERED) {}

// Linux XP2 RVA 0x2d2a6a0
bool CivicDiscovered::IsDuplicate(const Instance& kCompareTo) const {
    return GetType() == kCompareTo.GetType() &&
        int(GetParameters().GetVariant(0xe4d94f18)) == int(kCompareTo.GetParameters().GetVariant(0xe4d94f18));
}

// Linux XP2 RVA 0x2d2a730
void CivicDiscovered::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CIVIC_DISCOVERED, &Create);
}

// Linux XP2 RVA 0x2d2a760
void CivicDiscovered::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2a710
Instance* CivicDiscovered::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CivicDiscovered.cpp",
            47, 51, 0) CivicDiscovered();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
