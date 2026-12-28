#include "GameCore/Reporting/Notification/DedicationQuest.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/DedicationQuest.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2b930
DedicationQuest::DedicationQuest() : Instance(Notifications::Types::NOTIFICATION_DEFAULT) {}

// Linux XP2 RVA 0x2d2b950
bool DedicationQuest::IsDuplicate(const Instance& kCompareTo) const {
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

// Linux XP2 RVA 0x2d2ba30
void DedicationQuest::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_QUEST_RECORDED, &Create);
}

// Linux XP2 RVA 0x2d2ba60
void DedicationQuest::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2ba10
Instance* DedicationQuest::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_DedicationQuest.cpp",
            56, 51, 0) DedicationQuest();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
