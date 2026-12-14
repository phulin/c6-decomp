#include "GameCore/Lua/IPlayerStats.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc5a0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerStats>();
}

// Linux XP2 RVA 0x2cdc620
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetNumCitiesFollowingReligion", lGetNumCitiesFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumMyCitiesFollowingSpecificReligion", lGetNumMyCitiesFollowingSpecificReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumFollowers", lGetNumFollowers);
    GameCore::Lua::detail::setMethod(L, t, "GetNumForeignCitiesFollowingReligion", lGetNumForeignCitiesFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumForeignFollowers", lGetNumForeignFollowers);
    GameCore::Lua::detail::setMethod(L, t, "GetNumBeliefsInReligion", lGetNumBeliefsInReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumDistrictsFollowingReligion", lGetNumDistrictsFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumCitiesFollowingReligionWithWonder", lGetNumCitiesFollowingReligionWithWonder);
    GameCore::Lua::detail::setMethod(L, t, "UpdateMaxMeleeStrengthTrained", lUpdateMaxMeleeStrengthTrained);
    GameCore::Lua::detail::setMethod(L, t, "UpdateMaxRangedStrengthTrained", lUpdateMaxRangedStrengthTrained);
    GameCore::Lua::detail::setMethod(L, t, "UpdateMaxBombardStrengthTrained", lUpdateMaxBombardStrengthTrained);
}

// XP2 pending 0x2cdc820
int32_t IPlayerStats::lGetNumCitiesFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc820: push   rbx
    0x2cdc821: mov    rbx,rdi
    0x2cdc824: mov    esi,0x1
    0x2cdc829: mov    edx,0x1
    0x2cdc82e: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc833: mov    esi,0x1
    0x2cdc838: mov    rdi,rax
    0x2cdc83b: call   1fa3f50 <GameCore::Player::Stats::GetNumCitiesFollowingReligion(bool) const@plt>
    0x2cdc840: mov    rdi,rbx
    0x2cdc843: mov    esi,eax
    0x2cdc845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc84a: mov    eax,0x1
    0x2cdc84f: pop    rbx
    0x2cdc850: ret
    */
    xp2::unimplemented(0x2cdc820);
}

// XP2 pending 0x2cdc860
int32_t IPlayerStats::lGetNumFollowers(lua_State * L) {
    /* XP2 assembly
    0x2cdc860: push   rbx
    0x2cdc861: mov    rbx,rdi
    0x2cdc864: mov    esi,0x1
    0x2cdc869: mov    edx,0x1
    0x2cdc86e: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc873: mov    esi,0x1
    0x2cdc878: xor    edx,edx
    0x2cdc87a: mov    rdi,rax
    0x2cdc87d: call   1f6ccd0 <GameCore::Player::Stats::GetNumFollowers(bool, bool) const@plt>
    0x2cdc882: mov    rdi,rbx
    0x2cdc885: mov    esi,eax
    0x2cdc887: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc88c: mov    eax,0x1
    0x2cdc891: pop    rbx
    0x2cdc892: ret
    */
    xp2::unimplemented(0x2cdc860);
}

// XP2 pending 0x2cdc8a0
int32_t IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc8a0: push   rbx
    0x2cdc8a1: mov    rbx,rdi
    0x2cdc8a4: mov    esi,0x1
    0x2cdc8a9: mov    edx,0x1
    0x2cdc8ae: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc8b3: mov    esi,0x1
    0x2cdc8b8: mov    rdi,rax
    0x2cdc8bb: call   1f2ea20 <GameCore::Player::Stats::GetNumForeignCitiesFollowingReligion(bool) const@plt>
    0x2cdc8c0: mov    rdi,rbx
    0x2cdc8c3: mov    esi,eax
    0x2cdc8c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc8ca: mov    eax,0x1
    0x2cdc8cf: pop    rbx
    0x2cdc8d0: ret
    */
    xp2::unimplemented(0x2cdc8a0);
}

// XP2 pending 0x2cdc8e0
int32_t IPlayerStats::lGetNumForeignFollowers(lua_State * L) {
    /* XP2 assembly
    0x2cdc8e0: push   rbx
    0x2cdc8e1: mov    rbx,rdi
    0x2cdc8e4: mov    esi,0x1
    0x2cdc8e9: mov    edx,0x1
    0x2cdc8ee: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc8f3: mov    esi,0x1
    0x2cdc8f8: mov    rdi,rax
    0x2cdc8fb: call   1f45860 <GameCore::Player::Stats::GetNumForeignFollowers(bool) const@plt>
    0x2cdc900: mov    rdi,rbx
    0x2cdc903: mov    esi,eax
    0x2cdc905: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc90a: mov    eax,0x1
    0x2cdc90f: pop    rbx
    0x2cdc910: ret
    */
    xp2::unimplemented(0x2cdc8e0);
}

