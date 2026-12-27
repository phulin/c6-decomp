#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotPropertiesEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Map::EventStream {

using EventPlotPropertiesEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>, 768>;

} // namespace GameCore::Cache::Map::EventStream
