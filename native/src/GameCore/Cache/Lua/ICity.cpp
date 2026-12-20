#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2770fc0
const char * ICity::GetTypeName() { return "CacheCity"; }

// Linux XP2 RVA 0x2771040
void ICity::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
