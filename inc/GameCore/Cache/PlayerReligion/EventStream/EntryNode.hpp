#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerReligion::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerReligion::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerReligion::EventStream
