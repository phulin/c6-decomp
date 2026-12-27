#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream { class Entry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>;

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
