#pragma once

#include "Libraries.hpp"

#include "GameCore/DefinitionTypes/TypeHash.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Lua {

// XP2 declaration 0x2780610
uint GetTypeHashFromIndex(GameCore::DefinitionTypes::TypeHash eTypeHash, uint uiTypeIndex);

} // namespace GameCore::Cache::Lua
