#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class ManagerEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Emergency::EventStream {

using EventManagerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>;

} // namespace GameCore::Cache::Emergency::EventStream
