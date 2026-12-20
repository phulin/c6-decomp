#include "GameCore/Cache/Lua/IPlayerTrade.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e960
const char * IPlayerTrade::GetTypeName() { return "CachePlayerTrade"; }

// Linux XP2 RVA 0x27a8fd0
void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
