#include "GameCore/Lua/ICityBuildings.hpp"
#include "GameCore/City/Buildings.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3080
const char * ICityBuildings::GetTypeName() { return "CityBuildings"; }

// Linux XP2 RVA 0x2ca40e0
void ICityBuildings::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
