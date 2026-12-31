#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_BoostCivic.h"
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

// Linux XP2 RVA 0x2d29090
bool BoostCivic::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() == kCompareTo.GetType()) {
        const auto thisCivic = static_cast<CivicTypes>(static_cast<int>(GetParameters().GetVariant(0xe4d94f18)));
        const auto otherCivic = static_cast<CivicTypes>(static_cast<int>(kCompareTo.GetParameters().GetVariant(0xe4d94f18)));
        return thisCivic == otherCivic;
    }
    return false;
}

// Linux XP2 RVA 0x2d29120
void BoostCivic::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CIVIC_BOOST, &Create);
}

// Linux XP2 RVA 0x2d29150
void BoostCivic::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d29100
Instance* BoostCivic::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_BoostCivic.cpp)", "Shared/Base/Notifications/Notification_BoostCivic.cpp"),
            47, 51, 0) BoostCivic();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

BoostCivic::BoostCivic() : Instance(Notifications::Types::NOTIFICATION_CIVIC_BOOST) {}

} // namespace GameCore::Reporting::Notification
