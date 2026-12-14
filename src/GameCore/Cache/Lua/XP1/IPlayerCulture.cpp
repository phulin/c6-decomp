#include "GameCore/Cache/Lua/XP1/IPlayerCulture.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f170
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCulture>();
}

// Linux XP2 RVA 0x280f1e0
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerCulture::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetPolicyToUnlock", lGetPolicyToUnlock);
}

// Linux XP2 RVA 0x280f220
IPlayerCulture::IPlayerCulture() = default;

// XP2 pending 0x280f240
int32_t IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    /* XP2 assembly
    0x280f240: mov    rsi,QWORD PTR [rip+0x1301bb9]        # 3b10e00 <GameCore::Cache::Player::Culture::GetPolicyToUnlock(GameCore::BuildingTypes) const+0x13461b0>
    0x280f247: xor    edx,edx
    0x280f249: jmp    1e15460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x280f240);
}

} // namespace GameCore::Cache::Lua::XP1
