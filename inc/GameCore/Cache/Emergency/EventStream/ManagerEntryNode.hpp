#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class ManagerEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Emergency::EventStream {

using ManagerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>;

} // namespace GameCore::Cache::Emergency::EventStream
