#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameEras::EventStream { struct Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameEras::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>;

} // namespace GameCore::Cache::GameEras::EventStream
