#include "GameCore/Reporting/Notification/ForeignCityBecameFreeCity.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ForeignCityBecameFreeCity.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2cb20
ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() : Instance(Notifications::Types::NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY) {}

// Linux XP2 RVA 0x2d2cbd0
void ForeignCityBecameFreeCity::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY, &Create);
}

// Linux XP2 RVA 0x2d2cc20
void ForeignCityBecameFreeCity::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2cc00
Instance* ForeignCityBecameFreeCity::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ForeignCityBecameFreeCity.cpp",
            72, 51, 0) ForeignCityBecameFreeCity();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2cb40
bool ForeignCityBecameFreeCity::IsExpired() const {
    if (Instance::IsExpired() || !IsTargetValid() || GetTarget().GetType() != Player::ComponentID::CITY)
        return true;
    const auto* city = City::CManager::GetCity(GetTarget());
    if (!city) return true;
    if (city->IsDelayedDeath()) return true;
    if (city->GetLocation() != GetLocation()) return true;
    return false;
}

} // namespace GameCore::Reporting::Notification
