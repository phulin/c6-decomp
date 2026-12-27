#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerInitializationEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Player::EventStream {

using EventPlayerInitializationEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>;

} // namespace GameCore::Cache::Player::EventStream
