#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::UnitGreatPerson::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>;

} // namespace GameCore::Cache::UnitGreatPerson::EventStream
