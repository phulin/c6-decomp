#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>;

} // namespace GameCore::Cache::GameGreatPeople::EventStream
