#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerTechs::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::PlayerTechs::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>;

} // namespace GameCore::Cache::PlayerTechs::EventStream
