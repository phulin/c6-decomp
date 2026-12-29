#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerManagerEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Player::EventStream {

using PlayerManagerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>;

} // namespace GameCore::Cache::Player::EventStream
