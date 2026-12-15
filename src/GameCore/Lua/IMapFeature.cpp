#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5c80
void IMapFeature::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetDirection", lGetDirection);
    GameCore::Lua::detail::setMethod(L, t, "GetPlots", lGetPlots);
}

// Linux XP2 RVA 0x2cc5d10
int32_t IMapFeature::lGetType(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetFeature().GetType());
    return 1;
}

// Linux XP2 RVA 0x2cc5d60
int32_t IMapFeature::lGetDirection(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetFeature().GetDirection());
    return 1;
}

// Linux XP2 RVA 0x2cc5db0
int32_t IMapFeature::lGetPlots(lua_State* L) {
    auto* view = GetInstance(L, 1);
    if (const auto* layout = view->GetFeature().GetLayout()) {
        lua_createtable(L, int(layout->GetPlots().size()), 0);
        int index = 1;
        for (auto plot : layout->GetPlots()) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
    } else {
        lua_createtable(L, 1, 0);
        lua_pushinteger(L, view->plot.GetIndex(view->GetMap()));
        lua_rawseti(L, -2, 1);
    }
    return 1;
}

// Linux XP2 RVA 0x2cc5ec0
void IMapFeature::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc5fc0
const char* IMapFeature::GetTypeName() { return "MapFeature"; }

} // namespace GameCore::Lua
