#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_TechDiscovered.h"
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

// Linux XP2 RVA 0x2d32090
bool TechDiscovered::IsDuplicate(const Instance& kCompareTo) const {
    return GetType() == kCompareTo.GetType() &&
        int(GetParameters().GetVariant(0x772a31a3)) == int(kCompareTo.GetParameters().GetVariant(0x772a31a3));
}

// Linux XP2 RVA 0x2d32120
void TechDiscovered::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_TECH_DISCOVERED, &Create);
}

// Linux XP2 RVA 0x2d32150
void TechDiscovered::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d32100
Instance* TechDiscovered::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_TechDiscovered.cpp)", "Shared/Base/Notifications/Notification_TechDiscovered.cpp"),
            46, 51, 0) TechDiscovered();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

TechDiscovered::TechDiscovered() : Instance(Notifications::Types::NOTIFICATION_TECH_DISCOVERED) {}

} // namespace GameCore::Reporting::Notification
