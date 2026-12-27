#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class VisibilityEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Map::EventStream {

using EventVisibilityEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>, 640>;

} // namespace GameCore::Cache::Map::EventStream
