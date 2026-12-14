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

// XP2 pending 0x2ceaba0
int32_t IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    /* XP2 assembly
    0x2ceaba0: mov    rsi,QWORD PTR [rip+0xe236f1]        # 3b0e298 <GameCore::Player::Culture::GetPolicyToUnlock(GameCore::BuildingTypes) const+0x10985e8>
    0x2ceaba7: xor    edx,edx
    0x2ceaba9: jmp    1ee6730 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Player::Culture::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x2ceaba0);
}

} // namespace GameCore::Lua::XP1
