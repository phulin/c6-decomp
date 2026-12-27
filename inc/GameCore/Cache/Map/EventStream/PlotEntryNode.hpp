#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Map::EventStream {

using PlotEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>;

} // namespace GameCore::Cache::Map::EventStream
