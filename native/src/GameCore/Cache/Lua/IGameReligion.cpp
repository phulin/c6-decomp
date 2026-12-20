#include "GameCore/Cache/Lua/IGameReligion.hpp"
#include "GameCore/Cache/Game/Religion.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b250
const char * IGameReligion::GetTypeName() { return "CacheGameReligion"; }

// Linux XP2 RVA 0x2796150
void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
