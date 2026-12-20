#include "GameCore/Lua/IPlayerGovernors.hpp"
#include "GameCore/Player/Governors.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9e00
void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cda050
const char * IPlayerGovernors::GetTypeName() { return "PlayerGovernors"; }

} // namespace GameCore::Lua
