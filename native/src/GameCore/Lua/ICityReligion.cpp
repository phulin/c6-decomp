#include "GameCore/Lua/ICityReligion.hpp"
#include "GameCore/City/Religion.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca6320
void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca6330
const char * ICityReligion::GetTypeName() { return "CityReligion"; }

} // namespace GameCore::Lua
