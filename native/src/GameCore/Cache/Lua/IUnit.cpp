#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276ff50
const char * IUnit::GetTypeName() { return "CacheUnit"; }

// Linux XP2 RVA 0x27ace00
void IUnit::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
