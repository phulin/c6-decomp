#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::PlayerImprovements::EventStream
