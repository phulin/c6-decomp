#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>;

} // namespace GameCore::Cache::ObjectPairing::EventStream
