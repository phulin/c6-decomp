#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/City/Manager.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c100
const GameCore::Cache::City::Instance * Manager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid() || !Player::Manager::GetInstance().IsValid(kCityID.GetOwner())) return nullptr;
    return Context::GetPlayer(kCityID.GetOwner()).GetCities().Find(kCityID.GetID());
}

} // namespace GameCore::Cache::City
