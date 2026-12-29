#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameGreatPeople::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>;

} // namespace GameCore::Cache::GameGreatPeople::EventStream
