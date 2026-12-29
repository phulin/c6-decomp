#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
