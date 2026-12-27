#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Climate::EventStream { class CarbonSequesteredEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

using EventCarbonSequesteredEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>;

} // namespace GameCore::Cache::Game::Climate::EventStream
