#include "GameCore/Cache/Lua/IGameTechs.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b350
const char * IGameTechs::GetTypeName() { return "CacheGameTechs"; }

// Linux XP2 RVA 0x2796af0
void IGameTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
