#include "GameCore/Cache/Lua/IPlayerReligion.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e950
const char * IPlayerReligion::GetTypeName() { return "CachePlayerReligion"; }

// Linux XP2 RVA 0x27a6730
void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
