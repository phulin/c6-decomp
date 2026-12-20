#include "GameCore/Lua/ICityBuildQueue.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca30a0
const char * ICityBuildQueue::GetTypeName() { return "CityBuildQueue"; }

// Linux XP2 RVA 0x2ca3c00
void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
