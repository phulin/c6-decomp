
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerTreasury
// XP2 pending 0x2cddb50
void GameCore::Lua::IPlayerTreasury::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cddb50: push   rbp
    0x2cddb51: push   rbx
    0x2cddb52: push   rax
    0x2cddb53: mov    ebp,esi
    0x2cddb55: mov    rbx,rdi
    0x2cddb58: mov    rsi,QWORD PTR [rip+0xe282b1]        # 3b05e10 <GameCore::Lua::IPlayerTreasury::lGetGoldYield(lua_State*)+0xe28070>
    0x2cddb5f: lea    rcx,[rip+0x234c25]        # 2f1278b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xab>
    0x2cddb66: xor    edx,edx
    0x2cddb68: xor    r8d,r8d
    0x2cddb6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddb70: lea    rdx,[rip+0x234c15]        # 2f1278c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xac>
    0x2cddb77: mov    rdi,rbx
    0x2cddb7a: mov    esi,ebp
    0x2cddb7c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddb81: mov    rsi,QWORD PTR [rip+0xe362c8]        # 3b13e50 <GameCore::Lua::IPlayerTreasury::lGetGoldBalance(lua_State*)+0xe360a0>
    0x2cddb88: lea    rcx,[rip+0x234c1f]        # 2f127ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xce>
    0x2cddb8f: xor    edx,edx
    0x2cddb91: xor    r8d,r8d
    0x2cddb94: mov    rdi,rbx
    0x2cddb97: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddb9c: lea    rdx,[rip+0x234c0c]        # 2f127af <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xcf>
    0x2cddba3: mov    rdi,rbx
    0x2cddba6: mov    esi,ebp
    0x2cddba8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddbad: mov    rsi,QWORD PTR [rip+0xe373fc]        # 3b14fb0 <GameCore::Lua::IPlayerTreasury::lSetGoldBalance(lua_State*)+0xe371f0>
    0x2cddbb4: lea    rcx,[rip+0x2a4d8a]        # 2f82945 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x45>
    0x2cddbbb: xor    edx,edx
    0x2cddbbd: xor    r8d,r8d
    0x2cddbc0: mov    rdi,rbx
    0x2cddbc3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddbc8: lea    rdx,[rip+0x2a4d77]        # 2f82946 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x46>
    0x2cddbcf: mov    rdi,rbx
    0x2cddbd2: mov    esi,ebp
    0x2cddbd4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddbd9: mov    rsi,QWORD PTR [rip+0xe320e8]        # 3b0fcc8 <GameCore::Lua::IPlayerTreasury::lChangeGoldBalance(lua_State*)+0xe31ef8>
    0x2cddbe0: lea    rcx,[rip+0x2a4d6e]        # 2f82955 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x55>
    0x2cddbe7: xor    edx,edx
    0x2cddbe9: xor    r8d,r8d
    0x2cddbec: mov    rdi,rbx
    0x2cddbef: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddbf4: lea    rdx,[rip+0x2a4d5b]        # 2f82956 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x56>
    0x2cddbfb: mov    rdi,rbx
    0x2cddbfe: mov    esi,ebp
    0x2cddc00: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddc05: mov    rsi,QWORD PTR [rip+0xe3f2bc]        # 3b1cec8 <GameCore::Lua::IPlayerTreasury::lChangeGoldBalanceByPercentage(lua_State*)+0xe3f1a8>
    0x2cddc0c: lea    rcx,[rip+0x2a4d55]        # 2f82968 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x68>
    0x2cddc13: xor    edx,edx
    0x2cddc15: xor    r8d,r8d
    0x2cddc18: mov    rdi,rbx
    0x2cddc1b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddc20: lea    rdx,[rip+0x2a4d42]        # 2f82969 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x69>
    0x2cddc27: mov    rdi,rbx
    0x2cddc2a: mov    esi,ebp
    0x2cddc2c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddc31: mov    rsi,QWORD PTR [rip+0xe34c18]        # 3b12850 <GameCore::Lua::IPlayerTreasury::lGetTotalMaintenance(lua_State*)+0xe34a70>
    0x2cddc38: lea    rcx,[rip+0x234b7f]        # 2f127be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xde>
    0x2cddc3f: xor    edx,edx
    0x2cddc41: xor    r8d,r8d
    0x2cddc44: mov    rdi,rbx
    0x2cddc47: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddc4c: lea    rdx,[rip+0x234b6c]        # 2f127bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0xdf>
    0x2cddc53: mov    rdi,rbx
    0x2cddc56: mov    esi,ebp
    0x2cddc58: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddc5d: mov    rsi,QWORD PTR [rip+0xe3a5b4]        # 3b18218 <GameCore::Lua::IPlayerTreasury::lGetBuildingMaintenance(lua_State*)+0xe3a428>
    0x2cddc64: lea    rcx,[rip+0x22c9ce]        # 2f0a639 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1d9>
    0x2cddc6b: xor    edx,edx
    0x2cddc6d: xor    r8d,r8d
    0x2cddc70: mov    rdi,rbx
    0x2cddc73: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddc78: lea    rdx,[rip+0x22c9bb]        # 2f0a63a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1da>
    0x2cddc7f: mov    rdi,rbx
    0x2cddc82: mov    esi,ebp
    0x2cddc84: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddc89: mov    rsi,QWORD PTR [rip+0xe42ca0]        # 3b20930 <GameCore::Lua::IPlayerTreasury::lGetDistrictMaintenance(lua_State*)+0xe42b30>
    0x2cddc90: lea    rcx,[rip+0x234b58]        # 2f127ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x10f>
    0x2cddc97: xor    edx,edx
    0x2cddc99: xor    r8d,r8d
    0x2cddc9c: mov    rdi,rbx
    0x2cddc9f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddca4: lea    rdx,[rip+0x234b45]        # 2f127f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x110>
    0x2cddcab: mov    rdi,rbx
    0x2cddcae: mov    esi,ebp
    0x2cddcb0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddcb5: mov    rsi,QWORD PTR [rip+0xe354ec]        # 3b131a8 <GameCore::Lua::IPlayerTreasury::lGetUnitMaintenance(lua_State*)+0xe35398>
    0x2cddcbc: lea    rcx,[rip+0x234b44]        # 2f12807 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x127>
    0x2cddcc3: xor    edx,edx
    0x2cddcc5: xor    r8d,r8d
    0x2cddcc8: mov    rdi,rbx
    0x2cddccb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddcd0: lea    rdx,[rip+0x234b31]        # 2f12808 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x128>
    0x2cddcd7: mov    rdi,rbx
    0x2cddcda: mov    esi,ebp
    0x2cddcdc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cddce1: mov    rsi,QWORD PTR [rip+0xe430a8]        # 3b20d90 <GameCore::Lua::IPlayerTreasury::lGetWMDMaintenance(lua_State*)+0xe42f70>
    0x2cddce8: lea    rcx,[rip+0x234b45]        # 2f12834 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x154>
    0x2cddcef: xor    edx,edx
    0x2cddcf1: xor    r8d,r8d
    0x2cddcf4: mov    rdi,rbx
    0x2cddcf7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cddcfc: lea    rdx,[rip+0x234b32]        # 2f12835 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>+0x155>
    0x2cddd03: mov    rdi,rbx
    0x2cddd06: mov    esi,ebp
    0x2cddd08: add    rsp,0x8
    0x2cddd0c: pop    rbx
    0x2cddd0d: pop    rbp
    0x2cddd0e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cddb50";
}
// XP2 pending 0x2cddd90
void GameCore::Lua::IPlayerTreasury::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cddd90: jmp    1f14690 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cddd90";
}
// XP2 pending 0x2cd6250
const char * GameCore::Lua::IPlayerTreasury::GetTypeName() {
    /* XP2 assembly
    0x2cd6250: lea    rax,[rip+0x23a023]        # 2f1027a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2ba>
    0x2cd6257: ret
    */
    throw "TODO: reconstruct 0x2cd6250";
}
// XP2 pending 0x2cddda0
int32 GameCore::Lua::IPlayerTreasury::lGetGoldYield(lua_State * L) {
    /* XP2 assembly
    0x2cddda0: mov    rsi,QWORD PTR [rip+0xe40299]        # 3b1e040 <GameCore::Player::Treasury::GetGoldYield() const+0xf841b0>
    0x2cddda7: xor    edx,edx
    0x2cddda9: jmp    1f87500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cddda0";
}
// XP2 pending 0x2cdddb0
int32 GameCore::Lua::IPlayerTreasury::lGetGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdddb0: mov    rsi,QWORD PTR [rip+0xe30d89]        # 3b0eb40 <GameCore::Player::Treasury::GetGoldBalance() const+0x1a9f440>
    0x2cdddb7: xor    edx,edx
    0x2cdddb9: jmp    1f87500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdddb0";
}
// XP2 pending 0x2cdddc0
int32 GameCore::Lua::IPlayerTreasury::lSetGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdddc0: mov    rsi,QWORD PTR [rip+0xe2a6f9]        # 3b084c0 <GameCore::Player::Treasury::SetGoldBalance(FixedPointT<8u>)+0xf6e120>
    0x2cdddc7: xor    edx,edx
    0x2cdddc9: jmp    1f3bc80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Treasury::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cdddc0";
}
// XP2 pending 0x2cdddd0
int32 GameCore::Lua::IPlayerTreasury::lChangeGoldBalance(lua_State * L) {
    /* XP2 assembly
    0x2cdddd0: mov    rsi,QWORD PTR [rip+0xe331c9]        # 3b10fa0 <GameCore::Player::Treasury::ChangeGoldBalance(FixedPointT<8u>)+0xf76d60>
    0x2cdddd7: xor    edx,edx
    0x2cdddd9: jmp    1f3bc80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, void (GameCore::Player::Treasury::*)(FixedPointT<8u>))@plt>
    */
    throw "TODO: reconstruct 0x2cdddd0";
}
// XP2 pending 0x2cddd20
int32 GameCore::Lua::IPlayerTreasury::lChangeGoldBalanceByPercentage(lua_State * L) {
    /* XP2 assembly
    0x2cddd20: push   r15
    0x2cddd22: push   r14
    0x2cddd24: push   rbx
    0x2cddd25: sub    rsp,0x10
    0x2cddd29: mov    rbx,rdi
    0x2cddd2c: mov    esi,0x1
    0x2cddd31: mov    edx,0x1
    0x2cddd36: call   1e70fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::GetInstance(lua_State*, int, bool)@plt>
    0x2cddd3b: mov    r14,rax
    0x2cddd3e: test   r14,r14
    0x2cddd41: je     2cddd78
    0x2cddd43: mov    esi,0x2
    0x2cddd48: mov    rdi,rbx
    0x2cddd4b: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cddd50: lea    r15,[rsp+0x8]
    0x2cddd55: mov    rdi,r15
    0x2cddd58: mov    esi,eax
    0x2cddd5a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cddd5f: mov    rbx,rsp
    0x2cddd62: mov    rdi,rbx
    0x2cddd65: mov    rsi,r15
    0x2cddd68: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2cddd6d: mov    rdi,r14
    0x2cddd70: mov    rsi,rbx
    0x2cddd73: call   1f444c0 <GameCore::Player::Treasury::MultiplyGoldBalance(FixedPointT<8u>)@plt>
    0x2cddd78: xor    eax,eax
    0x2cddd7a: add    rsp,0x10
    0x2cddd7e: pop    rbx
    0x2cddd7f: pop    r14
    0x2cddd81: pop    r15
    0x2cddd83: ret
    */
    throw "TODO: reconstruct 0x2cddd20";
}
// XP2 pending 0x2cddde0
int32 GameCore::Lua::IPlayerTreasury::lGetTotalMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cddde0: mov    rsi,QWORD PTR [rip+0xe31731]        # 3b0f518 <GameCore::Player::Treasury::GetTotalMaintenance() const+0xf754a8>
    0x2cddde7: xor    edx,edx
    0x2cddde9: jmp    1f87500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cddde0";
}
// XP2 pending 0x2cdddf0
int32 GameCore::Lua::IPlayerTreasury::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdddf0: mov    rsi,QWORD PTR [rip+0xe3be81]        # 3b19c78 <GameCore::Player::Treasury::GetBuildingMaintenance() const+0xf7db58>
    0x2cdddf7: xor    edx,edx
    0x2cdddf9: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdddf0";
}
// XP2 pending 0x2cdde00
int32 GameCore::Lua::IPlayerTreasury::lGetDistrictMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde00: mov    rsi,QWORD PTR [rip+0xe2f719]        # 3b0d520 <GameCore::Player::Treasury::GetDistrictMaintenance() const+0xf71270>
    0x2cdde07: xor    edx,edx
    0x2cdde09: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdde00";
}
// XP2 pending 0x2cdde10
int32 GameCore::Lua::IPlayerTreasury::lGetUnitMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde10: mov    rsi,QWORD PTR [rip+0xe2dd21]        # 3b0bb38 <GameCore::Player::Treasury::GetUnitMaintenance() const+0xf6f828>
    0x2cdde17: xor    edx,edx
    0x2cdde19: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdde10";
}
// XP2 pending 0x2cdde20
int32 GameCore::Lua::IPlayerTreasury::lGetWMDMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2cdde20: mov    rsi,QWORD PTR [rip+0xe2de11]        # 3b0bc38 <GameCore::Player::Treasury::GetWMDMaintenance() const+0xf6f8c8>
    0x2cdde27: xor    edx,edx
    0x2cdde29: jmp    1f12060 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Treasury::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdde20";
}
#endif // XP2 scaffold
