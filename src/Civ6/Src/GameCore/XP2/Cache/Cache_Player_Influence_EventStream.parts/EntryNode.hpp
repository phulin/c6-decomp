#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerInfluence::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerInfluence::EventStream
