#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Climate::EventStream { class ResourceConsumedEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

using EventResourceConsumedEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>;

} // namespace GameCore::Cache::Game::Climate::EventStream
