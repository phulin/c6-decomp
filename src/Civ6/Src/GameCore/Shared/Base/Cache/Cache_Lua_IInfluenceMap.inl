#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {
inline const char * IInfluenceMap::GetTypeName() { return "CacheInfluenceMap"; }
}
