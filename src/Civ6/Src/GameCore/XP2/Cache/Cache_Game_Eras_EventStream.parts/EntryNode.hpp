#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameEras::EventStream { struct Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameEras::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>;

} // namespace GameCore::Cache::GameEras::EventStream
