#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Cache/Unit/GreatPerson.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6c0
const char * IUnitGreatPerson::GetTypeName() { return "CacheUnitGreatPerson"; }

// Linux XP2 RVA 0x27b0ab0
void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
