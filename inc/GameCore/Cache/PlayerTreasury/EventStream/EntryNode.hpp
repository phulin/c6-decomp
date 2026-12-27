#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTreasury::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerTreasury::EventStream
