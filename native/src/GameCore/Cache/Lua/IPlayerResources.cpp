#include "GameCore/Cache/Lua/IPlayerResources.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e920
const char * IPlayerResources::GetTypeName() { return "CachePlayerResources"; }

// Linux XP2 RVA 0x27a6e60
void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
