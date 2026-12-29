#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameVictory::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameVictory::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>;

} // namespace GameCore::Cache::GameVictory::EventStream
