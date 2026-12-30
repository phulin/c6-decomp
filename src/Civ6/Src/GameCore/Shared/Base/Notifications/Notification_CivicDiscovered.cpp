#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CivicDiscovered.h"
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
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_CivicDiscovered.cpp)", "Shared/Base/Notifications/Notification_CivicDiscovered.cpp"),
            47, 51, 0) CivicDiscovered();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

CivicDiscovered::CivicDiscovered() : Instance(Notifications::Types::NOTIFICATION_CIVIC_DISCOVERED) {}

} // namespace GameCore::Reporting::Notification
