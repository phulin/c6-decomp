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
