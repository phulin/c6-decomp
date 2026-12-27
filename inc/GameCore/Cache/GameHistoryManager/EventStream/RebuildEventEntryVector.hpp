#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class RebuildEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using RebuildEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream
