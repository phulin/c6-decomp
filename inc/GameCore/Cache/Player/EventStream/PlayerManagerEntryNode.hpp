#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerManagerEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Player::EventStream {

using PlayerManagerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>;

} // namespace GameCore::Cache::Player::EventStream
