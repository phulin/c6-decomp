#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_LocalOptions.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::LocalOptions {

// XP2 declaration 0x2a415d0
const GameCore::LocalOptions::MapType & GetLocalOptions(uint uiKey);
// XP2 declaration 0x2a415b0
const GameCore::LocalOptions::MapType & GetLocalOptions();

} // namespace GameCore::LocalOptions
