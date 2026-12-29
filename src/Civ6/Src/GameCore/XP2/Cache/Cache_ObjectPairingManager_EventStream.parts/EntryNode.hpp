#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::ObjectPairing::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>;

} // namespace GameCore::Cache::ObjectPairing::EventStream
