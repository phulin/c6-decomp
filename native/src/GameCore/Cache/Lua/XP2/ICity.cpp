#include "GameCore/Cache/Lua/XP2/ICity.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280f6d0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<ICity>();
}

// Linux XP2 RVA 0x280f740
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::ICity::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetPower, 0, "lGetPower", 0);
    lua_setfield(L, t, "GetPower");
    hks_pushnamedcclosure(L, lGetPowerAdvice, 0, "lGetPowerAdvice", 0);
    lua_setfield(L, t, "GetPowerAdvice");
}

} // namespace GameCore::Cache::Lua::XP2
