#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GameEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::EventStream {

using GameEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>;

} // namespace GameCore::Cache::Game::EventStream
