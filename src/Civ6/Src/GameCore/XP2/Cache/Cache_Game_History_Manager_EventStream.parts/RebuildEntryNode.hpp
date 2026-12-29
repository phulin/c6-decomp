#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class RebuildEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using RebuildEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream
