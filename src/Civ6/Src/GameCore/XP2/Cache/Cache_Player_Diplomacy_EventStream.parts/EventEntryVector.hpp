#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>;

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
