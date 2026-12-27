#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>;

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
