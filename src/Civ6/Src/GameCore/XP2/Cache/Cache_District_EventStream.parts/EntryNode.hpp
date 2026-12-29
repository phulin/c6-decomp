#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::District::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>;

} // namespace GameCore::Cache::District::EventStream
