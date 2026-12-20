#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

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

} // namespace GameCore::Lua
