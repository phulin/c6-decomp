#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Map/Feature/Instance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5ec0
void IMapFeature::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc5fc0
const char * IMapFeature::GetTypeName() { return "MapFeature"; }

// Linux XP2 RVA 0x2cc5c80
void IMapFeature::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetDirection, 0, "lGetDirection", 0);
    lua_setfield(L, t, "GetDirection");
    hks_pushnamedcclosure(L, lGetPlots, 0, "lGetPlots", 0);
    lua_setfield(L, t, "GetPlots");
}

// Linux XP2 RVA 0x2cc5d10
int32 IMapFeature::lGetType(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetFeature().GetType()));
    return 1;
}

// Linux XP2 RVA 0x2cc5d60
int32 IMapFeature::lGetDirection(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetFeature().GetDirection()));
    return 1;
}

// Linux XP2 RVA 0x2cc5db0
int32 IMapFeature::lGetPlots(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    if (const auto* layout = view->GetFeature().GetLayout()) {
        lua_createtable(L, int(layout->GetPlots().size()), 0);
        int index = 1;
        for (auto plot : layout->GetPlots()) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
    } else {
        lua_createtable(L, 1, 0);
        lua_pushinteger(L, view->GetIndex());
        lua_rawseti(L, -2, 1);
    }
    return 1;
}

} // namespace GameCore::Lua
