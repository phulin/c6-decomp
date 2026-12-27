#include "GameCore/Reporting/Notification/PrideMomentRecorded.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/PrideMomentRecorded.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d31620
PrideMomentRecorded::PrideMomentRecorded() : Instance(Notifications::Types::NOTIFICATION_PRIDE_MOMENT_RECORDED) {}

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Instance& kCompareTo) const {
    if (Instance::IsDuplicate(kCompareTo)) {
        const int iParameter = int(m_kParameters.GetVariant(0x68081e66));
        const int iCompareParameter = int(kCompareTo.GetParameters().GetVariant(0x68081e66));
        if (iParameter == iCompareParameter) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d316b0
void PrideMomentRecorded::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_PRIDE_MOMENT_RECORDED, &Create);
}

// Linux XP2 RVA 0x2d31700
void PrideMomentRecorded::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d316e0
Instance* PrideMomentRecorded::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_PrideMomentRecorded.cpp",
            60, 51, 0) PrideMomentRecorded();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
