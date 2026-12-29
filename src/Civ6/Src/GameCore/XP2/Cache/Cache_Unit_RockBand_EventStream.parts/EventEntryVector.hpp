#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::UnitRockBand::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitRockBand::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>;

} // namespace GameCore::Cache::UnitRockBand::EventStream
