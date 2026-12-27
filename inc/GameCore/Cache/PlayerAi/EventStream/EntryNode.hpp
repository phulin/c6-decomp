#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerAi::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerAi::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerAi::EventStream
