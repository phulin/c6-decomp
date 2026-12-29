#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerInitializationEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Player::EventStream {

using EventPlayerInitializationEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>;

} // namespace GameCore::Cache::Player::EventStream
