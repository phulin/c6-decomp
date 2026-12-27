#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class IInstance; }

#include "GameCore/Map/CityContainer.hpp"

namespace GameCore::Cache::Map {

class CityContainer : public GameCore::Map::CityContainer {
public:
    // XP2 declaration 0x27bb220
    CityContainer(GameCore::Map::IInstance * pkParent);
};

} // namespace GameCore::Cache::Map
