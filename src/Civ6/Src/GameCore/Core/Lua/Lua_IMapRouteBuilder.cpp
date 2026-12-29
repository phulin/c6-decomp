#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapRouteBuilder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc510
void IMapRouteBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetRouteType, "SetRouteType");
    RegisterMethod(L, lSetRoutePillaged, "SetRoutePillaged");
    RegisterMethod(L, lCanHaveRoute, "CanHaveRoute");
}

// Linux XP2 RVA 0x2ccc620
int32 IMapRouteBuilder::lCanHaveRoute(lua_State * L) {
    const Map::Plot::Instance* plot;
    int next;
    if (Utility::GetPlotInstance(L, &plot, 1, 1, &next)) {
        const auto type = static_cast<RouteTypes>(luaL_checkinteger(L, next));
        lua_pushboolean(L, Context::Globals::GetMap()->GetRouteBuilder().CanHaveRoute(plot, type));
    } else {
        lua_pushboolean(L, false);
    }
    return 1;
}

// Linux XP2 RVA 0x2ccc500
Map::Route::Builder* IMapRouteBuilder::GetInstance(lua_State*, int) {
    return &Context::Globals::EditMap()->GetRouteBuilder();
}

// Linux XP2 RVA 0x2ccc560
int32 IMapRouteBuilder::lSetRouteType(lua_State* L) {
    const Map::Plot::Instance* plot;
    int next;
    if (Utility::GetPlotInstance(L, &plot, 1, 1, &next)) {
        const auto type = static_cast<RouteTypes>(luaL_checkinteger(L, next));
        auto& builder = Context::Globals::EditMap()->GetRouteBuilder();
        builder.SetRouteType(const_cast<Map::Plot::Instance*>(plot), type, PlayerTypes::NO_PLAYER);
    }
    return 0;
}

// Linux XP2 RVA 0x2ccc5c0
int32 IMapRouteBuilder::lSetRoutePillaged(lua_State* L) {
    const Map::Plot::Instance* plot;
    int next;
    if (Utility::GetPlotInstance(L, &plot, 1, 1, &next)) {
        const bool pillaged = lua_toboolean(L, next);
        auto& builder = Context::Globals::EditMap()->GetRouteBuilder();
        builder.SetRoutePillaged(const_cast<Map::Plot::Instance*>(plot), pillaged);
    }
    return 0;
}

} // namespace GameCore::Lua
