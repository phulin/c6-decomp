#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>;

} // namespace GameCore::Cache::CityBuildQueue::EventStream
