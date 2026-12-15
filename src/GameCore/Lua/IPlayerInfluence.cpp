#include "GameCore/Lua/IPlayerInfluence.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda4b0
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CanGiveInfluence", lCanGiveInfluence);
    GameCore::Lua::detail::setMethod(L, t, "GiveFreeTokenToPlayer", lGiveFreeTokenToPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsEarned", lGetPointsEarned);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsPerTurn", lGetPointsPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsThreshold", lGetPointsThreshold);
    GameCore::Lua::detail::setMethod(L, t, "GetTokensPerThreshold", lGetTokensPerThreshold);
    GameCore::Lua::detail::setMethod(L, t, "GetTokensToGive", lGetTokensToGive);
    GameCore::Lua::detail::setMethod(L, t, "ChangeTokensToGive", lChangeTokensToGive);
    GameCore::Lua::detail::setMethod(L, t, "CanReceiveInfluence", lCanReceiveInfluence);
    GameCore::Lua::detail::setMethod(L, t, "GetSuzerain", lGetSuzerain);
    GameCore::Lua::detail::setMethod(L, t, "GetTokensReceived", lGetTokensReceived);
    GameCore::Lua::detail::setMethod(L, t, "GetMostTokensReceived", lGetMostTokensReceived);
}

// XP2 pending 0x2cda6d0
int32_t IPlayerInfluence::lGiveFreeTokenToPlayer(lua_State * L) {
    /* XP2 assembly
    0x2cda6d0: push   r14
    0x2cda6d2: push   rbx
    0x2cda6d3: push   rax
    0x2cda6d4: mov    rbx,rdi
    0x2cda6d7: mov    esi,0x1
    0x2cda6dc: mov    edx,0x1
    0x2cda6e1: call   1f79e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::GetInstance(lua_State*, int, bool)@plt>
    0x2cda6e6: mov    r14,rax
    0x2cda6e9: mov    esi,0x2
    0x2cda6ee: mov    rdi,rbx
    0x2cda6f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cda6f6: mov    rdi,r14
    0x2cda6f9: mov    esi,eax
    0x2cda6fb: call   1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    0x2cda700: xor    eax,eax
    0x2cda702: add    rsp,0x8
    0x2cda706: pop    rbx
    0x2cda707: pop    r14
    0x2cda709: ret
    */
    xp2::unimplemented(0x2cda6d0);
}

// XP2 pending 0x2cda720
int32_t IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x2cda720: mov    rsi,QWORD PTR [rip+0xe3ffd1]        # 3b1a6f8 <GameCore::Player::Influence::CanGiveInfluence() const+0xff9d98>
    0x2cda727: xor    edx,edx
    0x2cda729: jmp    1f80df0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda720);
}

// XP2 pending 0x2cda730
int32_t IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    /* XP2 assembly
    0x2cda730: mov    rsi,QWORD PTR [rip+0xe2f439]        # 3b09b70 <GameCore::Player::Influence::GetPointsEarned() const+0x132b1b0>
    0x2cda737: xor    edx,edx
    0x2cda739: jmp    1f59600 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda730);
}

// XP2 pending 0x2cda740
int32_t IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2cda740: mov    rsi,QWORD PTR [rip+0xe3d921]        # 3b18068 <GameCore::Player::Influence::GetPointsPerTurn() const+0xff7668>
    0x2cda747: xor    edx,edx
    0x2cda749: jmp    1f59600 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda740);
}

// XP2 pending 0x2cda750
int32_t IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    /* XP2 assembly
    0x2cda750: mov    rsi,QWORD PTR [rip+0xe31a21]        # 3b0c178 <GameCore::Player::Influence::GetPointsThreshold() const+0x1a2d528>
    0x2cda757: xor    edx,edx
    0x2cda759: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda750);
}

// XP2 pending 0x2cda760
int32_t IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    /* XP2 assembly
    0x2cda760: mov    rsi,QWORD PTR [rip+0xe42281]        # 3b1c9e8 <GameCore::Player::Influence::GetTokensPerThreshold() const+0x1a8dd98>
    0x2cda767: xor    edx,edx
    0x2cda769: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda760);
}

// XP2 pending 0x2cda770
int32_t IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    /* XP2 assembly
    0x2cda770: mov    rsi,QWORD PTR [rip+0xe447a9]        # 3b1ef20 <GameCore::Player::Influence::GetTokensToGive() const+0x1a902e0>
    0x2cda777: xor    edx,edx
    0x2cda779: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda770);
}

// XP2 pending 0x2cda780
int32_t IPlayerInfluence::lChangeTokensToGive(lua_State * L) {
    /* XP2 assembly
    0x2cda780: mov    rsi,QWORD PTR [rip+0xe3a7e9]        # 3b14f70 <GameCore::Player::Influence::ChangeTokensToGive(int)+0x16f10e0>
    0x2cda787: xor    edx,edx
    0x2cda789: jmp    1f2d920 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Influence::*)(int))@plt>
    */
    xp2::unimplemented(0x2cda780);
}

// XP2 pending 0x2cda790
int32_t IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x2cda790: mov    rsi,QWORD PTR [rip+0xe339a9]        # 3b0e140 <GameCore::Player::Influence::CanReceiveInfluence() const+0xfec280>
    0x2cda797: xor    edx,edx
    0x2cda799: jmp    1f80df0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda790);
}

// XP2 pending 0x2cda7a0
int32_t IPlayerInfluence::lGetSuzerain(lua_State * L) {
    /* XP2 assembly
    0x2cda7a0: mov    rsi,QWORD PTR [rip+0xe32e79]        # 3b0d620 <GameCore::Player::Influence::GetSuzerain() const+0xfeccd0>
    0x2cda7a7: xor    edx,edx
    0x2cda7a9: jmp    1ea7d10 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda7a0);
}

// XP2 pending 0x2cda7b0
int32_t IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x2cda7b0: mov    rsi,QWORD PTR [rip+0xe3a759]        # 3b14f10 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const+0xff3ac0>
    0x2cda7b7: xor    edx,edx
    0x2cda7b9: jmp    1f00970 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cda7b0);
}

// XP2 pending 0x2cda7c0
int32_t IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x2cda7c0: mov    rsi,QWORD PTR [rip+0xe434b9]        # 3b1dc80 <GameCore::Player::Influence::GetMostTokensReceived() const+0xffb010>
    0x2cda7c7: xor    edx,edx
    0x2cda7c9: jmp    1e8bb20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x2cda7c0);
}

// Linux XP2 RVA 0x2cd62c0
const char* IPlayerInfluence::GetTypeName() { return "PlayerInfluence"; }

// Linux XP2 RVA 0x2cda710
void IPlayerInfluence::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
