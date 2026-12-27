#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
