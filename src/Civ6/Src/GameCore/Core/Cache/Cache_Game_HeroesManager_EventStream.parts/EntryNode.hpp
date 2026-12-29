#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream { struct Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>;

} // namespace GameCore::Cache::GameHeroesManager::EventStream
