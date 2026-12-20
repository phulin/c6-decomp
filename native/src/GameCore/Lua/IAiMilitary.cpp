#include "GameCore/Lua/IAiMilitary.hpp"
#include "GameCore/AI/Military.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2c9fba0
void IAiMilitary::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2c9fe20
const char * IAiMilitary::GetTypeName() { return "AiMilitary"; }

} // namespace GameCore::Lua
