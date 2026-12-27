#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class RebuildEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using RebuildEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream
