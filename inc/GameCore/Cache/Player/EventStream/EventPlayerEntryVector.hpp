#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Player::EventStream {

using EventPlayerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>;

} // namespace GameCore::Cache::Player::EventStream
