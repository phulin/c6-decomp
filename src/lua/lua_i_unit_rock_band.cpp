
#if 0 // XP2 scaffold
// GameCore::Lua::IUnitRockBand
// XP2 pending 0x2ce65a0
void GameCore::Lua::IUnitRockBand::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ce65a0: push   rbp
    0x2ce65a1: push   rbx
    0x2ce65a2: push   rax
    0x2ce65a3: mov    ebp,esi
    0x2ce65a5: mov    rbx,rdi
    0x2ce65a8: mov    rsi,QWORD PTR [rip+0xe3b3a9]        # 3b21958 <GameCore::Lua::IUnitRockBand::lGetLevel(lua_State*)+0xe3b2e8>
    0x2ce65af: lea    rcx,[rip+0x22d8de]        # 2f13e94 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xe4>
    0x2ce65b6: xor    edx,edx
    0x2ce65b8: xor    r8d,r8d
    0x2ce65bb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce65c0: lea    rdx,[rip+0x22d8ce]        # 2f13e95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xe5>
    0x2ce65c7: mov    rdi,rbx
    0x2ce65ca: mov    esi,ebp
    0x2ce65cc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce65d1: mov    rsi,QWORD PTR [rip+0xe28720]        # 3b0ecf8 <GameCore::Lua::IUnitRockBand::lGetAlbumSales(lua_State*)+0xe28678>
    0x2ce65d8: lea    rcx,[rip+0x22df5f]        # 2f1453e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x7e>
    0x2ce65df: xor    edx,edx
    0x2ce65e1: xor    r8d,r8d
    0x2ce65e4: mov    rdi,rbx
    0x2ce65e7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce65ec: lea    rdx,[rip+0x22df4c]        # 2f1453f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x7f>
    0x2ce65f3: mov    rdi,rbx
    0x2ce65f6: mov    esi,ebp
    0x2ce65f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce65fd: mov    rsi,QWORD PTR [rip+0xe2d3ac]        # 3b139b0 <GameCore::Lua::IUnitRockBand::lIsMaxLevel(lua_State*)+0xe2d320>
    0x2ce6604: lea    rcx,[rip+0x22df16]        # 2f14521 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x61>
    0x2ce660b: xor    edx,edx
    0x2ce660d: xor    r8d,r8d
    0x2ce6610: mov    rdi,rbx
    0x2ce6613: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce6618: lea    rdx,[rip+0x22df03]        # 2f14522 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x62>
    0x2ce661f: mov    rdi,rbx
    0x2ce6622: mov    esi,ebp
    0x2ce6624: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ce6629: mov    rsi,QWORD PTR [rip+0xe37db8]        # 3b1e3e8 <GameCore::Lua::IUnitRockBand::lIsMaxPromotions(lua_State*)+0xe37d48>
    0x2ce6630: lea    rcx,[rip+0x22def6]        # 2f1452d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x6d>
    0x2ce6637: xor    edx,edx
    0x2ce6639: xor    r8d,r8d
    0x2ce663c: mov    rdi,rbx
    0x2ce663f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce6644: lea    rdx,[rip+0x22dee3]        # 2f1452e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x6e>
    0x2ce664b: mov    rdi,rbx
    0x2ce664e: mov    esi,ebp
    0x2ce6650: add    rsp,0x8
    0x2ce6654: pop    rbx
    0x2ce6655: pop    rbp
    0x2ce6656: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ce65a0";
}
// XP2 pending 0x2ce6660
void GameCore::Lua::IUnitRockBand::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ce6660: jmp    1f07810 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ce6660";
}
// XP2 pending 0x2ce67f0
const char * GameCore::Lua::IUnitRockBand::GetTypeName() {
    /* XP2 assembly
    0x2ce67f0: lea    rax,[rip+0x29c701]        # 2f82ef8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x5f8>
    0x2ce67f7: ret
    */
    throw "TODO: reconstruct 0x2ce67f0";
}
// XP2 pending 0x2ce6670
int32 GameCore::Lua::IUnitRockBand::lGetLevel(lua_State * L) {
    /* XP2 assembly
    0x2ce6670: mov    rsi,QWORD PTR [rip+0xe23901]        # 3b09f78 <GameCore::Unit::RockBand::GetLevel() const+0x1301de8>
    0x2ce6677: xor    edx,edx
    0x2ce6679: jmp    1f2a3a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6670";
}
// XP2 pending 0x2ce6680
int32 GameCore::Lua::IUnitRockBand::lGetAlbumSales(lua_State * L) {
    /* XP2 assembly
    0x2ce6680: mov    rsi,QWORD PTR [rip+0xe233e1]        # 3b09a68 <GameCore::Unit::RockBand::GetAlbumSales() const+0xec4838>
    0x2ce6687: xor    edx,edx
    0x2ce6689: jmp    1f2a3a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6680";
}
// XP2 pending 0x2ce6690
int32 GameCore::Lua::IUnitRockBand::lIsMaxLevel(lua_State * L) {
    /* XP2 assembly
    0x2ce6690: mov    rsi,QWORD PTR [rip+0xe34a19]        # 3b1b0b0 <GameCore::Unit::RockBand::IsMaxLevel() const+0x1312f10>
    0x2ce6697: xor    edx,edx
    0x2ce6699: jmp    1e25450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce6690";
}
// XP2 pending 0x2ce66a0
int32 GameCore::Lua::IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    /* XP2 assembly
    0x2ce66a0: mov    rsi,QWORD PTR [rip+0xe25291]        # 3b0b938 <GameCore::Unit::RockBand::IsMaxPromotions() const+0x1303788>
    0x2ce66a7: xor    edx,edx
    0x2ce66a9: jmp    1e25450 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ce66a0";
}
#endif // XP2 scaffold
