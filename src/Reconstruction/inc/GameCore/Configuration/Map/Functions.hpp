#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Map { class Instance; }

namespace GameCore::Configuration::Map {

// XP2 declaration 0x28eaa40
GameCore::Configuration::Map::Instance & EditInstance();
// XP2 declaration 0x28eaa30
const GameCore::Configuration::Map::Instance & GetInstance();

} // namespace GameCore::Configuration::Map
