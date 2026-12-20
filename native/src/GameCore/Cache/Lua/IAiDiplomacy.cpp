#include "GameCore/Cache/Lua/IAiDiplomacy.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276e040
void IAiDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276e7d0
const char * IAiDiplomacy::GetTypeName() { return "CacheAiDiplomacy"; }

} // namespace GameCore::Cache::Lua
