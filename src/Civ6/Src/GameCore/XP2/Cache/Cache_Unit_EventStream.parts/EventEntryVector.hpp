#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Unit::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992>;

} // namespace GameCore::Cache::Unit::EventStream
