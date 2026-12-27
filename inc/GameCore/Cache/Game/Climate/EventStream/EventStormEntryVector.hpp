#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Climate::EventStream { class StormEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

using EventStormEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>;

} // namespace GameCore::Cache::Game::Climate::EventStream
