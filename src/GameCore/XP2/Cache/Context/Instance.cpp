#include "GameCore/XP2/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Congress/Manager.hpp"
#include "GameCore/Cache/Game/Climate/Manager.hpp"
#include "GameCore/Cache/Map/Feature/Manager.hpp"
#include "GameCore/Cache/Map/River/Manager.hpp"
#include "GameCore/Cache/Map/Terrain/Manager.hpp"
#include "au/GameCore/XP2/Cache/Context/Instance.cpp.h"

namespace GameCore::XP2::Cache::Context {

// Linux XP2 RVA 0x2d76300
void Instance::RegisterComponents(uint uiParentComponentType) {
    if (uiParentComponentType == 0xbd0269ddu) {
        GameCore::Cache::Game::Climate::Manager::RegisterComponent(
            "GameClimate", GameCore::Cache::Game::Climate::Manager::CreateComponent);
        GameCore::Cache::Congress::Manager::RegisterComponent(
            "WorldCongress", GameCore::Cache::Congress::Manager::CreateComponent);
    } else if (uiParentComponentType == 0x9946ba81u) {
        GameCore::Cache::Map::Terrain::Manager::RegisterComponent(
            "Terrain", GameCore::Cache::Map::Terrain::Manager::CreateComponent);
        GameCore::Cache::Map::River::Manager::RegisterComponent(
            "RiverManager", GameCore::Cache::Map::River::Manager::CreateComponent);
        GameCore::Cache::Map::Feature::Manager::RegisterComponent(
            "FeatureManager", GameCore::Cache::Map::Feature::Manager::CreateComponent);
    }
}

} // namespace GameCore::XP2::Cache::Context
