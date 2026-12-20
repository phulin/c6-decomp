#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa470
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27aa910
const char * IPlayerVisibility::GetTypeName() { return "CachePlayerVisibility"; }

} // namespace GameCore::Cache::Lua
