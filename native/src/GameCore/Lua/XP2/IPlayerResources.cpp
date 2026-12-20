#include "GameCore/Lua/XP2/IPlayerResources.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb9f0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerResources>();
}

// Linux XP2 RVA 0x2ceba60
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerResources::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeResourceAmount, 0, "lChangeResourceAmount", 0);
    lua_setfield(L, t, "ChangeResourceAmount");
}

} // namespace GameCore::Lua::XP2
