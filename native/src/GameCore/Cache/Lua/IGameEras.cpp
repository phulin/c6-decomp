#include "GameCore/Cache/Lua/IGameEras.hpp"
#include "GameCore/Cache/Game/Eras.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278dae0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278eb80
const char * IGameEras::GetTypeName() { return "CacheGameEras"; }

} // namespace GameCore::Cache::Lua
