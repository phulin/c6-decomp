#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerCulture::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerCulture::EventStream
