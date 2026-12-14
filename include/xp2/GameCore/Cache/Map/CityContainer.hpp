#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/CityContainer.hpp"

namespace xp2::GameCore::Cache::Map {

class CityContainer : public GameCore::Map::CityContainer {
public:
    // XP2 declaration 0x27bb220
    CityContainer(GameCore::Map::IInstance * pkParent);
};

} // namespace xp2::GameCore::Cache::Map
