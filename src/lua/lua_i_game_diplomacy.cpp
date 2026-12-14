
#if 0 // XP2 scaffold
// GameCore::Lua::IGameDiplomacy
// XP2 pending 0x2cb7990
GameCore::Lua::IGameDiplomacy::IGameDiplomacy() {
    /* XP2 assembly
    0x2cb7990: mov    rax,QWORD PTR [rip+0xe4fa79]        # 3b07410 <vtable for GameCore::Lua::IGameDiplomacy+0x14480>
    0x2cb7997: add    rax,0x10
    0x2cb799b: mov    QWORD PTR [rdi],rax
    0x2cb799e: ret
    */
    throw "TODO: reconstruct 0x2cb7990";
}
// XP2 pending 0x2cb78d0
void GameCore::Lua::IGameDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x2cb78d0: push   r14
    0x2cb78d2: push   rbx
    0x2cb78d3: push   rax
    0x2cb78d4: mov    r14,QWORD PTR [rip+0xe65fcd]        # 3b1d8a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::ms_pkInitializer-0xe9870>
    0x2cb78db: cmp    QWORD PTR [r14],0x0
    0x2cb78df: je     2cb78e9
    0x2cb78e1: add    rsp,0x8
    0x2cb78e5: pop    rbx
    0x2cb78e6: pop    r14
    0x2cb78e8: ret
    0x2cb78e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cb78ee: lea    rdx,[rip+0x2c7c81]        # 2f7f576 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x5b6>
    0x2cb78f5: mov    edi,0x8
    0x2cb78fa: mov    ecx,0x1a
    0x2cb78ff: mov    r8d,0x33
    0x2cb7905: xor    r9d,r9d
    0x2cb7908: mov    esi,eax
    0x2cb790a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cb790f: mov    rbx,rax
    0x2cb7912: mov    QWORD PTR [rbx],0x0
    0x2cb7919: mov    rdi,rbx
    0x2cb791c: call   1f5a150 <GameCore::Lua::IGameDiplomacy::IGameDiplomacy()@plt>
    0x2cb7921: mov    rdi,QWORD PTR [r14]
    0x2cb7924: mov    QWORD PTR [r14],rbx
    0x2cb7927: test   rdi,rdi
    0x2cb792a: je     2cb78e1
    0x2cb792c: add    rsp,0x8
    0x2cb7930: pop    rbx
    0x2cb7931: pop    r14
    0x2cb7933: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cb78d0";
}
// XP2 pending 0x2cb7950
void GameCore::Lua::IGameDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cb7950: push   rbp
    0x2cb7951: push   rbx
    0x2cb7952: push   rax
    0x2cb7953: mov    ebp,edx
    0x2cb7955: mov    rbx,rsi
    0x2cb7958: mov    rsi,QWORD PTR [rip+0xe5f9b9]        # 3b17318 <GameCore::Lua::IGameDiplomacy::lSetAlliesShareVisFlag(lua_State*)+0xe5f968>
    0x2cb795f: lea    rcx,[rip+0x2c7c63]        # 2f7f5c9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x609>
    0x2cb7966: xor    edx,edx
    0x2cb7968: xor    r8d,r8d
    0x2cb796b: mov    rdi,rbx
    0x2cb796e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb7973: lea    rdx,[rip+0x2c7c50]        # 2f7f5ca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x60a>
    0x2cb797a: mov    rdi,rbx
    0x2cb797d: mov    esi,ebp
    0x2cb797f: add    rsp,0x8
    0x2cb7983: pop    rbx
    0x2cb7984: pop    rbp
    0x2cb7985: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb7950";
}
// XP2 pending 0x2cb7940
void GameCore::Lua::IGameDiplomacy::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cb7940: jmp    1e32930 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb7940";
}
// XP2 pending 0x2cb55b0
const char * GameCore::Lua::IGameDiplomacy::GetTypeName() {
    /* XP2 assembly
    0x2cb55b0: lea    rax,[rip+0x257dbd]        # 2f0d374 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x524>
    0x2cb55b7: ret
    */
    throw "TODO: reconstruct 0x2cb55b0";
}
// XP2 pending 0x2cb79b0
int32 GameCore::Lua::IGameDiplomacy::lSetAlliesShareVisFlag(lua_State * L) {
    /* XP2 assembly
    0x2cb79b0: mov    rsi,QWORD PTR [rip+0xe54749]        # 3b0c100 <GameCore::Game::DiplomaticRelations::SetAlliesShareVisFlag(bool)+0xe546e0>
    0x2cb79b7: xor    edx,edx
    0x2cb79b9: jmp    1f2b1e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Game::DiplomaticRelations::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2cb79b0";
}
#endif // XP2 scaffold
