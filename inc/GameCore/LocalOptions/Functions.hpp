#pragma once

#include "Libraries.hpp"

#include "GameCore/LocalOptions/MapType.hpp"
#include "uint.hpp"

namespace GameCore::LocalOptions {

// XP2 declaration 0x2a415d0
const GameCore::LocalOptions::MapType & GetLocalOptions(uint uiKey);
// XP2 declaration 0x2a415b0
const GameCore::LocalOptions::MapType & GetLocalOptions();

} // namespace GameCore::LocalOptions
