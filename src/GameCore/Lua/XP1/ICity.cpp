#include "GameCore/Lua/XP1/ICity.hpp"
#include "GameCore/Lua/ScriptMap.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ce9f60
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICity>();
}

// Linux XP2 RVA 0x2ce9fd0
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Lua::ICity::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "ChangeLoyalty", lChangeLoyalty);
}

// Linux XP2 RVA 0x2cea010
int32_t ICity::lChangeLoyalty(lua_State* L) {
    auto* city = GetInstance(L, 1);
    const int change = int(luaL_checkinteger(L, 2));
    auto& identity = city->EditCulturalIdentity();
    auto* context = ScriptMapBindings::Get(L).map.world.build.game.identities;
    if (!context) return luaL_error(L, "Missing cultural identity context.");
    identity.ChangeLoyalty(*context, int(unsigned(change) << 8));
    return 0;
}

// Linux XP2 RVA 0x2cea070
ICity::ICity() = default;

} // namespace GameCore::Lua::XP1
