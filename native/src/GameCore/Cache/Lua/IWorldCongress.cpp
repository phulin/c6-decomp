#include "GameCore/Cache/Lua/IWorldCongress.hpp"
#include "GameCore/Cache/Congress/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ba6a0
void IWorldCongress::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27ba9d0
const char * IWorldCongress::GetTypeName() { return "CacheCongressManager"; }

} // namespace GameCore::Cache::Lua
