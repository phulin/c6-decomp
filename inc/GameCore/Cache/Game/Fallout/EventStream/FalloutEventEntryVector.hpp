#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream { struct FalloutEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream {

using FalloutEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>;

} // namespace GameCore::Cache::Game::Fallout::EventStream
