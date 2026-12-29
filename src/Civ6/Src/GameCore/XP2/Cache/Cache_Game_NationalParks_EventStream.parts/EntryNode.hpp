#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameNationalParks::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>;

} // namespace GameCore::Cache::GameNationalParks::EventStream
