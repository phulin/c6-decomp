#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream { struct Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>;

} // namespace GameCore::Cache::GameHeroesManager::EventStream
