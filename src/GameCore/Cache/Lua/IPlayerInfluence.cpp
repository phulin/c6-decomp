#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a5110
void IPlayerInfluence::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerInfluence>();
}

// Linux XP2 RVA 0x27a5190
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CanGiveInfluence", lCanGiveInfluence);
    GameCore::Lua::detail::setMethod(L, t, "CanGiveTokensToPlayer", lCanGiveTokensToPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsEarned", lGetPointsEarned);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsPerTurn", lGetPointsPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetPointsThreshold", lGetPointsThreshold);
    GameCore::Lua::detail::setMethod(L, t, "GetTokensPerThreshold", lGetTokensPerThreshold);
    GameCore::Lua::detail::setMethod(L, t, "GetTokensToGive", lGetTokensToGive);
    GameCore::Lua::detail::setMethod(L, t, "CanLevyMilitary", lCanLevyMilitary);
    GameCore::Lua::detail::setMethod(L, t, "GetLevyMilitaryCost", lGetLevyMilitaryCost);
    GameCore::Lua::detail::setMethod(L, t, "IsGivingTokensConsidered", lIsGivingTokensConsidered);
    GameCore::Lua::detail::setMethod(L, t, "SetGivingTokensConsidered", lSetGivingTokensConsidered);
    GameCore::Lua::detail::setMethod(L, t, "CanReceiveInfluence", lCanReceiveInfluence);
    GameCore::Lua::detail::setMethod(L, t, "GetSuzerain", lGetSuzerain);
    GameCore::Lua::detail::setMethod(L, t, "GetTokensReceived", lGetTokensReceived);
    GameCore::Lua::detail::setMethod(L, t, "GetMostTokensReceived", lGetMostTokensReceived);
    GameCore::Lua::detail::setMethod(L, t, "GetLevyTurnCounter", lGetLevyTurnCounter);
    GameCore::Lua::detail::setMethod(L, t, "GetLevyTurnLimit", lGetLevyTurnLimit);
}

// Linux XP2 RVA 0x27a5490
IPlayerInfluence::IPlayerInfluence() = default;

// XP2 pending 0x27a54b0
int32_t IPlayerInfluence::lCanGiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x27a54b0: mov    rsi,QWORD PTR [rip+0x13678c1]        # 3b0cd78 <GameCore::Cache::Player::Influence::CanGiveInfluence() const+0x132e608>
    0x27a54b7: xor    edx,edx
    0x27a54b9: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a54b0);
}

// XP2 pending 0x27a54c0
int32_t IPlayerInfluence::lCanGiveTokensToPlayer(lua_State * L) {
    /* XP2 assembly
    0x27a54c0: mov    rsi,QWORD PTR [rip+0x1378939]        # 3b1de00 <GameCore::Cache::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes) const+0x133f680>
    0x27a54c7: xor    edx,edx
    0x27a54c9: jmp    1f3df70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a54c0);
}

// XP2 pending 0x27a54d0
int32_t IPlayerInfluence::lGetPointsEarned(lua_State * L) {
    /* XP2 assembly
    0x27a54d0: mov    rsi,QWORD PTR [rip+0x1375271]        # 3b1a748 <GameCore::Cache::Player::Influence::GetPointsEarned() const+0x133bfa8>
    0x27a54d7: xor    edx,edx
    0x27a54d9: jmp    1e33120 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a54d0);
}

// XP2 pending 0x27a54e0
int32_t IPlayerInfluence::lGetPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x27a54e0: mov    rsi,QWORD PTR [rip+0x136bdf1]        # 3b112d8 <GameCore::Cache::Player::Influence::GetPointsPerTurn() const+0x1332b18>
    0x27a54e7: xor    edx,edx
    0x27a54e9: jmp    1e33120 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a54e0);
}

// XP2 pending 0x27a54f0
int32_t IPlayerInfluence::lGetPointsThreshold(lua_State * L) {
    /* XP2 assembly
    0x27a54f0: mov    rsi,QWORD PTR [rip+0x1370cd9]        # 3b161d0 <GameCore::Cache::Player::Influence::GetPointsThreshold() const+0x13379f0>
    0x27a54f7: xor    edx,edx
    0x27a54f9: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a54f0);
}

// XP2 pending 0x27a5500
int32_t IPlayerInfluence::lGetTokensPerThreshold(lua_State * L) {
    /* XP2 assembly
    0x27a5500: mov    rsi,QWORD PTR [rip+0x1372251]        # 3b17758 <GameCore::Cache::Player::Influence::GetTokensPerThreshold() const+0x1338f68>
    0x27a5507: xor    edx,edx
    0x27a5509: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a5500);
}

// XP2 pending 0x27a5510
int32_t IPlayerInfluence::lGetTokensToGive(lua_State * L) {
    /* XP2 assembly
    0x27a5510: mov    rsi,QWORD PTR [rip+0x1377789]        # 3b1cca0 <GameCore::Cache::Player::Influence::GetTokensToGive() const+0x133e4a0>
    0x27a5517: xor    edx,edx
    0x27a5519: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a5510);
}

// XP2 pending 0x27a5520
int32_t IPlayerInfluence::lCanLevyMilitary(lua_State * L) {
    /* XP2 assembly
    0x27a5520: mov    rsi,QWORD PTR [rip+0x136fda9]        # 3b152d0 <GameCore::Cache::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes) const+0x1336ac0>
    0x27a5527: xor    edx,edx
    0x27a5529: jmp    1f3df70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a5520);
}

// XP2 pending 0x27a5530
int32_t IPlayerInfluence::lGetLevyMilitaryCost(lua_State * L) {
    /* XP2 assembly
    0x27a5530: mov    rsi,QWORD PTR [rip+0x1361309]        # 3b06840 <GameCore::Cache::Player::Influence::GetLevyMilitaryCost(GameCore::PlayerTypes) const+0x1328000>
    0x27a5537: xor    edx,edx
    0x27a5539: jmp    1e516d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a5530);
}

// XP2 pending 0x27a5540
int32_t IPlayerInfluence::lIsGivingTokensConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a5540: mov    rsi,QWORD PTR [rip+0x136aad1]        # 3b10018 <GameCore::Cache::Player::Influence::IsGivingTokensConsidered() const+0x13317a8>
    0x27a5547: xor    edx,edx
    0x27a5549: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a5540);
}

// XP2 pending 0x27a5550
int32_t IPlayerInfluence::lSetGivingTokensConsidered(lua_State * L) {
    /* XP2 assembly
    0x27a5550: mov    rsi,QWORD PTR [rip+0x1377981]        # 3b1ced8 <GameCore::Cache::Player::Influence::SetGivingTokensConsidered(bool)+0x133e638>
    0x27a5557: xor    edx,edx
    0x27a5559: jmp    1f7ffb0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Cache::Player::Influence::*)(bool))@plt>
    */
    xp2::unimplemented(0x27a5550);
}

