#include "GameCore/Reporting/Notification/ReciprocalPlayer.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ReciprocalPlayer.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d31e40
ReciprocalPlayer::ReciprocalPlayer() : Instance(Notifications::Types::NOTIFICATION_DEFAULT) {}

// Linux XP2 RVA 0x2d31e60
bool ReciprocalPlayer::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() != kCompareTo.GetType()) return false;
    const int first = m_kParameters.GetVariant(0xf06a2af2);
    const int second = m_kParameters.GetVariant(0x876d1a64);
    const int otherFirst = kCompareTo.GetParameters().GetVariant(0xf06a2af2);
    const int otherSecond = kCompareTo.GetParameters().GetVariant(0x876d1a64);
    return (first == otherFirst && second == otherSecond) ||
        (second == otherFirst && first == otherSecond);
}

// Linux XP2 RVA 0x2d31f50
void ReciprocalPlayer::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_MAKE_PEACE, &Create);
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_DECLARE_WAR, &Create);
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_MAKE_PEACE_CITY_STATE, &Create);
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_DECLARE_WAR_CITY_STATE, &Create);
}

// Linux XP2 RVA 0x2d31fc0
void ReciprocalPlayer::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d31f30
Instance* ReciprocalPlayer::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ReciprocalPlayer.cpp",
            57, 51, 0) ReciprocalPlayer();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
