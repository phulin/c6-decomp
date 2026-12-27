#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class MomentEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using MomentEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream
