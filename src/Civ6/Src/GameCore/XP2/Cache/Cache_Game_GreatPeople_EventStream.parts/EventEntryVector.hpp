#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameGreatPeople::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>;

} // namespace GameCore::Cache::GameGreatPeople::EventStream
