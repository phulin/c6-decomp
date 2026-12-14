
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints
// XP2 pending 0x280f630
GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints() {
    /* XP2 assembly
    0x280f630: push   rbx
    0x280f631: mov    rbx,rdi
    0x280f634: call   1f06360 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints()@plt>
    0x280f639: mov    rax,QWORD PTR [rip+0x1309620]        # 3b18c60 <vtable for GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints+0x60130>
    0x280f640: add    rax,0x10
    0x280f644: mov    QWORD PTR [rbx],rax
    0x280f647: pop    rbx
    0x280f648: ret
    */
    throw "TODO: reconstruct 0x280f630";
}
// XP2 pending 0x280f580
void GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::Register(lua_State * L) {
    /* XP2 assembly
    0x280f580: push   r14
    0x280f582: push   rbx
    0x280f583: push   rax
    0x280f584: mov    r14,QWORD PTR [rip+0x1304cbd]        # 3b14248 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::ms_pkInitializer-0xeea28>
    0x280f58b: cmp    QWORD PTR [r14],0x0
    0x280f58f: je     280f599
    0x280f591: add    rsp,0x8
    0x280f595: pop    rbx
    0x280f596: pop    r14
    0x280f598: ret
    0x280f599: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280f59e: lea    rdx,[rip+0x7070a7]        # 2f1664c <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerDiplomacy+0x2c>
    0x280f5a5: mov    edi,0x8
    0x280f5aa: mov    ecx,0x13
    0x280f5af: mov    r8d,0x33
    0x280f5b5: xor    r9d,r9d
    0x280f5b8: mov    esi,eax
    0x280f5ba: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280f5bf: mov    rbx,rax
    0x280f5c2: mov    QWORD PTR [rbx],0x0
    0x280f5c9: mov    rdi,rbx
    0x280f5cc: call   1fb5840 <GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::IPlayerGreatPeoplePoints()@plt>
    0x280f5d1: mov    rdi,QWORD PTR [r14]
    0x280f5d4: mov    QWORD PTR [r14],rbx
    0x280f5d7: test   rdi,rdi
    0x280f5da: je     280f591
    0x280f5dc: add    rsp,0x8
    0x280f5e0: pop    rbx
    0x280f5e1: pop    r14
    0x280f5e3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280f580";
}
// XP2 pending 0x280f5f0
void GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280f5f0: push   rbp
    0x280f5f1: push   rbx
    0x280f5f2: push   rax
    0x280f5f3: mov    ebp,edx
    0x280f5f5: mov    rbx,rsi
    0x280f5f8: call   1e76810 <GameCore::Cache::Lua::IPlayerGreatPeoplePoints::PushMethods(lua_State*, int)@plt>
    0x280f5fd: mov    rsi,QWORD PTR [rip+0x130ec8c]        # 3b1e290 <GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State*)+0x130ec40>
    0x280f604: lea    rcx,[rip+0x7070a9]        # 2f166b4 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerDiplomacy+0x94>
    0x280f60b: xor    edx,edx
    0x280f60d: xor    r8d,r8d
    0x280f610: mov    rdi,rbx
    0x280f613: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f618: lea    rdx,[rip+0x707096]        # 2f166b5 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerDiplomacy+0x95>
    0x280f61f: mov    rdi,rbx
    0x280f622: mov    esi,ebp
    0x280f624: add    rsp,0x8
    0x280f628: pop    rbx
    0x280f629: pop    rbp
    0x280f62a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280f5f0";
}
// XP2 pending 0x280f650
int32 GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State * L) {
    /* XP2 assembly
    0x280f650: mov    rsi,QWORD PTR [rip+0x1302971]        # 3b11fc8 <GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes) const+0x1337048>
    0x280f657: xor    edx,edx
    0x280f659: jmp    1edc3f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>::BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State*, bool (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f650";
}
#endif // XP2 scaffold
