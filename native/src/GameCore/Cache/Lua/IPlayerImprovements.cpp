#include "GameCore/Cache/Lua/IPlayerImprovements.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9e0
const char * IPlayerImprovements::GetTypeName() { return "CachePlayerImprovements"; }

// Linux XP2 RVA 0x27a4ee0
void IPlayerImprovements::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
