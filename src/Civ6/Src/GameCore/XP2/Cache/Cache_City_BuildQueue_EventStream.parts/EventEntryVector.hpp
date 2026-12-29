#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::CityBuildQueue::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildQueue::EventStream::Entry>, 14336>;

} // namespace GameCore::Cache::CityBuildQueue::EventStream
