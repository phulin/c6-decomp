#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class ICityBuildQueue1; }

namespace GameCore::City {

using IBuildQueuePtr = std::unique_ptr<const GameCore::Interfaces::ICityBuildQueue1, std::default_delete<const GameCore::Interfaces::ICityBuildQueue1> >;

} // namespace GameCore::City
