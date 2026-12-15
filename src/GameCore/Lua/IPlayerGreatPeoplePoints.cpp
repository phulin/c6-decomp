#include "GameCore/Lua/IPlayerGreatPeoplePoints.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda0d0
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetPointsTotal", lGetPointsTotal);
    GameCore::Lua::detail::setMethod(L, t, "SetPointsTotal", lSetPointsTotal);
    GameCore::Lua::detail::setMethod(L, t, "ChangePointsTotal", lChangePointsTotal);
    GameCore::Lua::detail::setMethod(L, t, "CalculatePointsPerTurn", lCalculatePointsPerTurn);
}

// XP2 pending 0x2cda190
int32_t IPlayerGreatPeoplePoints::lSetPointsTotal(lua_State * L) {
    /* XP2 assembly
    0x2cda190: push   rbp
    0x2cda191: push   r15
    0x2cda193: push   r14
    0x2cda195: push   r12
    0x2cda197: push   rbx
    0x2cda198: sub    rsp,0x20
    0x2cda19c: mov    rbx,rdi
    0x2cda19f: mov    esi,0x1
    0x2cda1a4: mov    edx,0x1
    0x2cda1a9: call   1ec7700 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda1ae: mov    r14,rax
    0x2cda1b1: mov    esi,0x2
    0x2cda1b6: mov    rdi,rbx
    0x2cda1b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cda1be: mov    ebp,eax
    0x2cda1c0: mov    esi,0x3
    0x2cda1c5: mov    rdi,rbx
    0x2cda1c8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cda1cd: mov    ebx,eax
    0x2cda1cf: lea    r15,[rsp+0x18]
    0x2cda1d4: mov    rdi,r15
    0x2cda1d7: mov    rsi,r14
    0x2cda1da: mov    edx,ebp
    0x2cda1dc: call   1fb9618 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const@plt>
    0x2cda1e1: lea    r12,[rsp+0x8]
    0x2cda1e6: mov    rdi,r12
    0x2cda1e9: mov    esi,ebx
    0x2cda1eb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cda1f0: lea    rbx,[rsp+0x10]
    0x2cda1f5: mov    rdi,rbx
    0x2cda1f8: mov    rsi,r12
    0x2cda1fb: mov    rdx,r15
    0x2cda1fe: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2cda203: mov    rdi,r14
    0x2cda206: mov    esi,ebp
    0x2cda208: mov    rdx,rbx
    0x2cda20b: call   1ee9bb0 <GameCore::Player::GreatPeoplePoints::ChangePointsTotal(GameCore::GreatPersonClassTypes, FixedPointT<8u>)@plt>
    0x2cda210: xor    eax,eax
    0x2cda212: add    rsp,0x20
    0x2cda216: pop    rbx
    0x2cda217: pop    r12
    0x2cda219: pop    r14
    0x2cda21b: pop    r15
    0x2cda21d: pop    rbp
    0x2cda21e: ret
    */
    xp2::unimplemented(0x2cda190);
}

// XP2 pending 0x2cda220
int32_t IPlayerGreatPeoplePoints::lChangePointsTotal(lua_State * L) {
    /* XP2 assembly
    0x2cda220: push   rbp
    0x2cda221: push   r14
    0x2cda223: push   rbx
    0x2cda224: sub    rsp,0x10
    0x2cda228: mov    rbx,rdi
    0x2cda22b: mov    esi,0x1
    0x2cda230: mov    edx,0x1
    0x2cda235: call   1ec7700 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda23a: mov    r14,rax
    0x2cda23d: mov    esi,0x2
    0x2cda242: mov    rdi,rbx
    0x2cda245: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cda24a: mov    ebp,eax
    0x2cda24c: mov    esi,0x3
    0x2cda251: mov    rdi,rbx
    0x2cda254: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cda259: lea    rbx,[rsp+0x8]
    0x2cda25e: mov    rdi,rbx
    0x2cda261: mov    esi,eax
    0x2cda263: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cda268: mov    rdi,r14
    0x2cda26b: mov    esi,ebp
    0x2cda26d: mov    rdx,rbx
    0x2cda270: call   1ee9bb0 <GameCore::Player::GreatPeoplePoints::ChangePointsTotal(GameCore::GreatPersonClassTypes, FixedPointT<8u>)@plt>
    0x2cda275: xor    eax,eax
    0x2cda277: add    rsp,0x10
    0x2cda27b: pop    rbx
    0x2cda27c: pop    r14
    0x2cda27e: pop    rbp
    0x2cda27f: ret
    */
    xp2::unimplemented(0x2cda220);
}

// XP2 pending 0x2cda290
int32_t IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    /* XP2 assembly
    0x2cda290: mov    rsi,QWORD PTR [rip+0xe447b1]        # 3b1ea48 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const+0x100c658>
    0x2cda297: xor    edx,edx
    0x2cda299: jmp    1f59650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    xp2::unimplemented(0x2cda290);
}

// XP2 pending 0x2cda2a0
int32_t IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2cda2a0: mov    rsi,QWORD PTR [rip+0xe418b1]        # 3b1bb58 <GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes)+0x1009ea8>
    0x2cda2a7: xor    edx,edx
    0x2cda2a9: jmp    1efb500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes))@plt>
    */
    xp2::unimplemented(0x2cda2a0);
}

// Linux XP2 RVA 0x2cd62b0
const char* IPlayerGreatPeoplePoints::GetTypeName() { return "PlayerGreatPeoplePoints"; }

// Linux XP2 RVA 0x2cda280
void IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
