#include "GameCore/Cache/Lua/IPlayerStats.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a7c00
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerStats>();
}

// Linux XP2 RVA 0x27a7c80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetNumTechsResearched", lGetNumTechsResearched);
    GameCore::Lua::detail::setMethod(L, t, "GetNumCivicsCompleted", lGetNumCivicsCompleted);
    GameCore::Lua::detail::setMethod(L, t, "GetMilitaryStrength", lGetMilitaryStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetMilitaryStrengthWithoutTreasury", lGetMilitaryStrengthWithoutTreasury);
    GameCore::Lua::detail::setMethod(L, t, "GetNumProjectsAdvanced", lGetNumProjectsAdvanced);
    GameCore::Lua::detail::setMethod(L, t, "GetNumCitiesFollowingReligion", lGetNumCitiesFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetTourism", lGetTourism);
    GameCore::Lua::detail::setMethod(L, t, "GetTourismToolTip", lGetTourismToolTip);
    GameCore::Lua::detail::setMethod(L, t, "GetNumBuildingsOfType", lGetNumBuildingsOfType);
}

// Linux XP2 RVA 0x27a7e20
IPlayerStats::IPlayerStats() = default;

// XP2 pending 0x27a7e40
int32_t IPlayerStats::lGetNumTechsResearched(lua_State * L) {
    /* XP2 assembly
    0x27a7e40: mov    rsi,QWORD PTR [rip+0x1365a61]        # 3b0d8a8 <GameCore::Cache::Player::Stats::GetNumTechsResearched() const+0x1323278>
    0x27a7e47: xor    edx,edx
    0x27a7e49: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7e40);
}

// XP2 pending 0x27a7e50
int32_t IPlayerStats::lGetNumCivicsCompleted(lua_State * L) {
    /* XP2 assembly
    0x27a7e50: mov    rsi,QWORD PTR [rip+0x1373271]        # 3b1b0c8 <GameCore::Cache::Player::Stats::GetNumCivicsCompleted() const+0x1330a88>
    0x27a7e57: xor    edx,edx
    0x27a7e59: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7e50);
}

// XP2 pending 0x27a7e60
int32_t IPlayerStats::lGetMilitaryStrength(lua_State * L) {
    /* XP2 assembly
    0x27a7e60: mov    rsi,QWORD PTR [rip+0x1364591]        # 3b0c3f8 <GameCore::Cache::Player::Stats::GetMilitaryStrength() const+0x1321da8>
    0x27a7e67: xor    edx,edx
    0x27a7e69: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7e60);
}

// XP2 pending 0x27a7e70
int32_t IPlayerStats::lGetMilitaryStrengthWithoutTreasury(lua_State * L) {
    /* XP2 assembly
    0x27a7e70: mov    rsi,QWORD PTR [rip+0x1363cc9]        # 3b0bb40 <GameCore::Cache::Player::Stats::GetMilitaryStrengthWithoutTreasury() const+0x13214e0>
    0x27a7e77: xor    edx,edx
    0x27a7e79: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7e70);
}

// XP2 pending 0x27a7e80
int32_t IPlayerStats::lGetNumProjectsAdvanced(lua_State * L) {
    /* XP2 assembly
    0x27a7e80: mov    rsi,QWORD PTR [rip+0x1363779]        # 3b0b600 <GameCore::Cache::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const+0x1320f60>
    0x27a7e87: xor    edx,edx
    0x27a7e89: jmp    1f82cb0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int, GameCore::ProjectTypes>(lua_State*, int (GameCore::Cache::Player::Stats::*)(GameCore::ProjectTypes) const)@plt>
    */
    xp2::unimplemented(0x27a7e80);
}

// XP2 pending 0x27a7e90
int32_t IPlayerStats::lGetNumCitiesFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x27a7e90: mov    rsi,QWORD PTR [rip+0x13748e9]        # 3b1c780 <GameCore::Cache::Player::Stats::GetNumCitiesFollowingReligion() const+0x13320b0>
    0x27a7e97: xor    edx,edx
    0x27a7e99: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7e90);
}

// XP2 pending 0x27a7ea0
int32_t IPlayerStats::lGetTourism(lua_State * L) {
    /* XP2 assembly
    0x27a7ea0: mov    rsi,QWORD PTR [rip+0x1368899]        # 3b10740 <GameCore::Cache::Player::Stats::GetTourism() const+0x1326060>
    0x27a7ea7: xor    edx,edx
    0x27a7ea9: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7ea0);
}

// XP2 pending 0x27a7eb0
int32_t IPlayerStats::lGetTourismToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a7eb0: mov    rsi,QWORD PTR [rip+0x1367a39]        # 3b0f8f0 <GameCore::Cache::Player::Stats::GetTourismToolTip() const+0x13251f0>
    0x27a7eb7: xor    edx,edx
    0x27a7eb9: jmp    1e89ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    xp2::unimplemented(0x27a7eb0);
}

// XP2 pending 0x27a7ec0
int32_t IPlayerStats::lGetNumBuildingsOfType(lua_State * L) {
    /* XP2 assembly
    0x27a7ec0: mov    rsi,QWORD PTR [rip+0x136c971]        # 3b14838 <GameCore::Cache::Player::Stats::GetNumBuildingsOfType(GameCore::BuildingTypes) const+0x132a118>
    0x27a7ec7: xor    edx,edx
    0x27a7ec9: jmp    1f37d40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::Player::Stats::*)(GameCore::BuildingTypes) const)@plt>
    */
    xp2::unimplemented(0x27a7ec0);
}

// Linux XP2 RVA 0x279e9f0
const char* IPlayerStats::GetTypeName() { return "CachePlayerStats"; }

// Linux XP2 RVA 0x27a7c70
void IPlayerStats::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
