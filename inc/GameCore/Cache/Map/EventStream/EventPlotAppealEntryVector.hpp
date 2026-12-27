#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotAppealEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Map::EventStream {

using EventPlotAppealEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotAppealEntry>, 512>;

} // namespace GameCore::Cache::Map::EventStream
