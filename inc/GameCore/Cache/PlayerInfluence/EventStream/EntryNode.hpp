#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerInfluence::EventStream
