#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_BoostTech.h"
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

// Linux XP2 RVA 0x2d29230
bool BoostTech::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() == kCompareTo.GetType()) {
        const auto thisTech = static_cast<TechTypes>(static_cast<int>(GetParameters().GetVariant(0x772a31a3)));
        const auto otherTech = static_cast<TechTypes>(static_cast<int>(kCompareTo.GetParameters().GetVariant(0x772a31a3)));
        return thisTech == otherTech;
    }
    return false;
}

// Linux XP2 RVA 0x2d292c0
void BoostTech::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_TECH_BOOST, &Create);
}

// Linux XP2 RVA 0x2d292f0
void BoostTech::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d292a0
Instance* BoostTech::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_BoostTech.cpp)", "Shared/Base/Notifications/Notification_BoostTech.cpp"),
            46, 51, 0) BoostTech();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

BoostTech::BoostTech() : Instance(Notifications::Types::NOTIFICATION_TECH_BOOST) {}

} // namespace GameCore::Reporting::Notification
