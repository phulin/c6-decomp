#include "GameCore/Cache/Lua/IPlayerUnits.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9c0
const char * IPlayerUnits::GetTypeName() { return "CachePlayerUnits"; }

// Linux XP2 RVA 0x27a9950
void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
