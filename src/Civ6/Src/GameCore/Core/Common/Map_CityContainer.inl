#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {
inline GameCore::Player::ComponentID CityContainer::GetCity(int x, int y) const {
    return GetCity(PlotCoord(x, y));
}
}
namespace GameCore::Map {
inline GameCore::Player::ComponentID CityContainer::GetDistrict(int x, int y) const {
    return GetDistrict(PlotCoord(x, y));
}
}
