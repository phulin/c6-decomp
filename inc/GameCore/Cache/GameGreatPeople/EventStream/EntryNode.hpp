#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>;

} // namespace GameCore::Cache::GameGreatPeople::EventStream
