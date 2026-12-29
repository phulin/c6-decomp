#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameReligion::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameReligion::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>;

} // namespace GameCore::Cache::GameReligion::EventStream
