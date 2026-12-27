#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream
