#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerManagerEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Player::EventStream {

using EventPlayerManagerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>;

} // namespace GameCore::Cache::Player::EventStream
