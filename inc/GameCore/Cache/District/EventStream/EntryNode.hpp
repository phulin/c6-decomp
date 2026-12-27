#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::District::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::District::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>;

} // namespace GameCore::Cache::District::EventStream
