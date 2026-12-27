#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class ICityBuildings1; }

namespace GameCore::City {

using IBuildingsPtr = std::unique_ptr<const GameCore::Interfaces::ICityBuildings1, std::default_delete<const GameCore::Interfaces::ICityBuildings1> >;

} // namespace GameCore::City
