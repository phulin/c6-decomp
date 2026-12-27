#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerGovernors::EventStream
