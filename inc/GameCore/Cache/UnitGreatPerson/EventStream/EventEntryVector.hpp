#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::UnitGreatPerson::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>;

} // namespace GameCore::Cache::UnitGreatPerson::EventStream
