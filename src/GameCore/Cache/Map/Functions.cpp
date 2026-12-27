#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "au/GameCore/Cache/Map/Functions.cpp.h"

namespace GameCore::Cache::Map {



// Linux XP2 RVA 0x27c3b10
GameCore::Cache::Map::Instance & EditInstance() { return GameCore::Cache::Context::EditMap(); }

} // namespace GameCore::Cache::Map
