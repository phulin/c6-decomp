#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerTrade::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerTrade::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerTrade::EventStream
