#include "GameCore/Lua/ICityDistricts.hpp"
#include "GameCore/City/Districts.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca30b0
const char * ICityDistricts::GetTypeName() { return "CityDistricts"; }

// Linux XP2 RVA 0x2ca4c90
void ICityDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
