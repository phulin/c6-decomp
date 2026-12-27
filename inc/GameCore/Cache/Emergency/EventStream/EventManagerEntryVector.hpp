#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class ManagerEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Emergency::EventStream {

using EventManagerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>;

} // namespace GameCore::Cache::Emergency::EventStream
