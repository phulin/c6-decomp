#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream { struct ReactorEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream {

using ReactorEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>;

} // namespace GameCore::Cache::Game::Fallout::EventStream
