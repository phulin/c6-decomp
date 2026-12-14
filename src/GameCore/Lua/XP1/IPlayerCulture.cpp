#include "GameCore/Lua/XP1/IPlayerCulture.hpp"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceaad0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        auto initializer = std::make_shared<IPlayerCulture>();
        ms_pkInitializer = {initializer, static_cast<GameCore::Lua::IPlayerCulture*>(initializer.get())};
    }
}

// Linux XP2 RVA 0x2ceab40
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerCulture::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetPolicyToUnlock", lGetPolicyToUnlock);
}

// Linux XP2 RVA 0x2ceab80
IPlayerCulture::IPlayerCulture() = default;

// Linux XP2 RVA 0x2ceaba0
int32_t IPlayerCulture::lGetPolicyToUnlock(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int building = int(Args::toValue<BuildingTypes>(L, 2));
    Args::pushValue(L, PolicyToUnlock(L, culture, building));
    return 1;
}

} // namespace GameCore::Lua::XP1
