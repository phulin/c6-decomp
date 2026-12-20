#include "GameCore/Lua/ICityGrowth.hpp"
#include "GameCore/City/Growth.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5500
void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca5510
const char * ICityGrowth::GetTypeName() { return "CityGrowth"; }

} // namespace GameCore::Lua
