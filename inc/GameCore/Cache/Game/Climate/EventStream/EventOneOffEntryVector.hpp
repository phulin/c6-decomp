#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Climate::EventStream { class OneOffEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

using EventOneOffEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>;

} // namespace GameCore::Cache::Game::Climate::EventStream
