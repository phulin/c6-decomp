#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Unit::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>;

} // namespace GameCore::Cache::Unit::EventStream
