
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameDiplomacy
// XP2 pending 0x278bb40
GameCore::Cache::Lua::IGameDiplomacy::IGameDiplomacy() {
    /* XP2 assembly
    0x278bb40: mov    rax,QWORD PTR [rip+0x13895f9]        # 3b15140 <vtable for GameCore::Cache::Lua::IGameDiplomacy+0x5e8b0>
    0x278bb47: add    rax,0x10
    0x278bb4b: mov    QWORD PTR [rdi],rax
    0x278bb4e: ret
    */
    throw "TODO: reconstruct 0x278bb40";
}
// XP2 pending 0x278b9f0
void GameCore::Cache::Lua::IGameDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x278b9f0: push   r14
    0x278b9f2: push   rbx
    0x278b9f3: push   rax
    0x278b9f4: mov    r14,QWORD PTR [rip+0x1381165]        # 3b0cb60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::ms_pkInitializer-0xf6000>
    0x278b9fb: cmp    QWORD PTR [r14],0x0
    0x278b9ff: je     278ba09
    0x278ba01: add    rsp,0x8
    0x278ba05: pop    rbx
    0x278ba06: pop    r14
    0x278ba08: ret
    0x278ba09: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x278ba0e: lea    rdx,[rip+0x781a79]        # 2f0d48e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0x6e>
    0x278ba15: mov    edi,0x8
    0x278ba1a: mov    ecx,0x19
    0x278ba1f: mov    r8d,0x33
    0x278ba25: xor    r9d,r9d
    0x278ba28: mov    esi,eax
    0x278ba2a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x278ba2f: mov    rbx,rax
    0x278ba32: mov    QWORD PTR [rbx],0x0
    0x278ba39: mov    rdi,rbx
    0x278ba3c: call   1ef6ba0 <GameCore::Cache::Lua::IGameDiplomacy::IGameDiplomacy()@plt>
    0x278ba41: mov    rdi,QWORD PTR [r14]
    0x278ba44: mov    QWORD PTR [r14],rbx
    0x278ba47: test   rdi,rdi
    0x278ba4a: je     278ba01
    0x278ba4c: add    rsp,0x8
    0x278ba50: pop    rbx
    0x278ba51: pop    r14
    0x278ba53: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x278b9f0";
}
// XP2 pending 0x278ba70
void GameCore::Cache::Lua::IGameDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x278ba70: push   rbp
    0x278ba71: push   rbx
    0x278ba72: push   rax
    0x278ba73: mov    ebp,edx
    0x278ba75: mov    rbx,rsi
    0x278ba78: mov    rsi,QWORD PTR [rip+0x1380401]        # 3b0be80 <GameCore::Cache::Lua::IGameDiplomacy::lGetMinPeaceDuration(lua_State*)+0x13803a0>
    0x278ba7f: lea    rcx,[rip+0x781a63]        # 2f0d4e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0xc9>
    0x278ba86: xor    edx,edx
    0x278ba88: xor    r8d,r8d
    0x278ba8b: mov    rdi,rbx
    0x278ba8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278ba93: lea    rdx,[rip+0x781a50]        # 2f0d4ea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0xca>
    0x278ba9a: mov    rdi,rbx
    0x278ba9d: mov    esi,ebp
    0x278ba9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278baa4: mov    rsi,QWORD PTR [rip+0x137b6dd]        # 3b07188 <GameCore::Cache::Lua::IGameDiplomacy::lGetDenounceTimeLimit(lua_State*)+0x137b678>
    0x278baab: lea    rcx,[rip+0x781a4c]        # 2f0d4fe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0xde>
    0x278bab2: xor    edx,edx
    0x278bab4: xor    r8d,r8d
    0x278bab7: mov    rdi,rbx
    0x278baba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278babf: lea    rdx,[rip+0x781a39]        # 2f0d4ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>+0xdf>
    0x278bac6: mov    rdi,rbx
    0x278bac9: mov    esi,ebp
    0x278bacb: add    rsp,0x8
    0x278bacf: pop    rbx
    0x278bad0: pop    rbp
    0x278bad1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x278ba70";
}
// XP2 pending 0x278ba60
void GameCore::Cache::Lua::IGameDiplomacy::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278ba60: jmp    1f3c5e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278ba60";
}
// XP2 pending 0x278b260
const char * GameCore::Cache::Lua::IGameDiplomacy::GetTypeName() {
    /* XP2 assembly
    0x278b260: lea    rax,[rip+0x782108]        # 2f0d36f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x51f>
    0x278b267: ret
    */
    throw "TODO: reconstruct 0x278b260";
}
// XP2 pending 0x278bae0
int32 GameCore::Cache::Lua::IGameDiplomacy::lGetMinPeaceDuration(lua_State * L) {
    /* XP2 assembly
    0x278bae0: push   rbx
    0x278bae1: mov    rbx,rdi
    0x278bae4: mov    esi,0x1
    0x278bae9: mov    edx,0x1
    0x278baee: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x278baf3: mov    rdi,rax
    0x278baf6: call   1e157d0 <GameCore::Cache::Game::DiplomaticRelations::GetMinPeaceDuration()@plt>
    0x278bafb: mov    rdi,rbx
    0x278bafe: mov    esi,eax
    0x278bb00: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278bb05: mov    eax,0x1
    0x278bb0a: pop    rbx
    0x278bb0b: ret
    */
    throw "TODO: reconstruct 0x278bae0";
}
// XP2 pending 0x278bb10
int32 GameCore::Cache::Lua::IGameDiplomacy::lGetDenounceTimeLimit(lua_State * L) {
    /* XP2 assembly
    0x278bb10: push   rbx
    0x278bb11: mov    rbx,rdi
    0x278bb14: mov    esi,0x1
    0x278bb19: mov    edx,0x1
    0x278bb1e: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x278bb23: mov    rdi,rax
    0x278bb26: call   1ee2db0 <GameCore::Cache::Game::DiplomaticRelations::GetDenounceTimeLimit()@plt>
    0x278bb2b: mov    rdi,rbx
    0x278bb2e: mov    esi,eax
    0x278bb30: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278bb35: mov    eax,0x1
    0x278bb3a: pop    rbx
    0x278bb3b: ret
    */
    throw "TODO: reconstruct 0x278bb10";
}
#endif // XP2 scaffold
