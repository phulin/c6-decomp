#include "GameCore/Cache/Lua/IPlayerCulture.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e930
const char * IPlayerCulture::GetTypeName() { return "CachePlayerCulture"; }

// Linux XP2 RVA 0x279f3e0
void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
