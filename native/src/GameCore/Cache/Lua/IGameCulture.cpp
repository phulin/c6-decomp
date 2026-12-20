#include "GameCore/Cache/Lua/IGameCulture.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b360
const char * IGameCulture::GetTypeName() { return "CacheGameCulture"; }

// Linux XP2 RVA 0x278b500
void IGameCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
