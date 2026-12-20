#include "GameCore/Lua/IPlayerResources.hpp"
#include "GameCore/Player/Resources.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62a0
const char * IPlayerResources::GetTypeName() { return "PlayerResources"; }

// Linux XP2 RVA 0x2cdc350
void IPlayerResources::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
