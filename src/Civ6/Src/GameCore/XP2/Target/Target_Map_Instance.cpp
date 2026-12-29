#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "au/GameCore/XP2/Map/Instance.cpp.h"

namespace GameCore::XP2::Map {

// Linux XP2 RVA 0x2d7b570
Instance::Instance(GameCore::Game::Instance * pkParent)
    : GameCore::Map::Instance(pkParent) {}

// Linux XP2 RVA 0x2d7b590
void Instance::RegisterComponents() {
    GameCore::Map::Instance::RegisterComponents();
    GameCore::Map::Feature::Manager::RegisterComponent(
        "Feature", GameCore::Map::Feature::Manager::CreateComponent);
    GameCore::Map::River::Manager::RegisterComponent(
        "River", GameCore::Map::River::Manager::CreateComponent);
    GameCore::Map::Terrain::Manager::RegisterComponent(
        "Terrain", GameCore::Map::Terrain::Manager::CreateComponent);
    GameCore::Map::Territory::Container::RegisterComponent(
        "Territories", GameCore::Map::Territory::Container::CreateComponent);
    GameCore::Map::Territory::Builder::RegisterComponent(
        "TerritoryBuilder", GameCore::Map::Territory::Builder::CreateComponent);
}

} // namespace GameCore::XP2::Map
