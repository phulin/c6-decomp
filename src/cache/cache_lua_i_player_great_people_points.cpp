
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerGreatPeoplePoints
// XP2 pending 0x27a4cb0
GameCore::Cache::Lua::IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints() {
    /* XP2 assembly
    0x27a4cb0: mov    rax,QWORD PTR [rip+0x1371609]        # 3b162c0 <vtable for GameCore::Cache::Lua::IPlayerGreatPeoplePoints+0x5f160>
    0x27a4cb7: add    rax,0x10
    0x27a4cbb: mov    QWORD PTR [rdi],rax
    0x27a4cbe: ret
    */
    throw "TODO: reconstruct 0x27a4cb0";
}
// XP2 pending 0x27a4bc0
void GameCore::Cache::Lua::IPlayerGreatPeoplePoints::Register(lua_State * L) {
    /* XP2 assembly
    0x27a4bc0: push   r14
    0x27a4bc2: push   rbx
    0x27a4bc3: push   rax
    0x27a4bc4: mov    r14,QWORD PTR [rip+0x136f67d]        # 3b14248 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::ms_pkInitializer-0xeea28>
    0x27a4bcb: cmp    QWORD PTR [r14],0x0
    0x27a4bcf: je     27a4bd9
    0x27a4bd1: add    rsp,0x8
    0x27a4bd5: pop    rbx
    0x27a4bd6: pop    r14
    0x27a4bd8: ret
    0x27a4bd9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a4bde: lea    rdx,[rip+0x76c8d2]        # 2f114b7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0x57>
    0x27a4be5: mov    edi,0x8
    0x27a4bea: mov    ecx,0x1b
    0x27a4bef: mov    r8d,0x33
    0x27a4bf5: xor    r9d,r9d
    0x27a4bf8: mov    esi,eax
    0x27a4bfa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a4bff: mov    rbx,rax
    0x27a4c02: mov    QWORD PTR [rbx],0x0
    0x27a4c09: mov    rdi,rbx
    0x27a4c0c: call   1f06360 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints()@plt>
    0x27a4c11: mov    rdi,QWORD PTR [r14]
    0x27a4c14: mov    QWORD PTR [r14],rbx
    0x27a4c17: test   rdi,rdi
    0x27a4c1a: je     27a4bd1
    0x27a4c1c: add    rsp,0x8
    0x27a4c20: pop    rbx
    0x27a4c21: pop    r14
    0x27a4c23: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a4bc0";
}
// XP2 pending 0x27a4c40
void GameCore::Cache::Lua::IPlayerGreatPeoplePoints::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a4c40: push   rbp
    0x27a4c41: push   rbx
    0x27a4c42: push   rax
    0x27a4c43: mov    ebp,edx
    0x27a4c45: mov    rbx,rsi
    0x27a4c48: mov    rsi,QWORD PTR [rip+0x13772d1]        # 3b1bf20 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State*)+0x1377250>
    0x27a4c4f: lea    rcx,[rip+0x76c8c6]        # 2f1151c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xbc>
    0x27a4c56: xor    edx,edx
    0x27a4c58: xor    r8d,r8d
    0x27a4c5b: mov    rdi,rbx
    0x27a4c5e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a4c63: lea    rdx,[rip+0x76c8b3]        # 2f1151d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xbd>
    0x27a4c6a: mov    rdi,rbx
    0x27a4c6d: mov    esi,ebp
    0x27a4c6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a4c74: mov    rsi,QWORD PTR [rip+0x1365b75]        # 3b0a7f0 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::lGetPointsPerTurn(lua_State*)+0x1365b10>
    0x27a4c7b: lea    rcx,[rip+0x76c8aa]        # 2f1152c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xcc>
    0x27a4c82: xor    edx,edx
    0x27a4c84: xor    r8d,r8d
    0x27a4c87: mov    rdi,rbx
    0x27a4c8a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a4c8f: lea    rdx,[rip+0x76c897]        # 2f1152d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>+0xcd>
    0x27a4c96: mov    rdi,rbx
    0x27a4c99: mov    esi,ebp
    0x27a4c9b: add    rsp,0x8
    0x27a4c9f: pop    rbx
    0x27a4ca0: pop    rbp
    0x27a4ca1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a4c40";
}
// XP2 pending 0x27a4c30
void GameCore::Cache::Lua::IPlayerGreatPeoplePoints::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a4c30: jmp    1f74800 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a4c30";
}
// XP2 pending 0x279e9a0
const char * GameCore::Cache::Lua::IPlayerGreatPeoplePoints::GetTypeName() {
    /* XP2 assembly
    0x279e9a0: lea    rax,[rip+0x771909]        # 2f102b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2f0>
    0x279e9a7: ret
    */
    throw "TODO: reconstruct 0x279e9a0";
}
// XP2 pending 0x27a4cd0
int32 GameCore::Cache::Lua::IPlayerGreatPeoplePoints::lGetPointsTotal(lua_State * L) {
    /* XP2 assembly
    0x27a4cd0: mov    rsi,QWORD PTR [rip+0x136e791]        # 3b13468 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes) const+0x1338528>
    0x27a4cd7: xor    edx,edx
    0x27a4cd9: jmp    1e46de0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a4cd0";
}
// XP2 pending 0x27a4ce0
int32 GameCore::Cache::Lua::IPlayerGreatPeoplePoints::lGetPointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x27a4ce0: mov    rsi,QWORD PTR [rip+0x13612f9]        # 3b05fe0 <GameCore::Cache::Player::GreatPeoplePoints::GetPointsPerTurn(GameCore::GreatPersonClassTypes) const+0x132b080>
    0x27a4ce7: xor    edx,edx
    0x27a4ce9: jmp    1e46de0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::BasicLuaMethod<FixedPointT<8u>, GameCore::GreatPersonClassTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a4ce0";
}
#endif // XP2 scaffold
