#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class InstanceEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Emergency::EventStream {

using InstanceEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>;

} // namespace GameCore::Cache::Emergency::EventStream
