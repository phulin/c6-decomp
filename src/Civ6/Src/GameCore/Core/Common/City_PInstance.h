#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class ICity1; }

namespace GameCore::City {

using IInstancePtr = std::unique_ptr<const GameCore::Interfaces::ICity1, std::default_delete<const GameCore::Interfaces::ICity1> >;

} // namespace GameCore::City
