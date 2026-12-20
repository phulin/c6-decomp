#include "GameCore/Cache/Lua/IBarbarians.hpp"
#include "GameCore/Cache/Barbarian/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276f050
void IBarbarians::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276ff30
const char * IBarbarians::GetTypeName() { return "CacheBarbarians"; }

} // namespace GameCore::Cache::Lua
