#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class InstanceEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Emergency::EventStream {

using EventInstanceEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>;

} // namespace GameCore::Cache::Emergency::EventStream
