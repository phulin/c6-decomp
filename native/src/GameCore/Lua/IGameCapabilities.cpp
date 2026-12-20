#include "GameCore/Lua/IGameCapabilities.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9ad0
const char * IGameCapabilities::GetInstanceName() { return "GameCapabilities"; }

// Linux XP2 RVA 0x2d3e7f0
void IGameCapabilities::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lHasCapability, "HasCapability");
}

} // namespace GameCore::Lua
