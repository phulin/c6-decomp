#include "GameCore/Lua/IMapRoutes.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc6e0
void IMapRoutes::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPortalCount, "GetPortalCount");
    RegisterMethod(L, lGetIndexedPortal, "GetIndexedPortal");
}

// Linux XP2 RVA 0x2ce9ed0
const char * IMapRoutes::GetInstanceName() { return "MapRoutes"; }

} // namespace GameCore::Lua
