#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameReligion::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameReligion::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>;

} // namespace GameCore::Cache::GameReligion::EventStream
