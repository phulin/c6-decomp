#include "GameCore/Cache/Lua/ICityBuildQueue.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e30
const char * ICityBuildQueue::GetTypeName() { return "CacheCityBuildQueue"; }

// Linux XP2 RVA 0x2773f20
void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
