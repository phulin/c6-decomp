#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::PlayerTechs::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::PlayerTechs::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerTechs::EventStream
