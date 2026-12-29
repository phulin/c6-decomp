#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class PlotPropertiesEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Map::EventStream {

using PlotPropertiesEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::PlotPropertiesEntry>;

} // namespace GameCore::Cache::Map::EventStream
