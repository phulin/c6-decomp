#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class InstanceEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Emergency::EventStream {

using EventInstanceEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>;

} // namespace GameCore::Cache::Emergency::EventStream
