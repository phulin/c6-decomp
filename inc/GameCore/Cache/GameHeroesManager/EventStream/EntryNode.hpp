#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream { struct Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>;

} // namespace GameCore::Cache::GameHeroesManager::EventStream
