#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class ManagerEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Emergency::EventStream {

using ManagerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>;

} // namespace GameCore::Cache::Emergency::EventStream
