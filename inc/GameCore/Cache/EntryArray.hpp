#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache { struct Entry; }

namespace GameCore::Cache {

using EntryArray = eastl::vector<GameCore::Cache::Entry, eastl::allocator>;

} // namespace GameCore::Cache
