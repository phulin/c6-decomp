
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerGreatPeoplePoints
// XP2 pending 0x2cda0d0
void GameCore::Lua::IPlayerGreatPeoplePoints::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cda0d0: push   rbp
    0x2cda0d1: push   rbx
    0x2cda0d2: push   rax
    0x2cda0d3: mov    ebp,esi
    0x2cda0d5: mov    rbx,rdi
    0x2cda0d8: mov    rsi,QWORD PTR [rip+0xe37fc1]        # 3b120a0 <GameCore::Lua::IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State*)+0xe37e10>
    0x2cda0df: lea    rcx,[rip+0x237436]        # 2f1151c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xbc>
    0x2cda0e6: xor    edx,edx
    0x2cda0e8: xor    r8d,r8d
    0x2cda0eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda0f0: lea    rdx,[rip+0x237426]        # 2f1151d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xbd>
    0x2cda0f7: mov    rdi,rbx
    0x2cda0fa: mov    esi,ebp
    0x2cda0fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda101: mov    rsi,QWORD PTR [rip+0xe3b438]        # 3b15540 <GameCore::Lua::IPlayerGreatPeoplePoints::lSetPointsTotal(lua_State*)+0xe3b3b0>
    0x2cda108: lea    rcx,[rip+0x2a811e]        # 2f8222d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x4d>
    0x2cda10f: xor    edx,edx
    0x2cda111: xor    r8d,r8d
    0x2cda114: mov    rdi,rbx
    0x2cda117: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda11c: lea    rdx,[rip+0x2a810b]        # 2f8222e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x4e>
    0x2cda123: mov    rdi,rbx
    0x2cda126: mov    esi,ebp
    0x2cda128: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda12d: mov    rsi,QWORD PTR [rip+0xe35e54]        # 3b0ff88 <GameCore::Lua::IPlayerGreatPeoplePoints::lChangePointsTotal(lua_State*)+0xe35d68>
    0x2cda134: lea    rcx,[rip+0x2a8102]        # 2f8223d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x5d>
    0x2cda13b: xor    edx,edx
    0x2cda13d: xor    r8d,r8d
    0x2cda140: mov    rdi,rbx
    0x2cda143: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda148: lea    rdx,[rip+0x2a80ef]        # 2f8223e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x5e>
    0x2cda14f: mov    rdi,rbx
    0x2cda152: mov    esi,ebp
    0x2cda154: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cda159: mov    rsi,QWORD PTR [rip+0xe40618]        # 3b1a778 <GameCore::Lua::IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State*)+0xe404d8>
    0x2cda160: lea    rcx,[rip+0x2a80e9]        # 2f82250 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x70>
    0x2cda167: xor    edx,edx
    0x2cda169: xor    r8d,r8d
    0x2cda16c: mov    rdi,rbx
    0x2cda16f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cda174: lea    rdx,[rip+0x2a80d6]        # 2f82251 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>+0x71>
    0x2cda17b: mov    rdi,rbx
    0x2cda17e: mov    esi,ebp
    0x2cda180: add    rsp,0x8
    0x2cda184: pop    rbx
    0x2cda185: pop    rbp
    0x2cda186: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cda0d0";
}
// XP2 pending 0x2cda280
void GameCore::Lua::IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cda280: jmp    1f194c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cda280";
}
// XP2 pending 0x2cd62b0
const char * GameCore::Lua::IPlayerGreatPeoplePoints::GetTypeName() {
    /* XP2 assembly
    0x2cd62b0: lea    rax,[rip+0x239ffe]        # 2f102b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2f5>
    0x2cd62b7: ret
    */
    throw "TODO: reconstruct 0x2cd62b0";
}
// XP2 pending 0x2cda290
int32 GameCore::Lua::IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    /* XP2 assembly
    0x2cda290: mov    rsi,QWORD PTR [rip+0xe447b1]        # 3b1ea48 <GameCore::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const+0x100c658>
    0x2cda297: xor    edx,edx
    0x2cda299: jmp    1f59650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cda290";
}
// XP2 pending 0x2cda190
int32 GameCore::Lua::IPlayerGreatPeoplePoints::lSetPointsTotal(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cda190";
}
// XP2 pending 0x2cda220
int32 GameCore::Lua::IPlayerGreatPeoplePoints::lChangePointsTotal(lua_State * L) {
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
    throw "TODO: reconstruct 0x2cda220";
}
// XP2 pending 0x2cda2a0
int32 GameCore::Lua::IPlayerGreatPeoplePoints::lCalculatePointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2cda2a0: mov    rsi,QWORD PTR [rip+0xe418b1]        # 3b1bb58 <GameCore::Player::GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes)+0x1009ea8>
    0x2cda2a7: xor    edx,edx
    0x2cda2a9: jmp    1efb500 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cda2a0";
}
#endif // XP2 scaffold
