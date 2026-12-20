#include "GameCore/Cache/Lua/IPlayerTechs.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e910
const char * IPlayerTechs::GetTypeName() { return "CachePlayerTechs"; }

// Linux XP2 RVA 0x27a8250
void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
