#include "GameCore/Reporting/Notification/EmergencyHappenings.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/EmergencyHappenings.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2c6d0
EmergencyHappenings::EmergencyHappenings() : Instance(Notifications::Types::NOTIFICATION_DEFAULT) {}

// Linux XP2 RVA 0x2d2c6f0
bool EmergencyHappenings::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() == kCompareTo.GetType()) {
        const int first = m_kParameters.GetVariant(0xf06a2af2);
        const int second = m_kParameters.GetVariant(0x876d1a64);
        const int otherFirst = kCompareTo.GetParameters().GetVariant(0xf06a2af2);
        const int otherSecond = kCompareTo.GetParameters().GetVariant(0x876d1a64);
        if (first == otherFirst) return second == otherSecond;
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d2c7d0
void EmergencyHappenings::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_EMERGENCY_DECLARED, &Create);
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_EMERGENCY_SUCCEEDED, &Create);
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_EMERGENCY_FAILED, &Create);
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_EMERGENCY_AVERTED, &Create);
}

// Linux XP2 RVA 0x2d2c840
void EmergencyHappenings::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2c7b0
Instance* EmergencyHappenings::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_EmergencyHappenings.cpp",
            56, 51, 0) EmergencyHappenings();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
