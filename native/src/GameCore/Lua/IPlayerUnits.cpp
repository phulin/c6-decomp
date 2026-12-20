#include "GameCore/Lua/IPlayerUnits.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Player/Units.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6210
const char * IPlayerUnits::GetTypeName() { return "PlayerUnits"; }

// Linux XP2 RVA 0x2cde490
void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
