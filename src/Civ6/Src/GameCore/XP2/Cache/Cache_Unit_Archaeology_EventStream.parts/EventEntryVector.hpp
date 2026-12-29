#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::UnitArchaeology::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitArchaeology::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::UnitArchaeology::EventStream
