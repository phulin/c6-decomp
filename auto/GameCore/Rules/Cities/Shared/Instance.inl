#pragma once
#include "GameCore/Rules/Cities/Shared/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/Cities.hpp"
namespace GameCore::Rules::Cities::Shared {
inline void Instance::TransferCityProperties(const ::Data::TypedVariantMap properties,
                                      GameCore::City::Instance * city) const {
    constexpr uint key = 0x64a77ab9;
    if (const auto * value = properties.FindVariant(key))
        city->EditDynamicProperties().SetVariant(key, *value);
}
}
namespace GameCore::Rules::Cities::Shared {
inline void Instance::OnCityBuildingOverrideAdded(GameCore::City::Instance & city,
                                           GameCore::BuildingTypes oldBuilding,
                                           GameCore::BuildingTypes newBuilding) const {
    const auto & manager = GameCore::Game::HeroesManager::Get();
    if (manager.IsActive()) manager.OnCityBuildingOverrideAdded(city, oldBuilding, newBuilding);
}
}
inline void GameCore::Rules::Cities::Shared::Instance::OnCityBuildingOverrideRemoved(GameCore::City::Instance &, GameCore::BuildingTypes, GameCore::BuildingTypes) const {}
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Properties/Types.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::Rules::Cities::Shared {
inline void Instance::RelocateBuildingGreatWorks(
    GameCore::City::Instance & city,
    const eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & works) const {
    if (works.size() == 0) return;
    const auto & buildings = city.GetBuildings();
    auto work = works.begin();
    const auto worksEnd = works.end();
    if (work == worksEnd) return;
    do {
        const auto index = *work;
        if (buildings.CanAddGreatWork(index, nullptr)) {
            city.EditBuildings().AddGreatWork(index);
        } else {
            auto & cities = GameCore::Context::Globals::EditPlayer(city.GetOwner()).EditCities();
            auto target = cities.begin();
            const auto citiesEnd = cities.end();
            for (; target != citiesEnd; ++target) {
                auto & targetCity = *target;
                if (targetCity.GetID() == city.GetID()) continue;
                if (targetCity.GetBuildings().CanAddGreatWork(index, nullptr))
                    targetCity.EditBuildings().AddGreatWork(index);
            }
        }
        ++work;
    } while (work != worksEnd);
}
}
namespace GameCore::Rules::Cities::Shared {
inline const GameCore::City::Instance * Instance::GetNearestPlayerCity(
    GameCore::PlayerTypes playerType, GameCore::PlotCoord location, int maxDistance) {
    int bestDistance = maxDistance + 1;
    const GameCore::City::Instance * nearest = nullptr;
    const auto * player = GameCore::Player::Manager::Get().GetValidPlayer(playerType);
    if (!player) return nullptr;
    const auto & map = GameCore::Map::Get();
    const auto & cities = player->GetCities();
    for (auto city = cities.Begin(); city != cities.End(); ++city) {
        const int distance = map.GetPlotDistance(city->GetLocation(), location);
        if (distance >= bestDistance) continue;
        nearest = GameCore::City::CManager::GetCity(city->GetComponentID());
        bestDistance = distance;
    }
    return nearest;
}
}
namespace GameCore::Rules::Cities::Shared {
inline Instance::Instance() = default;
}
