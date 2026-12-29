#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::AiGrandStrategic::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>;

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
