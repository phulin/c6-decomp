#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>;

} // namespace GameCore::Cache::GameNationalParks::EventStream
