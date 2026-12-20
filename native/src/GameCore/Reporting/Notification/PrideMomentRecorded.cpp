#include "GameCore/Reporting/Notification/PrideMomentRecorded.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType prideMomentRecordedPool;
}

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Instance& kCompareTo) const {
    return Instance::IsDuplicate(kCompareTo) &&
        int(m_kParameters.GetVariant(0x68081e66)) == int(kCompareTo.GetParameters().GetVariant(0x68081e66));
}

// Linux XP2 RVA 0x2d316b0
void PrideMomentRecorded::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_PRIDE_MOMENT_RECORDED, &Create);
}

// Linux XP2 RVA 0x2d31700
void PrideMomentRecorded::Unregister() {
    prideMomentRecordedPool.Clear();
}

// Linux XP2 RVA 0x2d316e0
Instance* PrideMomentRecorded::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new PrideMomentRecorded(); },
        &prideMomentRecordedPool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification
