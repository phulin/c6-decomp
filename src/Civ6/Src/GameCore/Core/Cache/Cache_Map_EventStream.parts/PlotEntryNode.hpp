#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Map::EventStream {

using PlotEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotEntry>;

} // namespace GameCore::Cache::Map::EventStream
