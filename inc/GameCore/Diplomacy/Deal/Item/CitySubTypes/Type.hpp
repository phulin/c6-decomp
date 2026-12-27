#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Diplomacy::Deal::Item::CitySubTypes {

enum class Type : uint { NONE = 0, CEDE_OCCUPIED = 1, OFFER = 2, };

} // namespace GameCore::Diplomacy::Deal::Item::CitySubTypes
