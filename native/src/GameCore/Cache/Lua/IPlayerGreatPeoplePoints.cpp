#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9a0
const char * IPlayerGreatPeoplePoints::GetTypeName() { return "CachePlayerGreatPeoplePoints"; }

// Linux XP2 RVA 0x27a4c30
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
