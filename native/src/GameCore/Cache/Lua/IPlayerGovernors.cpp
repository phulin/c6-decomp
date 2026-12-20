#include "GameCore/Cache/Lua/IPlayerGovernors.hpp"
#include "GameCore/Cache/Player/Governors.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a3a10
void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a4b50
const char * IPlayerGovernors::GetTypeName() { return "CachePlayerGovernors"; }

} // namespace GameCore::Cache::Lua
