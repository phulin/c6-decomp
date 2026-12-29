#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerWMDs::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerWMDs::EventStream
