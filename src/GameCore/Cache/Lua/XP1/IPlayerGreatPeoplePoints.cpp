#include "GameCore/Cache/Lua/XP1/IPlayerGreatPeoplePoints.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f580
void IPlayerGreatPeoplePoints::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerGreatPeoplePoints>();
}

// Linux XP2 RVA 0x280f5f0
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerGreatPeoplePoints::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "IsNoPatronageWith", lIsNoPatronageWith);
}

// Linux XP2 RVA 0x280f630
IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints() = default;

// XP2 pending 0x280f650
int32_t IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State * L) {
    /* XP2 assembly
    0x280f650: mov    rsi,QWORD PTR [rip+0x1302971]        # 3b11fc8 <GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes) const+0x1337048>
    0x280f657: xor    edx,edx
    0x280f659: jmp    1edc3f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x280f650);
}

} // namespace GameCore::Cache::Lua::XP1
