#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream { class VisibilityEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Map::EventStream {

using VisibilityEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::EventStream::VisibilityEntry>;

} // namespace GameCore::Cache::Map::EventStream
