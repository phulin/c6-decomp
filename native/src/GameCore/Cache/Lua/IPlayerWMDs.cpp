#include "GameCore/Cache/Lua/IPlayerWMDs.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9d0
const char * IPlayerWMDs::GetTypeName() { return "CachePlayerWMDs"; }

// Linux XP2 RVA 0x27aabf0
void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
