#include "GameCore/Cache/Lua/IInfluenceMap.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797760
void IInfluenceMap::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2797920
const char * IInfluenceMap::GetTypeName() { return "CacheInfluenceMap"; }

} // namespace GameCore::Cache::Lua
