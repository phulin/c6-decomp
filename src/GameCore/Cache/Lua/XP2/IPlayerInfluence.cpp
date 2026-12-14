#include "GameCore/Cache/Lua/XP2/IPlayerInfluence.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x28139f0
void IPlayerInfluence::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerInfluence>();
}

// Linux XP2 RVA 0x2813a60
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerInfluence::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "IsSuzerainUniqueBonusDisabled", lIsSuzerainUniqueBonusDisabled);
}

// Linux XP2 RVA 0x2813aa0
IPlayerInfluence::IPlayerInfluence() = default;

// XP2 pending 0x2813ac0
int32_t IPlayerInfluence::lIsSuzerainUniqueBonusDisabled(lua_State * L) {
    /* XP2 assembly
    0x2813ac0: mov    rsi,QWORD PTR [rip+0x1306119]        # 3b19be0 <GameCore::Cache::Player::Influence::IsSuzerainUniqueBonusDisabled() const+0x133b2f0>
    0x2813ac7: xor    edx,edx
    0x2813ac9: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2813ac0);
}

} // namespace GameCore::Cache::Lua::XP2
