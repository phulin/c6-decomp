#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_PrideMomentRecorded.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Instance& kCompareTo) const {
    if (Instance::IsDuplicate(kCompareTo)) {
        const int iCompareParameter = int(kCompareTo.GetParameters().GetVariant(0x68081e66));
        if (int(m_kParameters.GetVariant(0x68081e66)) == iCompareParameter) {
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
            C6_GAME_FILE(R"(XP2\Common\Notifications\Notification_PrideMomentRecorded.cpp)", "XP2/Common/Notifications/Notification_PrideMomentRecorded.cpp"),
            60, 51, 0) PrideMomentRecorded();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

PrideMomentRecorded::PrideMomentRecorded() : Instance(Notifications::Types::NOTIFICATION_PRIDE_MOMENT_RECORDED) {}

} // namespace GameCore::Reporting::Notification
