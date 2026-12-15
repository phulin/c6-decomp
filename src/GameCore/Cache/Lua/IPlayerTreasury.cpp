#include "GameCore/Cache/Lua/IPlayerTreasury.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a9300
void IPlayerTreasury::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerTreasury>();
}

// Linux XP2 RVA 0x27a9380
void IPlayerTreasury::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetGoldYield", lGetGoldYield);
    GameCore::Lua::detail::setMethod(L, t, "GetGoldYieldToolTip", lGetGoldYieldToolTip);
    GameCore::Lua::detail::setMethod(L, t, "GetGoldBalance", lGetGoldBalance);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalMaintenance", lGetTotalMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetTotalMaintenanceToolTip", lGetTotalMaintenanceToolTip);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildingMaintenance", lGetBuildingMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetDistrictMaintenance", lGetDistrictMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitMaintenance", lGetUnitMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "GetMaintDiscountPerUnit", lGetMaintDiscountPerUnit);
    GameCore::Lua::detail::setMethod(L, t, "GetWMDMaintenance", lGetWMDMaintenance);
    GameCore::Lua::detail::setMethod(L, t, "CanAfford", lCanAfford);
}

// XP2 pending 0x27a9580
int32_t IPlayerTreasury::lCanAfford(lua_State * L) {
    /* XP2 assembly
    0x27a9580: push   rbp
    0x27a9581: push   r15
    0x27a9583: push   r14
    0x27a9585: push   rbx
    0x27a9586: push   rax
    0x27a9587: mov    rbx,rdi
    0x27a958a: mov    esi,0x1
    0x27a958f: mov    edx,0x1
    0x27a9594: call   1e7c340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9599: mov    r14,rax
    0x27a959c: mov    esi,0x2
    0x27a95a1: mov    rdi,rbx
    0x27a95a4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a95a9: mov    r15d,eax
    0x27a95ac: mov    esi,0x3
    0x27a95b1: mov    rdi,rbx
    0x27a95b4: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a95b9: mov    ebp,eax
    0x27a95bb: mov    esi,0x4
    0x27a95c0: mov    rdi,rbx
    0x27a95c3: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x27a95c8: test   eax,eax
    0x27a95ca: je     27a95dd
    0x27a95cc: mov    esi,0x4
    0x27a95d1: mov    rdi,rbx
    0x27a95d4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a95d9: mov    ecx,eax
    0x27a95db: jmp    27a95df
    0x27a95dd: xor    ecx,ecx
    0x27a95df: mov    rdi,r14
    0x27a95e2: mov    esi,r15d
    0x27a95e5: mov    edx,ebp
    0x27a95e7: call   1e94c90 <GameCore::Cache::Player::Treasury::CanAfford(unsigned int, unsigned int, GameCore::MilitaryFormationTypes) const@plt>
    0x27a95ec: movzx  esi,al
    0x27a95ef: mov    rdi,rbx
    0x27a95f2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a95f7: mov    eax,0x1
    0x27a95fc: add    rsp,0x8
    0x27a9600: pop    rbx
    0x27a9601: pop    r14
    0x27a9603: pop    r15
    0x27a9605: pop    rbp
    0x27a9606: ret
    */
    xp2::unimplemented(0x27a9580);
}

// Linux XP2 RVA 0x27a9610
IPlayerTreasury::IPlayerTreasury() = default;

// XP2 pending 0x27a9630
int32_t IPlayerTreasury::lGetGoldYield(lua_State * L) {
    /* XP2 assembly
    0x27a9630: mov    rsi,QWORD PTR [rip+0x13675d1]        # 3b10c08 <GameCore::Cache::Player::Treasury::GetGoldYield() const+0x131fd38>
    0x27a9637: xor    edx,edx
    0x27a9639: jmp    1f42880 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9630);
}

// XP2 pending 0x27a9640
int32_t IPlayerTreasury::lGetGoldYieldToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a9640: mov    rsi,QWORD PTR [rip+0x13721e9]        # 3b1b830 <GameCore::Cache::Player::Treasury::GetGoldYieldToolTip() const+0x132a940>
    0x27a9647: xor    edx,edx
    0x27a9649: jmp    1e7fbc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9640);
}

// XP2 pending 0x27a9650
int32_t IPlayerTreasury::lGetGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x27a9650: mov    rsi,QWORD PTR [rip+0x1362df1]        # 3b0c448 <GameCore::Cache::Player::Treasury::GetGoldBalance() const+0x131b538>
    0x27a9657: xor    edx,edx
    0x27a9659: jmp    1f42880 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9650);
}

// XP2 pending 0x27a9660
int32_t IPlayerTreasury::lGetTotalMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a9660: mov    rsi,QWORD PTR [rip+0x1371929]        # 3b1af90 <GameCore::Cache::Player::Treasury::GetTotalMaintenance() const+0x132a060>
    0x27a9667: xor    edx,edx
    0x27a9669: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9660);
}

// XP2 pending 0x27a9670
int32_t IPlayerTreasury::lGetTotalMaintenanceToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a9670: mov    rsi,QWORD PTR [rip+0x1363d69]        # 3b0d3e0 <GameCore::Cache::Player::Treasury::GetTotalMaintenanceToolTip() const+0x131c480>
    0x27a9677: xor    edx,edx
    0x27a9679: jmp    1e7fbc0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9670);
}

// XP2 pending 0x27a9680
int32_t IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a9680: mov    rsi,QWORD PTR [rip+0x1368461]        # 3b11ae8 <GameCore::Cache::Player::Treasury::GetBuildingMaintenance() const+0x1320b68>
    0x27a9687: xor    edx,edx
    0x27a9689: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9680);
}

// XP2 pending 0x27a9690
int32_t IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a9690: mov    rsi,QWORD PTR [rip+0x136c581]        # 3b15c18 <GameCore::Cache::Player::Treasury::GetDistrictMaintenance() const+0x1324c88>
    0x27a9697: xor    edx,edx
    0x27a9699: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a9690);
}

// XP2 pending 0x27a96a0
int32_t IPlayerTreasury::lGetUnitMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a96a0: mov    rsi,QWORD PTR [rip+0x13781b1]        # 3b21858 <GameCore::Cache::Player::Treasury::GetUnitMaintenance() const+0x13308b8>
    0x27a96a7: xor    edx,edx
    0x27a96a9: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a96a0);
}

// XP2 pending 0x27a96b0
int32_t IPlayerTreasury::lGetMaintDiscountPerUnit(lua_State * L) {
    /* XP2 assembly
    0x27a96b0: mov    rsi,QWORD PTR [rip+0x1370359]        # 3b19a10 <GameCore::Cache::Player::Treasury::GetMaintDiscountPerUnit() const+0x1328a60>
    0x27a96b7: xor    edx,edx
    0x27a96b9: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a96b0);
}

// XP2 pending 0x27a96c0
int32_t IPlayerTreasury::lGetWMDMaintenance(lua_State * L) {
    /* XP2 assembly
    0x27a96c0: mov    rsi,QWORD PTR [rip+0x1376711]        # 3b1fdd8 <GameCore::Cache::Player::Treasury::GetWMDMaintenance() const+0x132ee18>
    0x27a96c7: xor    edx,edx
    0x27a96c9: jmp    1f66050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Treasury::*)() const)@plt>
    */
    xp2::unimplemented(0x27a96c0);
}

// Linux XP2 RVA 0x279e970
const char* IPlayerTreasury::GetTypeName() { return "CachePlayerTreasury"; }

// Linux XP2 RVA 0x27a9370
void IPlayerTreasury::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
