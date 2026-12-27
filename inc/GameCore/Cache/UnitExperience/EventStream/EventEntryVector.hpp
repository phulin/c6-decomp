#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::UnitExperience::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::UnitExperience::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>;

} // namespace GameCore::Cache::UnitExperience::EventStream
