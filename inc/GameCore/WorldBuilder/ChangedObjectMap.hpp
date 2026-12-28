#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace GameCore::WorldBuilder { class ChangedObjectEntry; }

namespace GameCore::WorldBuilder {

using ChangedObjectMap = std::MSVC2012::unordered_map<std::uint64_t, GameCore::WorldBuilder::ChangedObjectEntry, std::MSVC2012::hash<std::uint64_t>, std::equal_to<std::uint64_t>, std::allocator<std::pair<const std::uint64_t, GameCore::WorldBuilder::ChangedObjectEntry> > >;

} // namespace GameCore::WorldBuilder
