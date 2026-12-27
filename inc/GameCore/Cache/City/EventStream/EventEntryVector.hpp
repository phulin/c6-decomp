#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::City::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>;

} // namespace GameCore::Cache::City::EventStream
