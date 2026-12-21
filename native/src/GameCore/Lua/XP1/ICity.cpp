#include "GameCore/Lua/XP1/ICity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "FixedPointT.inl"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ce9f60
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<ICity>();
}

// Linux XP2 RVA 0x2ce9fd0
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Lua::ICity::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeLoyalty, 0, "lChangeLoyalty", 0);
    lua_setfield(L, t, "ChangeLoyalty");
}

// Linux XP2 RVA 0x2cea010
int32 ICity::lChangeLoyalty(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const int change = int(luaL_checkinteger(L, 2));
    auto& identity = city->EditCulturalIdentity();
    identity.ChangeLoyalty(FixedPoint(change));
    return 0;
}

} // namespace GameCore::Lua::XP1
