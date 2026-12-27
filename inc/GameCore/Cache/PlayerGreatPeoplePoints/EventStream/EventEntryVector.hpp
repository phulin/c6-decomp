#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>;

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
