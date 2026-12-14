#pragma once

#include "XP2/Types.hpp"

namespace GameCore::LocalOptions {

// XP2 declaration 0x2a415b0
const GameCore::LocalOptions::MapType & GetLocalOptions();
// XP2 declaration 0x2a415d0
const GameCore::LocalOptions::MapType & GetLocalOptions(unsigned int uiKey);
} // namespace GameCore::LocalOptions
