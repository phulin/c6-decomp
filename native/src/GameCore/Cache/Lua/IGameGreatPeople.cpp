#include "GameCore/Cache/Lua/IGameGreatPeople.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b1f0
const char * IGameGreatPeople::GetTypeName() { return "CacheGameGreatPeople"; }

// Linux XP2 RVA 0x278f040
void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
