#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerStats::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerStats::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerStats::EventStream
