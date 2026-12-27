#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Unit::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Unit::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>;

} // namespace GameCore::Cache::Unit::EventStream
