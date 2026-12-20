#include "GameCore/Reporting/Notification/ForeignCityBecameFreeCity.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType foreignCityBecameFreeCityPool;
}

// Linux XP2 RVA 0x2d2cb20
ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() : Instance(Notifications::Types::NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY) {}

// Linux XP2 RVA 0x2d2cbd0
void ForeignCityBecameFreeCity::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY, &Create);
}

// Linux XP2 RVA 0x2d2cc20
void ForeignCityBecameFreeCity::Unregister() {
    foreignCityBecameFreeCityPool.Clear();
}

// Linux XP2 RVA 0x2d2cc00
Instance* ForeignCityBecameFreeCity::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new ForeignCityBecameFreeCity(); },
        &foreignCityBecameFreeCityPool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2cb40
bool ForeignCityBecameFreeCity::IsExpired() const {
    if (Instance::IsExpired() || !IsTargetValid() || GetTarget().GetType() != Player::ComponentID::CITY)
        return true;
    const auto* city = City::CManager::GetCity(GetTarget());
    return !city || city->IsDelayedDeath() || city->GetLocation() != GetLocation();
}

} // namespace GameCore::Reporting::Notification