// XP2 pending 0x27a5560
int32_t IPlayerInfluence::lCanReceiveInfluence(lua_State * L) {
    /* XP2 assembly
    0x27a5560: mov    rsi,QWORD PTR [rip+0x1375619]        # 3b1ab80 <GameCore::Cache::Player::Influence::CanReceiveInfluence() const+0x133c2b0>
    0x27a5567: xor    edx,edx
    0x27a5569: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a5560);
}

// XP2 pending 0x27a5570
int32_t IPlayerInfluence::lGetSuzerain(lua_State * L) {
    /* XP2 assembly
    0x27a5570: mov    rsi,QWORD PTR [rip+0x1370381]        # 3b158f8 <GameCore::Cache::Player::Influence::GetSuzerain() const+0x1337018>
    0x27a5577: xor    edx,edx
    0x27a5579: jmp    1e62090 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a5570);
}

// XP2 pending 0x27a5580
int32_t IPlayerInfluence::lGetTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x27a5580: mov    rsi,QWORD PTR [rip+0x13668a1]        # 3b0be28 <GameCore::Cache::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const+0x132d528>
    0x27a5587: xor    edx,edx
    0x27a5589: jmp    1e516d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x27a5580);
}

// XP2 pending 0x27a5590
int32_t IPlayerInfluence::lGetMostTokensReceived(lua_State * L) {
    /* XP2 assembly
    0x27a5590: mov    rsi,QWORD PTR [rip+0x1371b51]        # 3b170e8 <GameCore::Cache::Player::Influence::GetMostTokensReceived() const+0x13387c8>
    0x27a5597: xor    edx,edx
    0x27a5599: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a5590);
}

// XP2 pending 0x27a55a0
int32_t IPlayerInfluence::lGetLevyTurnCounter(lua_State * L) {
    /* XP2 assembly
    0x27a55a0: mov    rsi,QWORD PTR [rip+0x136a209]        # 3b0f7b0 <GameCore::Cache::Player::Influence::GetLevyTurnCounter() const+0x1330e80>
    0x27a55a7: xor    edx,edx
    0x27a55a9: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a55a0);
}

// XP2 pending 0x27a55b0
int32_t IPlayerInfluence::lGetLevyTurnLimit(lua_State * L) {
    /* XP2 assembly
    0x27a55b0: mov    rsi,QWORD PTR [rip+0x13679d9]        # 3b0cf90 <GameCore::Cache::Player::Influence::GetLevyTurnLimit() const+0x132e650>
    0x27a55b7: xor    edx,edx
    0x27a55b9: jmp    1e02680 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    xp2::unimplemented(0x27a55b0);
}

// Linux XP2 RVA 0x279e9b0
const char* IPlayerInfluence::GetTypeName() { return "CachePlayerInfluence"; }

// Linux XP2 RVA 0x27a5180
void IPlayerInfluence::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
