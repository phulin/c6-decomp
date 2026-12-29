#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class MomentEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using MomentEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream
