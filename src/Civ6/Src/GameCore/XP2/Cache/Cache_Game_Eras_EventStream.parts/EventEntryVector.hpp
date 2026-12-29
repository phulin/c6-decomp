#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameEras::EventStream { struct Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameEras::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>;

} // namespace GameCore::Cache::GameEras::EventStream
