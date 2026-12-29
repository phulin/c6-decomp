#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"

namespace GameCore::Cache::Map {

class CityContainer : public GameCore::Map::CityContainer {
public:
    // XP2 declaration 0x27bb220
    CityContainer(GameCore::Map::IInstance * pkParent);
};

} // namespace GameCore::Cache::Map
