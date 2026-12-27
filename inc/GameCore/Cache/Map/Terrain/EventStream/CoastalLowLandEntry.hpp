#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Map/Terrain/EventStream/Command.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

class CoastalLowLandEntry {
public:
    GameCore::Cache::Map::Terrain::EventStream::Command m_eCommand;
    GameCore::Map::Terrain::CoastalLowland m_kCoastalLowland;
};

} // namespace GameCore::Cache::Map::Terrain::EventStream
