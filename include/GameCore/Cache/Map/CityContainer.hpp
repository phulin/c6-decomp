#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Map/CityContainer.hpp"

namespace GameCore::Cache::Map {

class CityContainer : public GameCore::Map::CityContainer {
public:
    CityContainer(GameCore::Cache::Map::Instance * pkParent);
};

} // namespace GameCore::Cache::Map
