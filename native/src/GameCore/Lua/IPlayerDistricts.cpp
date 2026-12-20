#include "GameCore/Lua/IPlayerDistricts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6200
const char * IPlayerDistricts::GetTypeName() { return "CachePlayerDistricts"; }

// Linux XP2 RVA 0x2cd9810
void IPlayerDistricts::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
