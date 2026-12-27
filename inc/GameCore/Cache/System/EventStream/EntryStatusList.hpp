#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::System::EventStream { struct EntryStatus; }

namespace GameCore::Cache::System::EventStream {

using EntryStatusList = eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>;

} // namespace GameCore::Cache::System::EventStream
