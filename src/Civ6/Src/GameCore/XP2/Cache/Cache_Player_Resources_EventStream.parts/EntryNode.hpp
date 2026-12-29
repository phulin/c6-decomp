#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerResources::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerResources::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerResources::EventStream
