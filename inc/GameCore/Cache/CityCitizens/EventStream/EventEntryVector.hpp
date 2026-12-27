#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::CityCitizens::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::CityCitizens::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>;

} // namespace GameCore::Cache::CityCitizens::EventStream
