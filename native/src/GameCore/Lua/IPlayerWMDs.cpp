#include "GameCore/Lua/IPlayerWMDs.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6290
const char * IPlayerWMDs::GetTypeName() { return "PlayerWMDs"; }

// Linux XP2 RVA 0x2cdf500
void IPlayerWMDs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
