#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Map::EventStream {

using EventPlotEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>, 1408>;

} // namespace GameCore::Cache::Map::EventStream
