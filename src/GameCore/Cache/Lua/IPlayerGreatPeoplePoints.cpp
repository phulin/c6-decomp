#include "GameCore/Cache/Lua/IPlayerGreatPeoplePoints.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a4bc0
void IPlayerGreatPeoplePoints::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerGreatPeoplePoints>();
}

// Linux XP2 RVA 0x27a4c40
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetPointsTotal", lGetPointsTotal);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsPerTurn", lGetPointsPerTurn);
}

// Linux XP2 RVA 0x27a4cb0
IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints() = default;

// XP2 pending 0x27a4cd0
int32_t IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    /* XP2 assembly
    0x27a4cd0: mov    rsi,QWORD PTR [rip+0x136e791]        # 3b13468 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const+0x1338528>
    0x27a4cd7: xor    edx,edx
    0x27a4cd9: jmp    1e46de0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    xp2::unimplemented(0x27a4cd0);
}

// XP2 pending 0x27a4ce0
int32_t IPlayerGreatPeoplePoints::lGetPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x27a4ce0: mov    rsi,QWORD PTR [rip+0x13612f9]        # 3b05fe0 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes) const+0x132b080>
    0x27a4ce7: xor    edx,edx
    0x27a4ce9: jmp    1e46de0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    xp2::unimplemented(0x27a4ce0);
}

// Linux XP2 RVA 0x279e9a0
const char* IPlayerGreatPeoplePoints::GetTypeName() { return "CachePlayerGreatPeoplePoints"; }

// Linux XP2 RVA 0x27a4c30
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
