#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerImprovements::EventStream
