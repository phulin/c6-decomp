#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
namespace GameCore::Rules::Cities::Shared {
inline void Instance::OnCityBuildingOverrideAdded(GameCore::City::Instance & city,
                                           GameCore::BuildingTypes oldBuilding,
                                           GameCore::BuildingTypes newBuilding) const {
    const auto & manager = GameCore::Game::HeroesManager::Get();
    if (manager.IsActive()) manager.OnCityBuildingOverrideAdded(city, oldBuilding, newBuilding);
}
}
inline void GameCore::Rules::Cities::Shared::Instance::OnCityBuildingOverrideRemoved(GameCore::City::Instance &, GameCore::BuildingTypes, GameCore::BuildingTypes) const {}
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
