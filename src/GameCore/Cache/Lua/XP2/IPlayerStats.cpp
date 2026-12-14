#include "GameCore/Cache/Lua/XP2/IPlayerStats.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813fe0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerStats>();
}

// Linux XP2 RVA 0x2814050
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerStats::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticVictoryPoints", lGetDiplomaticVictoryPoints);
    GameCore::Lua::detail::setMethod(L, t, "GetDiplomaticVictoryPointsTooltip", lGetDiplomaticVictoryPointsTooltip);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceVictoryPoints", lGetScienceVictoryPoints);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceVictoryPointsPerTurn", lGetScienceVictoryPointsPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceVictoryPointsTotalNeeded", lGetScienceVictoryPointsTotalNeeded);
    GameCore::Lua::detail::setMethod(L, t, "GetHasRevivedPlayer", lGetHasRevivedPlayer);
}

// XP2 pending 0x2814170
int32_t IPlayerStats::lGetDiplomaticVictoryPoints(lua_State * L) {
    /* XP2 assembly
    0x2814170: push   r14
    0x2814172: push   rbx
    0x2814173: push   rax
    0x2814174: mov    rbx,rdi
    0x2814177: mov    esi,0x1
    0x281417c: mov    edx,0x1
    0x2814181: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2814186: mov    rdi,rax
    0x2814189: call   1e616d0 <GameCore::Cache::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x281418e: mov    r14,rsp
    0x2814191: mov    rdi,r14
    0x2814194: mov    rsi,rax
    0x2814197: call   1e59960 <TrackedValue::Value() const@plt>
    0x281419c: mov    rdi,r14
    0x281419f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x28141a4: mov    rdi,rbx
    0x28141a7: mov    esi,eax
    0x28141a9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28141ae: mov    eax,0x1
    0x28141b3: add    rsp,0x8
    0x28141b7: pop    rbx
    0x28141b8: pop    r14
    0x28141ba: ret
    */
    xp2::unimplemented(0x2814170);
}

// XP2 pending 0x28141c0
int32_t IPlayerStats::lGetDiplomaticVictoryPointsTooltip(lua_State * L) {
    /* XP2 assembly
    0x28141c0: push   rbx
    0x28141c1: sub    rsp,0x20
    0x28141c5: mov    rbx,rdi
    0x28141c8: mov    esi,0x1
    0x28141cd: mov    edx,0x1
    0x28141d2: call   1e99120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x28141d7: xorps  xmm0,xmm0
    0x28141da: movaps XMMWORD PTR [rsp],xmm0
    0x28141de: mov    QWORD PTR [rsp+0x10],0x0
    0x28141e7: mov    rdi,rax
    0x28141ea: call   1e616d0 <GameCore::Cache::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x28141ef: mov    rdx,rsp
    0x28141f2: xor    esi,esi
    0x28141f4: mov    rdi,rax
    0x28141f7: call   1e890b0 <TrackedValue::GenerateToolTip(unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x28141fc: test   BYTE PTR [rsp],0x1
    0x2814200: je     2814209
    0x2814202: mov    rsi,QWORD PTR [rsp+0x10]
    0x2814207: jmp    281420e
    0x2814209: lea    rsi,[rsp+0x1]
    0x281420e: mov    rdi,rbx
    0x2814211: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2814216: mov    rdi,rsp
    0x2814219: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x281421e: mov    eax,0x1
    0x2814223: add    rsp,0x20
    0x2814227: pop    rbx
    0x2814228: ret
    0x2814229: mov    rbx,rax
    0x281422c: mov    rdi,rsp
    0x281422f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2814234: mov    rdi,rbx
    0x2814237: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28141c0);
}

// Linux XP2 RVA 0x2814240
IPlayerStats::IPlayerStats() = default;

// XP2 pending 0x2814260
int32_t IPlayerStats::lGetScienceVictoryPoints(lua_State * L) {
    /* XP2 assembly
    0x2814260: mov    rsi,QWORD PTR [rip+0x12fab89]        # 3b0edf0 <GameCore::Cache::Player::Stats::GetScienceVictoryPoints() const+0x1324670>
    0x2814267: xor    edx,edx
    0x2814269: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x2814260);
}

// XP2 pending 0x2814270
int32_t IPlayerStats::lGetScienceVictoryPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2814270: mov    rsi,QWORD PTR [rip+0x12ff429]        # 3b136a0 <GameCore::Cache::Player::Stats::GetScienceVictoryPointsPerTurn() const+0x1328ef0>
    0x2814277: xor    edx,edx
    0x2814279: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x2814270);
}

// XP2 pending 0x2814280
int32_t IPlayerStats::lGetScienceVictoryPointsTotalNeeded(lua_State * L) {
    /* XP2 assembly
    0x2814280: mov    rsi,QWORD PTR [rip+0x12f4f39]        # 3b091c0 <GameCore::Cache::Player::Stats::GetScienceVictoryPointsTotalNeeded() const+0x131e9e0>
    0x2814287: xor    edx,edx
    0x2814289: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x2814280);
}

// XP2 pending 0x2814290
int32_t IPlayerStats::lGetHasRevivedPlayer(lua_State * L) {
    /* XP2 assembly
    0x2814290: mov    rsi,QWORD PTR [rip+0x13011c1]        # 3b15458 <GameCore::Cache::Player::Stats::GetHasRevivedPlayer(GameCore::PlayerTypes) const+0x132ade8>
    0x2814297: xor    edx,edx
    0x2814299: jmp    1eeee60 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Stats::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2814290);
}

} // namespace GameCore::Cache::Lua::XP2
