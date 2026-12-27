#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GamePauseEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Game::EventStream {

using GamePauseEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>;

} // namespace GameCore::Cache::Game::EventStream
