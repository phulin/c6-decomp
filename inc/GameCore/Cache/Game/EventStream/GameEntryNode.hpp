#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GameEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Game::EventStream {

using GameEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>;

} // namespace GameCore::Cache::Game::EventStream
