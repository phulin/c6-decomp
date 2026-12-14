#include "GameCore/Cache/Lua/XP1/IPlayerDiplomacy.hpp"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f2c0
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x280f330
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerDiplomacy::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetAllianceLevel", lGetAllianceLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetAllianceType", lGetAllianceType);
    GameCore::Lua::detail::setMethod(L, t, "GetAllianceTurnsThisLevel", lGetAllianceTurnsThisLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetAllianceTurnsToNextLevel", lGetAllianceTurnsToNextLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetAllianceTurnsUntilExpiration", lGetAllianceTurnsUntilExpiration);
    GameCore::Lua::detail::setMethod(L, t, "GetAlliancePointsPerTurn", lGetAlliancePointsPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetAlliancePointsTooltip", lGetAlliancePointsTooltip);
}

// XP2 pending 0x280f480
int32_t IPlayerDiplomacy::lGetAlliancePointsTooltip(lua_State * L) {
    /* XP2 assembly
    0x280f480: push   r15
    0x280f482: push   r14
    0x280f484: push   rbx
    0x280f485: sub    rsp,0x10
    0x280f489: mov    rbx,rdi
    0x280f48c: mov    esi,0x1
    0x280f491: mov    edx,0x1
    0x280f496: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x280f49b: mov    r14,rax
    0x280f49e: mov    esi,0x2
    0x280f4a3: mov    rdi,rbx
    0x280f4a6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x280f4ab: lea    r15,[rsp+0x8]
    0x280f4b0: mov    rdi,r15
    0x280f4b3: mov    rsi,r14
    0x280f4b6: mov    edx,eax
    0x280f4b8: call   1e23970 <GameCore::Cache::Player::Diplomacy::GetAlliancePointsTooltip(GameCore::PlayerTypes) const@plt>
    0x280f4bd: mov    rdi,r15
    0x280f4c0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280f4c5: mov    rdi,rbx
    0x280f4c8: mov    rsi,rax
    0x280f4cb: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f4d0: lea    rdi,[rsp+0x8]
    0x280f4d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280f4da: mov    eax,0x1
    0x280f4df: add    rsp,0x10
    0x280f4e3: pop    rbx
    0x280f4e4: pop    r14
    0x280f4e6: pop    r15
    0x280f4e8: ret
    0x280f4e9: mov    rbx,rax
    0x280f4ec: lea    rdi,[rsp+0x8]
    0x280f4f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280f4f6: mov    rdi,rbx
    0x280f4f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x280f480);
}

// Linux XP2 RVA 0x280f500
IPlayerDiplomacy::IPlayerDiplomacy() = default;

// XP2 pending 0x280f520
int32_t IPlayerDiplomacy::lGetAllianceLevel(lua_State * L) {
    /* XP2 assembly
    0x280f520: mov    rsi,QWORD PTR [rip+0x12fe259]        # 3b0d780 <GameCore::Cache::Player::Diplomacy::GetAllianceLevel(GameCore::PlayerTypes) const+0x133ec30>
    0x280f527: xor    edx,edx
    0x280f529: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x280f520);
}

// XP2 pending 0x280f530
int32_t IPlayerDiplomacy::lGetAllianceType(lua_State * L) {
    /* XP2 assembly
    0x280f530: mov    rsi,QWORD PTR [rip+0x1312949]        # 3b21e80 <GameCore::Cache::Player::Diplomacy::GetAllianceType(GameCore::PlayerTypes) const+0x13532f0>
    0x280f537: xor    edx,edx
    0x280f539: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x280f530);
}

// XP2 pending 0x280f540
int32_t IPlayerDiplomacy::lGetAllianceTurnsThisLevel(lua_State * L) {
    /* XP2 assembly
    0x280f540: mov    rsi,QWORD PTR [rip+0x1312941]        # 3b21e88 <GameCore::Cache::Player::Diplomacy::GetAllianceTurnsThisLevel(GameCore::PlayerTypes) const+0x1353278>
    0x280f547: xor    edx,edx
    0x280f549: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x280f540);
}

// XP2 pending 0x280f550
int32_t IPlayerDiplomacy::lGetAllianceTurnsToNextLevel(lua_State * L) {
    /* XP2 assembly
    0x280f550: mov    rsi,QWORD PTR [rip+0x12ff131]        # 3b0e688 <GameCore::Cache::Player::Diplomacy::GetAllianceTurnsToNextLevel(GameCore::PlayerTypes) const+0x133fab8>
    0x280f557: xor    edx,edx
    0x280f559: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x280f550);
}

// XP2 pending 0x280f560
int32_t IPlayerDiplomacy::lGetAllianceTurnsUntilExpiration(lua_State * L) {
    /* XP2 assembly
    0x280f560: mov    rsi,QWORD PTR [rip+0x1301589]        # 3b10af0 <GameCore::Cache::Player::Diplomacy::GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes) const+0x1341dc0>
    0x280f567: xor    edx,edx
    0x280f569: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x280f560);
}

// XP2 pending 0x280f570
int32_t IPlayerDiplomacy::lGetAlliancePointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x280f570: mov    rsi,QWORD PTR [rip+0x12ffa89]        # 3b0f000 <GameCore::Cache::Player::Diplomacy::GetAlliancePointsPerTurn(GameCore::PlayerTypes) const+0x13403b0>
    0x280f577: xor    edx,edx
    0x280f579: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x280f570);
}

} // namespace GameCore::Cache::Lua::XP1
