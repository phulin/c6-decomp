#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>;

} // namespace GameCore::Cache::ObjectPairing::EventStream
