#include "GameCore/Cache/Lua/IUnitTrade.hpp"
#include "GameCore/Cache/Unit/Trade.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6d0
const char * IUnitTrade::GetTypeName() { return "CacheUnitTrade"; }

// Linux XP2 RVA 0x27b4970
void IUnitTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
