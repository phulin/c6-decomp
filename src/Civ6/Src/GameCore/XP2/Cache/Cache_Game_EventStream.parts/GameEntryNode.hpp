#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GameEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::EventStream {

using GameEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>;

} // namespace GameCore::Cache::Game::EventStream
