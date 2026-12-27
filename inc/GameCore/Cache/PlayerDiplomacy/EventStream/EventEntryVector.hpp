#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>;

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
