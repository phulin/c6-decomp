#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Climate::EventStream { class ClimateEventEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::Climate::EventStream {

using EventClimateEventVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>;

} // namespace GameCore::Cache::Game::Climate::EventStream
