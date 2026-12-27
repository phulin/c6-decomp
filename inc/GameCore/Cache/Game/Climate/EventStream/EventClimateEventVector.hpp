#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Climate::EventStream { class ClimateEventEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

using EventClimateEventVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>;

} // namespace GameCore::Cache::Game::Climate::EventStream
