#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream
