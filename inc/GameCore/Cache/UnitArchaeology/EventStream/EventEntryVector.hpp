#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::UnitArchaeology::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::UnitArchaeology::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::UnitArchaeology::EventStream
