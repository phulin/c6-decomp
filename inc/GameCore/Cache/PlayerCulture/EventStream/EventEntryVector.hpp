#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>, 5888>;

} // namespace GameCore::Cache::PlayerCulture::EventStream
