#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace GameCore::WorldBuilder { class ChangedObjectEntry; }

namespace GameCore::WorldBuilder {

using ChangedObjectMap = std::MSVC2012::unordered_map<unsigned long long, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::hash<unsigned long long>, std::equal_to<unsigned long long>, std::allocator<std::pair<const unsigned long long, GameCore::WorldBuilder::ChangedObjectEntry> > >;

} // namespace GameCore::WorldBuilder
