#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerInitializationEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Player::EventStream {

using PlayerInitializationEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>;

} // namespace GameCore::Cache::Player::EventStream
