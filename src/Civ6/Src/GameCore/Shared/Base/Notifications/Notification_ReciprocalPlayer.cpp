#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ReciprocalPlayer.h"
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

// Linux XP2 RVA 0x2d31e60
bool ReciprocalPlayer::IsDuplicate(const Instance& kCompareTo) const {
    if (GetType() == kCompareTo.GetType()) {
        const int first = m_kParameters.GetVariant(0xf06a2af2);
        const int second = m_kParameters.GetVariant(0x876d1a64);
        const int otherFirst = kCompareTo.GetParameters().GetVariant(0xf06a2af2);
        const int otherSecond = kCompareTo.GetParameters().GetVariant(0x876d1a64);
        if ((first == otherFirst && second == otherSecond) || (second == otherFirst && first == otherSecond)) return true;
    }
    return false;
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
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_ReciprocalPlayer.cpp)", "Shared/Base/Notifications/Notification_ReciprocalPlayer.cpp"),
            57, 51, 0) ReciprocalPlayer();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

ReciprocalPlayer::ReciprocalPlayer() : Instance(Notifications::Types::NOTIFICATION_DEFAULT) {}

} // namespace GameCore::Reporting::Notification
