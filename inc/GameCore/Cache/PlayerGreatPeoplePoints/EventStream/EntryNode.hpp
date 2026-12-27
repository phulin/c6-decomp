#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
