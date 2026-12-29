#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache { struct Entry; }

namespace GameCore::Cache {

using HandlerMap = eastl::hash_map<unsigned int, eastl::vector<GameCore::Cache::Entry, eastl::allocator>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Cache
