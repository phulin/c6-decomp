#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>;

} // namespace GameCore::Cache::PlayerGovernors::EventStream
