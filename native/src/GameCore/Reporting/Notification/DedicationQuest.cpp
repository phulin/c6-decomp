#include "GameCore/Reporting/Notification/DedicationQuest.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType dedicationQuestPool;
}

// Linux XP2 RVA 0x2d2b950
bool DedicationQuest::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() != kCompareTo.GetType()) return false;
    const int first = m_kParameters.GetVariant(0xf06a2af2);
    const int second = m_kParameters.GetVariant(0x876d1a64);
    const int otherFirst = kCompareTo.GetParameters().GetVariant(0xf06a2af2);
    const int otherSecond = kCompareTo.GetParameters().GetVariant(0x876d1a64);
    return first == otherFirst && second == otherSecond;
}

// Linux XP2 RVA 0x2d2ba30
void DedicationQuest::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_QUEST_RECORDED, &Create);
}

// Linux XP2 RVA 0x2d2ba60
void DedicationQuest::Unregister() {
    dedicationQuestPool.Clear();
}

// Linux XP2 RVA 0x2d2ba10
Instance* DedicationQuest::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new DedicationQuest(); },
        &dedicationQuestPool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
