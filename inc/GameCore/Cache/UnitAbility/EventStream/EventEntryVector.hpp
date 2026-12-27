#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::UnitAbility::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::UnitAbility::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::UnitAbility::EventStream
