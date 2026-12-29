#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream { struct FalloutEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::Fallout::EventStream {

using FalloutEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>;

} // namespace GameCore::Cache::Game::Fallout::EventStream
