#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotPropertiesEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Map::EventStream {

using PlotPropertiesEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>;

} // namespace GameCore::Cache::Map::EventStream
