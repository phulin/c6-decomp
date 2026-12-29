#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameNationalParks::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::GameNationalParks::EventStream