// XP2 pending 0x2cdc920
int32_t IPlayerStats::lGetNumDistrictsFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc920: push   r14
    0x2cdc922: push   rbx
    0x2cdc923: push   rax
    0x2cdc924: mov    rbx,rdi
    0x2cdc927: mov    esi,0x1
    0x2cdc92c: mov    edx,0x1
    0x2cdc931: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc936: mov    r14,rax
    0x2cdc939: mov    esi,0x2
    0x2cdc93e: mov    rdi,rbx
    0x2cdc941: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdc946: mov    edx,0x1
    0x2cdc94b: mov    rdi,r14
    0x2cdc94e: mov    esi,eax
    0x2cdc950: call   1e70030 <GameCore::Player::Stats::GetNumDistrictsFollowingReligion(GameCore::DistrictTypes, bool) const@plt>
    0x2cdc955: mov    rdi,rbx
    0x2cdc958: mov    esi,eax
    0x2cdc95a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc95f: mov    eax,0x1
    0x2cdc964: add    rsp,0x8
    0x2cdc968: pop    rbx
    0x2cdc969: pop    r14
    0x2cdc96b: ret
    */
    xp2::unimplemented(0x2cdc920);
}

// XP2 pending 0x2cdc970
int32_t IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State * L) {
    /* XP2 assembly
    0x2cdc970: push   rbx
    0x2cdc971: mov    rbx,rdi
    0x2cdc974: mov    esi,0x1
    0x2cdc979: mov    edx,0x1
    0x2cdc97e: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc983: mov    esi,0x1
    0x2cdc988: mov    rdi,rax
    0x2cdc98b: call   1f9af40 <GameCore::Player::Stats::GetNumCitiesFollowingReligionWithWonder(bool) const@plt>
    0x2cdc990: mov    rdi,rbx
    0x2cdc993: mov    esi,eax
    0x2cdc995: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc99a: mov    eax,0x1
    0x2cdc99f: pop    rbx
    0x2cdc9a0: ret
    */
    xp2::unimplemented(0x2cdc970);
}

// Linux XP2 RVA 0x2cdc9b0
IPlayerStats::IPlayerStats() = default;

// XP2 pending 0x2cdc9d0
int32_t IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc9d0: mov    rsi,QWORD PTR [rip+0xe38749]        # 3b15120 <GameCore::Player::Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes) const+0xf92870>
    0x2cdc9d7: xor    edx,edx
    0x2cdc9d9: jmp    1f683f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int, GameCore::ReligionTypes>(lua_State*, int (GameCore::Player::Stats::*)(GameCore::ReligionTypes) const)@plt>
    */
    xp2::unimplemented(0x2cdc9d0);
}

// XP2 pending 0x2cdc9e0
int32_t IPlayerStats::lGetNumBeliefsInReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc9e0: mov    rsi,QWORD PTR [rip+0xe2d679]        # 3b0a060 <GameCore::Player::Stats::GetNumBeliefsInReligion() const+0xf87200>
    0x2cdc9e7: xor    edx,edx
    0x2cdc9e9: jmp    1e23280 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x2cdc9e0);
}

// XP2 pending 0x2cdc9f0
int32_t IPlayerStats::lUpdateMaxMeleeStrengthTrained(lua_State * L) {
    /* XP2 assembly
    0x2cdc9f0: mov    rsi,QWORD PTR [rip+0xe2e631]        # 3b0b028 <GameCore::Player::Stats::UpdateMaxMeleeStrengthTrained(int)+0xf89438>
    0x2cdc9f7: xor    edx,edx
    0x2cdc9f9: jmp    1f2cf40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Stats::*)(int))@plt>
    */
    xp2::unimplemented(0x2cdc9f0);
}

// XP2 pending 0x2cdca00
int32_t IPlayerStats::lUpdateMaxRangedStrengthTrained(lua_State * L) {
    /* XP2 assembly
    0x2cdca00: mov    rsi,QWORD PTR [rip+0xe2b779]        # 3b08180 <GameCore::Player::Stats::UpdateMaxRangedStrengthTrained(int)+0xf86570>
    0x2cdca07: xor    edx,edx
    0x2cdca09: jmp    1f2cf40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Stats::*)(int))@plt>
    */
    xp2::unimplemented(0x2cdca00);
}

// XP2 pending 0x2cdca10
int32_t IPlayerStats::lUpdateMaxBombardStrengthTrained(lua_State * L) {
    /* XP2 assembly
    0x2cdca10: mov    rsi,QWORD PTR [rip+0xe34c29]        # 3b11640 <GameCore::Player::Stats::UpdateMaxBombardStrengthTrained(int)+0xf8fa10>
    0x2cdca17: xor    edx,edx
    0x2cdca19: jmp    1f2cf40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Stats::*)(int))@plt>
    */
    xp2::unimplemented(0x2cdca10);
}

} // namespace GameCore::Lua
