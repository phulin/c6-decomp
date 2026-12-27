#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class InstanceEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Emergency::EventStream {

using InstanceEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>;

} // namespace GameCore::Cache::Emergency::EventStream
