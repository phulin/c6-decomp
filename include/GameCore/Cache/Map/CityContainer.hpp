#pragma once

#include "xp2/types.hpp"
#include "GameCore/Map/CityContainer.hpp"

namespace GameCore::Cache::Map {

class CityContainer : public GameCore::Map::CityContainer {
public:
    // XP2 declaration 0x27bb220
    CityContainer(GameCore::Map::IInstance * pkParent);
};

} // namespace GameCore::Cache::Map
