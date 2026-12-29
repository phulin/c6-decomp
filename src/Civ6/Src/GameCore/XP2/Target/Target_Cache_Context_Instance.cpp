#include "Civ6/Src/GameCore/XP2/Target/Target_Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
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
