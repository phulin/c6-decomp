#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerWMDs::EventStream
