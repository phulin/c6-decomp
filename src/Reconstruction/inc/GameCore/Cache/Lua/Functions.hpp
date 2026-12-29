#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Lua {

// XP2 declaration 0x2780610
uint GetTypeHashFromIndex(GameCore::DefinitionTypes::TypeHash eTypeHash, uint uiTypeIndex);

} // namespace GameCore::Cache::Lua
