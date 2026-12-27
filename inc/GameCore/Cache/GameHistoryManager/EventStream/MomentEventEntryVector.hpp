#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class MomentEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using MomentEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream
