#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerResources::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerResources::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerResources::EventStream
