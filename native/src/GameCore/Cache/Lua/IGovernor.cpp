#include "GameCore/Cache/Lua/IGovernor.hpp"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2796f90
void IGovernor::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27976e0
const char * IGovernor::GetTypeName() { return "CacheGovernor"; }

} // namespace GameCore::Cache::Lua
