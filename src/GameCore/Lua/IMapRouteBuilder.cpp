#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/RouteTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Map/Instance.hpp"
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



} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc620
int32 IMapRouteBuilder::lCanHaveRoute(lua_State * L) {
    GameCore::Map::Plot::Instance const * instance;
    int intValue;
    lua_pushboolean(L, GameCore::Lua::Utility::GetPlotInstance(L, &instance, 1, 1, &intValue) && GameCore::Context::Globals::GetMap()->GetRouteBuilder().CanHaveRoute(instance, static_cast<GameCore::RouteTypes>(luaL_checkinteger(L, intValue))));
    return 1;
}

} // namespace GameCore::Lua
