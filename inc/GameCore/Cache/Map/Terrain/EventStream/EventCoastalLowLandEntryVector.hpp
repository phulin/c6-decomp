#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream { class CoastalLowLandEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

using EventCoastalLowLandEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>, 896>;

} // namespace GameCore::Cache::Map::Terrain::EventStream
