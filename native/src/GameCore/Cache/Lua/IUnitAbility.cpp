#include "GameCore/Cache/Lua/IUnitAbility.hpp"
#include "GameCore/Cache/Unit/Ability.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af6b0
const char * IUnitAbility::GetTypeName() { return "CacheUnitAbility"; }

// Linux XP2 RVA 0x27af7b0
void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
