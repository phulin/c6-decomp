#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277abd0
const char * IDistrict::GetTypeName() { return "CacheDistrict"; }

// Linux XP2 RVA 0x2781610
void IDistrict::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
