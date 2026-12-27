#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream { class CoastalLowLandEntry; }

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

using CoastalLowLandEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Map::Terrain::EventStream::CoastalLowLandEntry>;

} // namespace GameCore::Cache::Map::Terrain::EventStream
