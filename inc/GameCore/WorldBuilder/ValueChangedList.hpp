#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder { class ValueChangedEntry; }

namespace GameCore::WorldBuilder {

using ValueChangedList = std::list<GameCore::WorldBuilder::ValueChangedEntry, std::allocator<GameCore::WorldBuilder::ValueChangedEntry> >;

} // namespace GameCore::WorldBuilder
