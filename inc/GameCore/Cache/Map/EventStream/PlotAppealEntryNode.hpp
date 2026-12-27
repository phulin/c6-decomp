#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotAppealEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Map::EventStream {

using PlotAppealEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>;

} // namespace GameCore::Cache::Map::EventStream
