#include "GameCore/Lua/IMapRouteBuilder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IMapRouteBuilder.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc510
void IMapRouteBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetRouteType, "SetRouteType");
    RegisterMethod(L, lSetRoutePillaged, "SetRoutePillaged");
    RegisterMethod(L, lCanHaveRoute, "CanHaveRoute");
}

// Linux XP2 RVA 0x2ce9260
const char * IMapRouteBuilder::GetInstanceName() { return "RouteBuilder"; }

} // namespace GameCore::Lua
