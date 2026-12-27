#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameVictory::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameVictory::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>;

} // namespace GameCore::Cache::GameVictory::EventStream
