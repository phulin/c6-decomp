#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Player::EventStream {

using PlayerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>;

} // namespace GameCore::Cache::Player::EventStream
