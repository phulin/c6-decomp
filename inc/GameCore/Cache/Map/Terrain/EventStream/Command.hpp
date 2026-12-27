#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

enum class Command : int { ADD = 0, REMOVE = 1, UPDATE = 2, };

} // namespace GameCore::Cache::Map::Terrain::EventStream
