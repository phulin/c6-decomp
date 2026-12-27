#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GamePauseEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::EventStream {

using GamePauseEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>;

} // namespace GameCore::Cache::Game::EventStream
