
#if 0 // XP2 scaffold
// GameCore::Lua::IGameEffects
// XP2 pending 0x2cbcea0
GameCore::Lua::IGameEffects::IGameEffects() {
    /* XP2 assembly
    0x2cbcea0: mov    rax,QWORD PTR [rip+0xe51e89]        # 3b0ed30 <vtable for GameCore::Lua::IGameEffects+0x1bd30>
    0x2cbcea7: add    rax,0x10
    0x2cbceab: mov    QWORD PTR [rdi],rax
    0x2cbceae: ret
    */
    throw "TODO: reconstruct 0x2cbcea0";
}
// XP2 pending 0x2cb7b30
void GameCore::Lua::IGameEffects::Register(lua_State * L) {
    /* XP2 assembly
    0x2cb7b30: push   r15
    0x2cb7b32: push   r14
    0x2cb7b34: push   rbx
    0x2cb7b35: mov    r14,rdi
    0x2cb7b38: mov    r15,QWORD PTR [rip+0xe525c1]        # 3b0a100 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::ms_pkInitializer-0xfd048>
    0x2cb7b3f: cmp    QWORD PTR [r15],0x0
    0x2cb7b43: jne    2cb7b8d
    0x2cb7b45: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cb7b4a: lea    rdx,[rip+0x2c7bad]        # 2f7f6fe <typeinfo name for GameCore::Lua::IGameEffects+0x1e>
    0x2cb7b51: mov    edi,0x8
    0x2cb7b56: mov    ecx,0x2d
    0x2cb7b5b: mov    r8d,0x33
    0x2cb7b61: xor    r9d,r9d
    0x2cb7b64: mov    esi,eax
    0x2cb7b66: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cb7b6b: mov    rbx,rax
    0x2cb7b6e: mov    QWORD PTR [rbx],0x0
    0x2cb7b75: mov    rdi,rbx
    0x2cb7b78: call   1fa7980 <GameCore::Lua::IGameEffects::IGameEffects()@plt>
    0x2cb7b7d: mov    rdi,QWORD PTR [r15]
    0x2cb7b80: mov    QWORD PTR [r15],rbx
    0x2cb7b83: test   rdi,rdi
    0x2cb7b86: je     2cb7b8d
    0x2cb7b88: call   1e79f60 <operator delete(void*)@plt>
    0x2cb7b8d: mov    rdi,r14
    0x2cb7b90: pop    rbx
    0x2cb7b91: pop    r14
    0x2cb7b93: pop    r15
    0x2cb7b95: jmp    1f92a90 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb7b30";
}
// XP2 pending 0x2cbcfb0
const char * GameCore::Lua::IGameEffects::GetInstanceName() {
    /* XP2 assembly
    0x2cbcfb0: lea    rax,[rip+0x2c2e68]        # 2f7fe1f <typeinfo name for GameCore::Lua::IGameEffects+0x73f>
    0x2cbcfb7: ret
    */
    throw "TODO: reconstruct 0x2cbcfb0";
}
// XP2 pending 0x2cb7ba0
GameEffects::Instance * GameCore::Lua::IGameEffects::GetInstance(lua_State * L, int idx) {
    /* XP2 assembly
    0x2cb7ba0: push   rax
    0x2cb7ba1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cb7ba6: mov    rdi,rax
    0x2cb7ba9: pop    rax
    0x2cb7baa: jmp    1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    */
    throw "TODO: reconstruct 0x2cb7ba0";
}
// XP2 pending 0x2cb7bb0
void GameCore::Lua::IGameEffects::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cb7bb0: push   rbx
    0x2cb7bb1: mov    rbx,rsi
    0x2cb7bb4: mov    rsi,QWORD PTR [rip+0xe5f7ed]        # 3b173a8 <GameCore::Lua::IGameEffects::lGetModifierCount(lua_State*)+0xe5f498>
    0x2cb7bbb: lea    rdx,[rip+0x2c7b8d]        # 2f7f74f <typeinfo name for GameCore::Lua::IGameEffects+0x6f>
    0x2cb7bc2: mov    rdi,rbx
    0x2cb7bc5: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7bca: mov    rsi,QWORD PTR [rip+0xe686f7]        # 3b202c8 <GameCore::Lua::IGameEffects::lGetModifiers(lua_State*)+0xe68378>
    0x2cb7bd1: lea    rdx,[rip+0x2c7b88]        # 2f7f760 <typeinfo name for GameCore::Lua::IGameEffects+0x80>
    0x2cb7bd8: mov    rdi,rbx
    0x2cb7bdb: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7be0: mov    rsi,QWORD PTR [rip+0xe50881]        # 3b08468 <GameCore::Lua::IGameEffects::lGetModifierDefinition(lua_State*)+0xe50458>
    0x2cb7be7: lea    rdx,[rip+0x2c7b7f]        # 2f7f76d <typeinfo name for GameCore::Lua::IGameEffects+0x8d>
    0x2cb7bee: mov    rdi,rbx
    0x2cb7bf1: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7bf6: mov    rsi,QWORD PTR [rip+0xe58093]        # 3b0fc90 <GameCore::Lua::IGameEffects::lGetModifierActive(lua_State*)+0xe57870>
    0x2cb7bfd: lea    rdx,[rip+0x2c7b7f]        # 2f7f783 <typeinfo name for GameCore::Lua::IGameEffects+0xa3>
    0x2cb7c04: mov    rdi,rbx
    0x2cb7c07: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c0c: mov    rsi,QWORD PTR [rip+0xe577c5]        # 3b0f3d8 <GameCore::Lua::IGameEffects::lGetModifierArgumentString(lua_State*)+0xe56f58>
    0x2cb7c13: lea    rdx,[rip+0x2c7b7b]        # 2f7f795 <typeinfo name for GameCore::Lua::IGameEffects+0xb5>
    0x2cb7c1a: mov    rdi,rbx
    0x2cb7c1d: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c22: mov    rsi,QWORD PTR [rip+0xe572d7]        # 3b0ef00 <GameCore::Lua::IGameEffects::lGetModifierOwner(lua_State*)+0xe56980>
    0x2cb7c29: lea    rdx,[rip+0x2c7b7f]        # 2f7f7af <typeinfo name for GameCore::Lua::IGameEffects+0xcf>
    0x2cb7c30: mov    rdi,rbx
    0x2cb7c33: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c38: mov    rsi,QWORD PTR [rip+0xe4faf1]        # 3b07730 <GameCore::Lua::IGameEffects::lGetModifierOwnerRequirementSet(lua_State*)+0xe4f140>
    0x2cb7c3f: lea    rdx,[rip+0x2c7b7a]        # 2f7f7c0 <typeinfo name for GameCore::Lua::IGameEffects+0xe0>
    0x2cb7c46: mov    rdi,rbx
    0x2cb7c49: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c4e: mov    rsi,QWORD PTR [rip+0xe639ab]        # 3b1b600 <GameCore::Lua::IGameEffects::lGetModifierReferenceCount(lua_State*)+0xe62fa0>
    0x2cb7c55: lea    rdx,[rip+0x2c7b83]        # 2f7f7df <typeinfo name for GameCore::Lua::IGameEffects+0xff>
    0x2cb7c5c: mov    rdi,rbx
    0x2cb7c5f: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c64: mov    rsi,QWORD PTR [rip+0xe5134d]        # 3b08fb8 <GameCore::Lua::IGameEffects::lGetModifierSubjectCount(lua_State*)+0xe508e8>
    0x2cb7c6b: lea    rdx,[rip+0x2c7b87]        # 2f7f7f9 <typeinfo name for GameCore::Lua::IGameEffects+0x119>
    0x2cb7c72: mov    rdi,rbx
    0x2cb7c75: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c7a: mov    rsi,QWORD PTR [rip+0xe5e367]        # 3b15fe8 <GameCore::Lua::IGameEffects::lGetModifierSubjects(lua_State*)+0xe5d8a8>
    0x2cb7c81: lea    rdx,[rip+0x2c7b89]        # 2f7f811 <typeinfo name for GameCore::Lua::IGameEffects+0x131>
    0x2cb7c88: mov    rdi,rbx
    0x2cb7c8b: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7c90: mov    rsi,QWORD PTR [rip+0xe53761]        # 3b0b3f8 <GameCore::Lua::IGameEffects::lGetModifierTrackedObjectCount(lua_State*)+0xe52bb8>
    0x2cb7c97: lea    rdx,[rip+0x2c7b87]        # 2f7f825 <typeinfo name for GameCore::Lua::IGameEffects+0x145>
    0x2cb7c9e: mov    rdi,rbx
    0x2cb7ca1: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7ca6: mov    rsi,QWORD PTR [rip+0xe5e1e3]        # 3b15e90 <GameCore::Lua::IGameEffects::lGetModifierTrackedObjects(lua_State*)+0xe5d5e0>
    0x2cb7cad: lea    rdx,[rip+0x2c7b8f]        # 2f7f843 <typeinfo name for GameCore::Lua::IGameEffects+0x163>
    0x2cb7cb4: mov    rdi,rbx
    0x2cb7cb7: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7cbc: mov    rsi,QWORD PTR [rip+0xe634c5]        # 3b1b188 <GameCore::Lua::IGameEffects::lGetModifierTrackedOjectRequirementSet(lua_State*)+0xe627d8>
    0x2cb7cc3: lea    rdx,[rip+0x2c7b93]        # 2f7f85d <typeinfo name for GameCore::Lua::IGameEffects+0x17d>
    0x2cb7cca: mov    rdi,rbx
    0x2cb7ccd: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7cd2: mov    rsi,QWORD PTR [rip+0xe55fff]        # 3b0dcd8 <GameCore::Lua::IGameEffects::lGetModifierText(lua_State*)+0xe55278>
    0x2cb7cd9: lea    rdx,[rip+0x2c7ba3]        # 2f7f883 <typeinfo name for GameCore::Lua::IGameEffects+0x1a3>
    0x2cb7ce0: mov    rdi,rbx
    0x2cb7ce3: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7ce8: mov    rsi,QWORD PTR [rip+0xe5bfb9]        # 3b13ca8 <GameCore::Lua::IGameEffects::lGetModifierTextKey(lua_State*)+0xe5b0b8>
    0x2cb7cef: lea    rdx,[rip+0x2c7b9d]        # 2f7f893 <typeinfo name for GameCore::Lua::IGameEffects+0x1b3>
    0x2cb7cf6: mov    rdi,rbx
    0x2cb7cf9: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7cfe: mov    rsi,QWORD PTR [rip+0xe55afb]        # 3b0d800 <GameCore::Lua::IGameEffects::lGetObjectName(lua_State*)+0xe54ab0>
    0x2cb7d05: lea    rdx,[rip+0x2c7b9a]        # 2f7f8a6 <typeinfo name for GameCore::Lua::IGameEffects+0x1c6>
    0x2cb7d0c: mov    rdi,rbx
    0x2cb7d0f: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d14: mov    rsi,QWORD PTR [rip+0xe548d5]        # 3b0c5f0 <GameCore::Lua::IGameEffects::lGetObjectReferenceCount(lua_State*)+0xe537e0>
    0x2cb7d1b: lea    rdx,[rip+0x2c7b92]        # 2f7f8b4 <typeinfo name for GameCore::Lua::IGameEffects+0x1d4>
    0x2cb7d22: mov    rdi,rbx
    0x2cb7d25: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d2a: mov    rsi,QWORD PTR [rip+0xe596ef]        # 3b11420 <GameCore::Lua::IGameEffects::lGetObjectString(lua_State*)+0xe585a0>
    0x2cb7d31: lea    rdx,[rip+0x2c7b94]        # 2f7f8cc <typeinfo name for GameCore::Lua::IGameEffects+0x1ec>
    0x2cb7d38: mov    rdi,rbx
    0x2cb7d3b: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d40: mov    rsi,QWORD PTR [rip+0xe65de1]        # 3b1db28 <GameCore::Lua::IGameEffects::lGetObjectType(lua_State*)+0xe64be8>
    0x2cb7d47: lea    rdx,[rip+0x2c7b8e]        # 2f7f8dc <typeinfo name for GameCore::Lua::IGameEffects+0x1fc>
    0x2cb7d4e: mov    rdi,rbx
    0x2cb7d51: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d56: mov    rsi,QWORD PTR [rip+0xe6650b]        # 3b1e268 <GameCore::Lua::IGameEffects::lGetObjectsPlayerId(lua_State*)+0xe65268>
    0x2cb7d5d: lea    rdx,[rip+0x2c7b86]        # 2f7f8ea <typeinfo name for GameCore::Lua::IGameEffects+0x20a>
    0x2cb7d64: mov    rdi,rbx
    0x2cb7d67: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d6c: mov    rsi,QWORD PTR [rip+0xe6574d]        # 3b1d4c0 <GameCore::Lua::IGameEffects::lGetRequirementCount(lua_State*)+0xe64450>
    0x2cb7d73: lea    rdx,[rip+0x2c7b83]        # 2f7f8fd <typeinfo name for GameCore::Lua::IGameEffects+0x21d>
    0x2cb7d7a: mov    rdi,rbx
    0x2cb7d7d: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d82: mov    rsi,QWORD PTR [rip+0xe5001f]        # 3b07da8 <GameCore::Lua::IGameEffects::lGetRequirements(lua_State*)+0xe4ecf8>
    0x2cb7d89: lea    rdx,[rip+0x2c7b81]        # 2f7f911 <typeinfo name for GameCore::Lua::IGameEffects+0x231>
    0x2cb7d90: mov    rdi,rbx
    0x2cb7d93: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7d98: mov    rsi,QWORD PTR [rip+0xe65e29]        # 3b1dbc8 <GameCore::Lua::IGameEffects::lGetRequirementDefinition(lua_State*)+0xe64a58>
    0x2cb7d9f: lea    rdx,[rip+0x2c7b7b]        # 2f7f921 <typeinfo name for GameCore::Lua::IGameEffects+0x241>
    0x2cb7da6: mov    rdi,rbx
    0x2cb7da9: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7dae: mov    rsi,QWORD PTR [rip+0xe5fe73]        # 3b17c28 <GameCore::Lua::IGameEffects::lGetRequirementContext(lua_State*)+0xe5e7a8>
    0x2cb7db5: lea    rdx,[rip+0x2c7b7e]        # 2f7f93a <typeinfo name for GameCore::Lua::IGameEffects+0x25a>
    0x2cb7dbc: mov    rdi,rbx
    0x2cb7dbf: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7dc4: mov    rsi,QWORD PTR [rip+0xe626cd]        # 3b1a498 <GameCore::Lua::IGameEffects::lGetRequirementReferenceCount(lua_State*)+0xe60fa8>
    0x2cb7dcb: lea    rdx,[rip+0x2c7b7e]        # 2f7f950 <typeinfo name for GameCore::Lua::IGameEffects+0x270>
    0x2cb7dd2: mov    rdi,rbx
    0x2cb7dd5: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7dda: mov    rsi,QWORD PTR [rip+0xe6688f]        # 3b1e670 <GameCore::Lua::IGameEffects::lGetRequirementSubject(lua_State*)+0xe65110>
    0x2cb7de1: lea    rdx,[rip+0x2c7b85]        # 2f7f96d <typeinfo name for GameCore::Lua::IGameEffects+0x28d>
    0x2cb7de8: mov    rdi,rbx
    0x2cb7deb: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7df0: mov    rsi,QWORD PTR [rip+0xe51981]        # 3b09778 <GameCore::Lua::IGameEffects::lGetRequirementState(lua_State*)+0xe501a8>
    0x2cb7df7: lea    rdx,[rip+0x2c7b85]        # 2f7f983 <typeinfo name for GameCore::Lua::IGameEffects+0x2a3>
    0x2cb7dfe: mov    rdi,rbx
    0x2cb7e01: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e06: mov    rsi,QWORD PTR [rip+0xe6a083]        # 3b21e90 <GameCore::Lua::IGameEffects::lGetRequirementInnerRequirements(lua_State*)+0xe68800>
    0x2cb7e0d: lea    rdx,[rip+0x2c7b83]        # 2f7f997 <typeinfo name for GameCore::Lua::IGameEffects+0x2b7>
    0x2cb7e14: mov    rdi,rbx
    0x2cb7e17: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e1c: mov    rsi,QWORD PTR [rip+0xe5e2f5]        # 3b16118 <GameCore::Lua::IGameEffects::lGetRequirementInnerRequirementSets(lua_State*)+0xe5c988>
    0x2cb7e23: lea    rdx,[rip+0x2c7b8d]        # 2f7f9b7 <typeinfo name for GameCore::Lua::IGameEffects+0x2d7>
    0x2cb7e2a: mov    rdi,rbx
    0x2cb7e2d: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e32: mov    rsi,QWORD PTR [rip+0xe4fe07]        # 3b07c40 <GameCore::Lua::IGameEffects::lGetRequirementText(lua_State*)+0xe4e3b0>
    0x2cb7e39: lea    rdx,[rip+0x2c7b9a]        # 2f7f9da <typeinfo name for GameCore::Lua::IGameEffects+0x2fa>
    0x2cb7e40: mov    rdi,rbx
    0x2cb7e43: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e48: mov    rsi,QWORD PTR [rip+0xe62879]        # 3b1a6c8 <GameCore::Lua::IGameEffects::lGetRequirementTextKey(lua_State*)+0xe60cd8>
    0x2cb7e4f: lea    rdx,[rip+0x2c7b97]        # 2f7f9ed <typeinfo name for GameCore::Lua::IGameEffects+0x30d>
    0x2cb7e56: mov    rdi,rbx
    0x2cb7e59: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e5e: mov    rsi,QWORD PTR [rip+0xe4fb83]        # 3b079e8 <GameCore::Lua::IGameEffects::lGetRequirementSetCount(lua_State*)+0xe4de98>
    0x2cb7e65: lea    rdx,[rip+0x2c7b97]        # 2f7fa03 <typeinfo name for GameCore::Lua::IGameEffects+0x323>
    0x2cb7e6c: mov    rdi,rbx
    0x2cb7e6f: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e74: mov    rsi,QWORD PTR [rip+0xe630ad]        # 3b1af28 <GameCore::Lua::IGameEffects::lGetRequirementSets(lua_State*)+0xe61398>
    0x2cb7e7b: lea    rdx,[rip+0x2c7b98]        # 2f7fa1a <typeinfo name for GameCore::Lua::IGameEffects+0x33a>
    0x2cb7e82: mov    rdi,rbx
    0x2cb7e85: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7e8a: mov    rsi,QWORD PTR [rip+0xe68027]        # 3b1feb8 <GameCore::Lua::IGameEffects::lGetRequirementSetDefinition(lua_State*)+0xe66268>
    0x2cb7e91: lea    rdx,[rip+0x2c7b95]        # 2f7fa2d <typeinfo name for GameCore::Lua::IGameEffects+0x34d>
    0x2cb7e98: mov    rdi,rbx
    0x2cb7e9b: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7ea0: mov    rsi,QWORD PTR [rip+0xe5f511]        # 3b173b8 <GameCore::Lua::IGameEffects::lGetRequirementSetContext(lua_State*)+0xe5d558>
    0x2cb7ea7: lea    rdx,[rip+0x2c7b9b]        # 2f7fa49 <typeinfo name for GameCore::Lua::IGameEffects+0x369>
    0x2cb7eae: mov    rdi,rbx
    0x2cb7eb1: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7eb6: mov    rsi,QWORD PTR [rip+0xe625c3]        # 3b1a480 <GameCore::Lua::IGameEffects::lGetRequirementSetReferenceCount(lua_State*)+0xe605b0>
    0x2cb7ebd: lea    rdx,[rip+0x2c7b9e]        # 2f7fa62 <typeinfo name for GameCore::Lua::IGameEffects+0x382>
    0x2cb7ec4: mov    rdi,rbx
    0x2cb7ec7: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7ecc: mov    rsi,QWORD PTR [rip+0xe63385]        # 3b1b258 <GameCore::Lua::IGameEffects::lGetRequirementSetSubject(lua_State*)+0xe61318>
    0x2cb7ed3: lea    rdx,[rip+0x2c7ba8]        # 2f7fa82 <typeinfo name for GameCore::Lua::IGameEffects+0x3a2>
    0x2cb7eda: mov    rdi,rbx
    0x2cb7edd: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7ee2: mov    rsi,QWORD PTR [rip+0xe4fc9f]        # 3b07b88 <GameCore::Lua::IGameEffects::lGetRequirementSetState(lua_State*)+0xe4dbd8>
    0x2cb7ee9: lea    rdx,[rip+0x2c7bab]        # 2f7fa9b <typeinfo name for GameCore::Lua::IGameEffects+0x3bb>
    0x2cb7ef0: mov    rdi,rbx
    0x2cb7ef3: call   1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cb7ef8: mov    rsi,QWORD PTR [rip+0xe50611]        # 3b08510 <GameCore::Lua::IGameEffects::lGetRequirementSetInnerRequirements(lua_State*)+0xe4e4a0>
    0x2cb7eff: lea    rdx,[rip+0x2c7bac]        # 2f7fab2 <typeinfo name for GameCore::Lua::IGameEffects+0x3d2>
    0x2cb7f06: mov    rdi,rbx
    0x2cb7f09: pop    rbx
    0x2cb7f0a: jmp    1f29f80 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb7bb0";
}
// XP2 pending 0x2cb7f10
int32 GameCore::Lua::IGameEffects::lGetModifierCount(lua_State * L) {
    /* XP2 assembly
    0x2cb7f10: push   rbx
    0x2cb7f11: sub    rsp,0x10
    0x2cb7f15: mov    rbx,rdi
    0x2cb7f18: mov    DWORD PTR [rsp+0xc],0x0
    0x2cb7f20: lea    rdi,[rsp+0xc]
    0x2cb7f25: call   2cba170 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierCount(lua_State*)::$_0>(GameCore::Lua::IGameEffects::lGetModifierCount(lua_State*)::$_0)>
    0x2cb7f2a: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb7f2e: mov    rdi,rbx
    0x2cb7f31: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7f36: mov    eax,0x1
    0x2cb7f3b: add    rsp,0x10
    0x2cb7f3f: pop    rbx
    0x2cb7f40: ret
    */
    throw "TODO: reconstruct 0x2cb7f10";
}
// XP2 pending 0x2cb7f50
int32 GameCore::Lua::IGameEffects::lGetModifiers(lua_State * L) {
    /* XP2 assembly
    0x2cb7f50: push   rbp
    0x2cb7f51: push   r15
    0x2cb7f53: push   r14
    0x2cb7f55: push   r12
    0x2cb7f57: push   rbx
    0x2cb7f58: sub    rsp,0x20
    0x2cb7f5c: mov    r15,rdi
    0x2cb7f5f: xorps  xmm0,xmm0
    0x2cb7f62: movaps XMMWORD PTR [rsp],xmm0
    0x2cb7f66: mov    QWORD PTR [rsp+0x10],0x0
    0x2cb7f6f: mov    rdi,rsp
    0x2cb7f72: call   2cba1a0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifiers(lua_State*)::$_1>(GameCore::Lua::IGameEffects::lGetModifiers(lua_State*)::$_1)>
    0x2cb7f77: mov    rsi,QWORD PTR [rsp+0x8]
    0x2cb7f7c: sub    rsi,QWORD PTR [rsp]
    0x2cb7f80: shr    rsi,0x2
    0x2cb7f84: xor    edx,edx
    0x2cb7f86: mov    rdi,r15
    0x2cb7f89: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb7f8e: mov    rdi,r15
    0x2cb7f91: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb7f96: mov    r14d,eax
    0x2cb7f99: mov    rbx,QWORD PTR [rsp]
    0x2cb7f9d: mov    r12,QWORD PTR [rsp+0x8]
    0x2cb7fa2: cmp    rbx,r12
    0x2cb7fa5: je     2cb7fd3
    0x2cb7fa7: mov    ebp,0x1
    0x2cb7fac: nop    DWORD PTR [rax+0x0]
    0x2cb7fb0: mov    esi,DWORD PTR [rbx]
    0x2cb7fb2: mov    rdi,r15
    0x2cb7fb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb7fba: mov    rdi,r15
    0x2cb7fbd: mov    esi,r14d
    0x2cb7fc0: mov    edx,ebp
    0x2cb7fc2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb7fc7: add    ebp,0x1
    0x2cb7fca: add    rbx,0x4
    0x2cb7fce: cmp    r12,rbx
    0x2cb7fd1: jne    2cb7fb0
    0x2cb7fd3: mov    rdi,rsp
    0x2cb7fd6: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb7fdb: mov    eax,0x1
    0x2cb7fe0: add    rsp,0x20
    0x2cb7fe4: pop    rbx
    0x2cb7fe5: pop    r12
    0x2cb7fe7: pop    r14
    0x2cb7fe9: pop    r15
    0x2cb7feb: pop    rbp
    0x2cb7fec: ret
    0x2cb7fed: jmp    2cb7ff1
    0x2cb7fef: jmp    2cb7ff1
    0x2cb7ff1: mov    rbx,rax
    0x2cb7ff4: mov    rdi,rsp
    0x2cb7ff7: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb7ffc: mov    rdi,rbx
    0x2cb7fff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb7f50";
}
// XP2 pending 0x2cb8010
int32 GameCore::Lua::IGameEffects::lGetModifierDefinition(lua_State * L) {
    /* XP2 assembly
    0x2cb8010: push   rbp
    0x2cb8011: push   r15
    0x2cb8013: push   r14
    0x2cb8015: push   r12
    0x2cb8017: push   rbx
    0x2cb8018: sub    rsp,0x50
    0x2cb801c: mov    rbx,rdi
    0x2cb801f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8024: cmp    eax,0x1
    0x2cb8027: je     2cb803a
    0x2cb8029: lea    rsi,[rip+0x2c7aa5]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8030: xor    eax,eax
    0x2cb8032: mov    rdi,rbx
    0x2cb8035: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb803a: mov    esi,0x1
    0x2cb803f: mov    rdi,rbx
    0x2cb8042: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8047: mov    DWORD PTR [rsp+0x1c],eax
    0x2cb804b: xorps  xmm0,xmm0
    0x2cb804e: movaps XMMWORD PTR [rsp],xmm0
    0x2cb8052: lea    rdi,[rsp+0x1c]
    0x2cb8057: mov    rsi,rsp
    0x2cb805a: call   2cba1d0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierDefinition(lua_State*)::$_2>(GameCore::Lua::IGameEffects::lGetModifierDefinition(lua_State*)::$_2)>
    0x2cb805f: cmp    QWORD PTR [rsp],0x0
    0x2cb8064: je     2cb8190
    0x2cb806a: xor    esi,esi
    0x2cb806c: mov    edx,0x7
    0x2cb8071: mov    rdi,rbx
    0x2cb8074: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb8079: mov    rdi,rbx
    0x2cb807c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8081: mov    r14d,eax
    0x2cb8084: lea    rsi,[rip+0x24d795]        # 2f05820 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x450>
    0x2cb808b: mov    edx,0x2
    0x2cb8090: mov    ecx,0xbd6852ec
    0x2cb8095: mov    rdi,rbx
    0x2cb8098: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb809d: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb80a1: mov    DWORD PTR [rcx],eax
    0x2cb80a3: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb80a7: add    rcx,0x10
    0x2cb80ab: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb80af: mov    rdi,QWORD PTR [rsp]
    0x2cb80b3: mov    rax,QWORD PTR [rdi]
    0x2cb80b6: call   QWORD PTR [rax+0x10]
    0x2cb80b9: mov    rsi,rax
    0x2cb80bc: add    rsi,0x1
    0x2cb80c0: test   BYTE PTR [rax],0x1
    0x2cb80c3: cmovne rsi,QWORD PTR [rax+0x10]
    0x2cb80c8: mov    rdi,rbx
    0x2cb80cb: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb80d0: mov    rdi,rbx
    0x2cb80d3: mov    esi,r14d
    0x2cb80d6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb80db: lea    rsi,[rip+0x2a913c]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cb80e2: mov    edx,0x4
    0x2cb80e7: mov    ecx,0xb8e79bb7
    0x2cb80ec: mov    rdi,rbx
    0x2cb80ef: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb80f4: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb80f8: mov    DWORD PTR [rcx],eax
    0x2cb80fa: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb80fe: add    rcx,0x10
    0x2cb8102: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb8106: mov    rdi,QWORD PTR [rsp]
    0x2cb810a: mov    rax,QWORD PTR [rdi]
    0x2cb810d: call   QWORD PTR [rax+0x18]
    0x2cb8110: mov    rdi,rbx
    0x2cb8113: mov    esi,eax
    0x2cb8115: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb811a: mov    rdi,rbx
    0x2cb811d: mov    esi,r14d
    0x2cb8120: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb8125: lea    rsi,[rip+0x2c79e6]        # 2f7fb12 <typeinfo name for GameCore::Lua::IGameEffects+0x432>
    0x2cb812c: mov    edx,0x15
    0x2cb8131: mov    ecx,0x4e6b76e7
    0x2cb8136: mov    rdi,rbx
    0x2cb8139: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb813e: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb8142: mov    DWORD PTR [rcx],eax
    0x2cb8144: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb8148: add    rcx,0x10
    0x2cb814c: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb8150: mov    rdi,QWORD PTR [rsp]
    0x2cb8154: mov    rax,QWORD PTR [rdi]
    0x2cb8157: call   QWORD PTR [rax+0x60]
    0x2cb815a: lea    rdi,[rsp+0x38]
    0x2cb815f: mov    rsi,rax
    0x2cb8162: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2cb8167: mov    al,BYTE PTR [rsp+0x38]
    0x2cb816b: test   al,0x1
    0x2cb816d: je     2cb8197
    0x2cb816f: mov    rcx,QWORD PTR [rsp+0x40]
    0x2cb8174: test   rcx,rcx
    0x2cb8177: je     2cb81a3
    0x2cb8179: test   al,0x1
    0x2cb817b: lea    rsi,[rsp+0x39]
    0x2cb8180: cmovne rsi,QWORD PTR [rsp+0x48]
    0x2cb8186: mov    rdi,rbx
    0x2cb8189: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb818e: jmp    2cb81ab
    0x2cb8190: xor    ebx,ebx
    0x2cb8192: jmp    2cb83c1
    0x2cb8197: mov    ecx,eax
    0x2cb8199: shr    cl,1
    0x2cb819b: movzx  ecx,cl
    0x2cb819e: test   rcx,rcx
    0x2cb81a1: jne    2cb8179
    0x2cb81a3: mov    rdi,rbx
    0x2cb81a6: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2cb81ab: mov    rdi,rbx
    0x2cb81ae: mov    esi,r14d
    0x2cb81b1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb81b6: lea    rsi,[rip+0x2c796b]        # 2f7fb28 <typeinfo name for GameCore::Lua::IGameEffects+0x448>
    0x2cb81bd: mov    edx,0x17
    0x2cb81c2: mov    ecx,0x3567c54a
    0x2cb81c7: mov    rdi,rbx
    0x2cb81ca: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb81cf: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb81d3: mov    DWORD PTR [rcx],eax
    0x2cb81d5: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb81d9: add    rcx,0x10
    0x2cb81dd: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb81e1: mov    rdi,QWORD PTR [rsp]
    0x2cb81e5: mov    rax,QWORD PTR [rdi]
    0x2cb81e8: call   QWORD PTR [rax+0x68]
    0x2cb81eb: lea    rdi,[rsp+0x20]
    0x2cb81f0: mov    rsi,rax
    0x2cb81f3: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2cb81f8: mov    al,BYTE PTR [rsp+0x20]
    0x2cb81fc: test   al,0x1
    0x2cb81fe: je     2cb8221
    0x2cb8200: mov    rcx,QWORD PTR [rsp+0x28]
    0x2cb8205: test   rcx,rcx
    0x2cb8208: je     2cb822d
    0x2cb820a: test   al,0x1
    0x2cb820c: lea    rsi,[rsp+0x21]
    0x2cb8211: cmovne rsi,QWORD PTR [rsp+0x30]
    0x2cb8217: mov    rdi,rbx
    0x2cb821a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb821f: jmp    2cb8235
    0x2cb8221: mov    ecx,eax
    0x2cb8223: shr    cl,1
    0x2cb8225: movzx  ecx,cl
    0x2cb8228: test   rcx,rcx
    0x2cb822b: jne    2cb820a
    0x2cb822d: mov    rdi,rbx
    0x2cb8230: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x2cb8235: mov    rdi,rbx
    0x2cb8238: mov    esi,r14d
    0x2cb823b: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb8240: lea    rsi,[rip+0x2c78f9]        # 2f7fb40 <typeinfo name for GameCore::Lua::IGameEffects+0x460>
    0x2cb8247: mov    edx,0xb
    0x2cb824c: mov    ecx,0xc0016d0e
    0x2cb8251: mov    rdi,rbx
    0x2cb8254: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb8259: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb825d: mov    DWORD PTR [rcx],eax
    0x2cb825f: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb8263: add    rcx,0x10
    0x2cb8267: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb826b: mov    rdi,QWORD PTR [rsp]
    0x2cb826f: mov    rax,QWORD PTR [rdi]
    0x2cb8272: call   QWORD PTR [rax+0x20]
    0x2cb8275: movzx  esi,al
    0x2cb8278: mov    rdi,rbx
    0x2cb827b: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb8280: mov    rdi,rbx
    0x2cb8283: mov    esi,r14d
    0x2cb8286: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb828b: lea    rsi,[rip+0x2c78ba]        # 2f7fb4c <typeinfo name for GameCore::Lua::IGameEffects+0x46c>
    0x2cb8292: mov    edx,0x9
    0x2cb8297: mov    ecx,0xd9e7ca50
    0x2cb829c: mov    rdi,rbx
    0x2cb829f: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb82a4: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb82a8: mov    DWORD PTR [rcx],eax
    0x2cb82aa: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb82ae: add    rcx,0x10
    0x2cb82b2: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb82b6: mov    rdi,QWORD PTR [rsp]
    0x2cb82ba: mov    rax,QWORD PTR [rdi]
    0x2cb82bd: call   QWORD PTR [rax+0x28]
    0x2cb82c0: movzx  esi,al
    0x2cb82c3: mov    rdi,rbx
    0x2cb82c6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb82cb: mov    rdi,rbx
    0x2cb82ce: mov    esi,r14d
    0x2cb82d1: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb82d6: mov    rdi,QWORD PTR [rsp]
    0x2cb82da: mov    rax,QWORD PTR [rdi]
    0x2cb82dd: call   QWORD PTR [rax+0x50]
    0x2cb82e0: mov    r12,rax
    0x2cb82e3: lea    rsi,[rip+0x1dddb8]        # 2e960a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x972>
    0x2cb82ea: mov    edx,0x9
    0x2cb82ef: mov    ecx,0x55753017
    0x2cb82f4: mov    rdi,rbx
    0x2cb82f7: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb82fc: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb8300: mov    DWORD PTR [rcx],eax
    0x2cb8302: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb8306: add    rcx,0x10
    0x2cb830a: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb830e: mov    rax,QWORD PTR [r12+0x8]
    0x2cb8313: sub    rax,QWORD PTR [r12]
    0x2cb8317: shr    rax,0x3
    0x2cb831b: imul   edx,eax,0xeeeeeeef
    0x2cb8321: xor    esi,esi
    0x2cb8323: mov    rdi,rbx
    0x2cb8326: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb832b: mov    rdi,rbx
    0x2cb832e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8333: mov    r15d,eax
    0x2cb8336: mov    rbp,QWORD PTR [r12]
    0x2cb833a: mov    r12,QWORD PTR [r12+0x8]
    0x2cb833f: cmp    rbp,r12
    0x2cb8342: je     2cb839d
    0x2cb8344: add    rbp,0x19
    0x2cb8348: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cb8350: test   BYTE PTR [rbp-0x19],0x1
    0x2cb8354: jne    2cb8360
    0x2cb8356: lea    rsi,[rbp-0x18]
    0x2cb835a: jmp    2cb8364
    0x2cb835c: nop    DWORD PTR [rax+0x0]
    0x2cb8360: mov    rsi,QWORD PTR [rbp-0x9]
    0x2cb8364: mov    rdi,rbx
    0x2cb8367: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb836c: test   BYTE PTR [rbp-0x1],0x1
    0x2cb8370: mov    rsi,rbp
    0x2cb8373: je     2cb8379
    0x2cb8375: mov    rsi,QWORD PTR [rbp+0xf]
    0x2cb8379: mov    rdi,rbx
    0x2cb837c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8381: mov    rdi,rbx
    0x2cb8384: mov    esi,r15d
    0x2cb8387: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb838c: lea    rax,[rbp-0x19]
    0x2cb8390: add    rbp,0x78
    0x2cb8394: add    rax,0x78
    0x2cb8398: cmp    rax,r12
    0x2cb839b: jne    2cb8350
    0x2cb839d: mov    rdi,rbx
    0x2cb83a0: mov    esi,r14d
    0x2cb83a3: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb83a8: lea    rdi,[rsp+0x20]
    0x2cb83ad: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb83b2: lea    rdi,[rsp+0x38]
    0x2cb83b7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb83bc: mov    ebx,0x1
    0x2cb83c1: mov    rdi,rsp
    0x2cb83c4: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2cb83c9: mov    eax,ebx
    0x2cb83cb: add    rsp,0x50
    0x2cb83cf: pop    rbx
    0x2cb83d0: pop    r12
    0x2cb83d2: pop    r14
    0x2cb83d4: pop    r15
    0x2cb83d6: pop    rbp
    0x2cb83d7: ret
    0x2cb83d8: jmp    2cb83f1
    0x2cb83da: mov    rbx,rax
    0x2cb83dd: jmp    2cb83fe
    0x2cb83df: jmp    2cb83ec
    0x2cb83e1: jmp    2cb83ec
    0x2cb83e3: jmp    2cb83f1
    0x2cb83e5: mov    rbx,rax
    0x2cb83e8: jmp    2cb83fe
    0x2cb83ea: jmp    2cb83f1
    0x2cb83ec: mov    rbx,rax
    0x2cb83ef: jmp    2cb8408
    0x2cb83f1: mov    rbx,rax
    0x2cb83f4: lea    rdi,[rsp+0x20]
    0x2cb83f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb83fe: lea    rdi,[rsp+0x38]
    0x2cb8403: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8408: mov    rdi,rsp
    0x2cb840b: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2cb8410: mov    rdi,rbx
    0x2cb8413: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8010";
}
// XP2 pending 0x2cb8420
int32 GameCore::Lua::IGameEffects::lGetModifierActive(lua_State * L) {
    /* XP2 assembly
    0x2cb8420: push   rbx
    0x2cb8421: sub    rsp,0x10
    0x2cb8425: mov    rbx,rdi
    0x2cb8428: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb842d: cmp    eax,0x1
    0x2cb8430: je     2cb8443
    0x2cb8432: lea    rsi,[rip+0x2c769c]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8439: xor    eax,eax
    0x2cb843b: mov    rdi,rbx
    0x2cb843e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8443: mov    esi,0x1
    0x2cb8448: mov    rdi,rbx
    0x2cb844b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8450: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8454: mov    BYTE PTR [rsp+0xb],0x0
    0x2cb8459: lea    rdi,[rsp+0xc]
    0x2cb845e: lea    rsi,[rsp+0xb]
    0x2cb8463: call   2cba210 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierActive(lua_State*)::$_3>(GameCore::Lua::IGameEffects::lGetModifierActive(lua_State*)::$_3)>
    0x2cb8468: movzx  esi,BYTE PTR [rsp+0xb]
    0x2cb846d: mov    rdi,rbx
    0x2cb8470: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb8475: mov    eax,0x1
    0x2cb847a: add    rsp,0x10
    0x2cb847e: pop    rbx
    0x2cb847f: ret
    */
    throw "TODO: reconstruct 0x2cb8420";
}
// XP2 pending 0x2cb8480
int32 GameCore::Lua::IGameEffects::lGetModifierArgumentString(lua_State * L) {
    /* XP2 assembly
    0x2cb8480: push   rbp
    0x2cb8481: push   rbx
    0x2cb8482: sub    rsp,0x58
    0x2cb8486: mov    rbx,rdi
    0x2cb8489: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb848e: cmp    eax,0x2
    0x2cb8491: je     2cb84a4
    0x2cb8493: lea    rsi,[rip+0x2c76bc]        # 2f7fb56 <typeinfo name for GameCore::Lua::IGameEffects+0x476>
    0x2cb849a: xor    eax,eax
    0x2cb849c: mov    rdi,rbx
    0x2cb849f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb84a4: mov    esi,0x1
    0x2cb84a9: mov    rdi,rbx
    0x2cb84ac: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb84b1: mov    DWORD PTR [rsp+0x1c],eax
    0x2cb84b5: mov    esi,0x2
    0x2cb84ba: xor    edx,edx
    0x2cb84bc: mov    rdi,rbx
    0x2cb84bf: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb84c4: mov    QWORD PTR [rsp+0x38],rax
    0x2cb84c9: xorps  xmm0,xmm0
    0x2cb84cc: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2cb84d1: lea    rax,[rsp+0x1c]
    0x2cb84d6: mov    QWORD PTR [rsp+0x40],rax
    0x2cb84db: lea    rax,[rsp+0x20]
    0x2cb84e0: mov    QWORD PTR [rsp+0x48],rax
    0x2cb84e5: mov    QWORD PTR [rsp+0x30],0x0
    0x2cb84ee: lea    rax,[rsp+0x38]
    0x2cb84f3: mov    QWORD PTR [rsp+0x50],rax
    0x2cb84f8: mov    rax,QWORD PTR [rsp+0x50]
    0x2cb84fd: mov    QWORD PTR [rsp+0x10],rax
    0x2cb8502: movups xmm0,XMMWORD PTR [rsp+0x40]
    0x2cb8507: movups XMMWORD PTR [rsp],xmm0
    0x2cb850b: call   2cba250 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierArgumentString(lua_State*)::$_4>(GameCore::Lua::IGameEffects::lGetModifierArgumentString(lua_State*)::$_4)>
    0x2cb8510: mov    al,BYTE PTR [rsp+0x20]
    0x2cb8514: test   al,0x1
    0x2cb8516: je     2cb852d
    0x2cb8518: mov    rcx,QWORD PTR [rsp+0x28]
    0x2cb851d: test   rcx,rcx
    0x2cb8520: je     2cb8539
    0x2cb8522: test   al,0x1
    0x2cb8524: je     2cb853d
    0x2cb8526: mov    rsi,QWORD PTR [rsp+0x30]
    0x2cb852b: jmp    2cb8542
    0x2cb852d: mov    ecx,eax
    0x2cb852f: shr    cl,1
    0x2cb8531: movzx  ecx,cl
    0x2cb8534: test   rcx,rcx
    0x2cb8537: jne    2cb8522
    0x2cb8539: xor    ebp,ebp
    0x2cb853b: jmp    2cb854f
    0x2cb853d: lea    rsi,[rsp+0x21]
    0x2cb8542: mov    ebp,0x1
    0x2cb8547: mov    rdi,rbx
    0x2cb854a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb854f: lea    rdi,[rsp+0x20]
    0x2cb8554: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8559: mov    eax,ebp
    0x2cb855b: add    rsp,0x58
    0x2cb855f: pop    rbx
    0x2cb8560: pop    rbp
    0x2cb8561: ret
    0x2cb8562: mov    rbx,rax
    0x2cb8565: lea    rdi,[rsp+0x20]
    0x2cb856a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb856f: mov    rdi,rbx
    0x2cb8572: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8480";
}
// XP2 pending 0x2cb8580
int32 GameCore::Lua::IGameEffects::lGetModifierOwner(lua_State * L) {
    /* XP2 assembly
    0x2cb8580: push   rbp
    0x2cb8581: push   rbx
    0x2cb8582: push   rax
    0x2cb8583: mov    rbx,rdi
    0x2cb8586: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb858b: cmp    eax,0x1
    0x2cb858e: je     2cb85a1
    0x2cb8590: lea    rsi,[rip+0x2c753e]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8597: xor    eax,eax
    0x2cb8599: mov    rdi,rbx
    0x2cb859c: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb85a1: mov    ebp,0x1
    0x2cb85a6: mov    esi,0x1
    0x2cb85ab: mov    rdi,rbx
    0x2cb85ae: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb85b3: mov    DWORD PTR [rsp+0x4],eax
    0x2cb85b7: mov    DWORD PTR [rsp],0x0
    0x2cb85be: lea    rdi,[rsp+0x4]
    0x2cb85c3: mov    rsi,rsp
    0x2cb85c6: call   2cba280 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierOwner(lua_State*)::$_5>(GameCore::Lua::IGameEffects::lGetModifierOwner(lua_State*)::$_5)>
    0x2cb85cb: mov    esi,DWORD PTR [rsp]
    0x2cb85ce: test   esi,esi
    0x2cb85d0: je     2cb85dc
    0x2cb85d2: mov    rdi,rbx
    0x2cb85d5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb85da: jmp    2cb85de
    0x2cb85dc: xor    ebp,ebp
    0x2cb85de: mov    eax,ebp
    0x2cb85e0: add    rsp,0x8
    0x2cb85e4: pop    rbx
    0x2cb85e5: pop    rbp
    0x2cb85e6: ret
    */
    throw "TODO: reconstruct 0x2cb8580";
}
// XP2 pending 0x2cb85f0
int32 GameCore::Lua::IGameEffects::lGetModifierOwnerRequirementSet(lua_State * L) {
    /* XP2 assembly
    0x2cb85f0: push   rbp
    0x2cb85f1: push   rbx
    0x2cb85f2: push   rax
    0x2cb85f3: mov    rbx,rdi
    0x2cb85f6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb85fb: cmp    eax,0x1
    0x2cb85fe: je     2cb8611
    0x2cb8600: lea    rsi,[rip+0x2c74ce]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8607: xor    eax,eax
    0x2cb8609: mov    rdi,rbx
    0x2cb860c: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8611: mov    ebp,0x1
    0x2cb8616: mov    esi,0x1
    0x2cb861b: mov    rdi,rbx
    0x2cb861e: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8623: mov    DWORD PTR [rsp+0x4],eax
    0x2cb8627: mov    DWORD PTR [rsp],0x0
    0x2cb862e: lea    rdi,[rsp+0x4]
    0x2cb8633: mov    rsi,rsp
    0x2cb8636: call   2cba2c0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierOwnerRequirementSet(lua_State*)::$_6>(GameCore::Lua::IGameEffects::lGetModifierOwnerRequirementSet(lua_State*)::$_6)>
    0x2cb863b: mov    esi,DWORD PTR [rsp]
    0x2cb863e: test   esi,esi
    0x2cb8640: je     2cb864c
    0x2cb8642: mov    rdi,rbx
    0x2cb8645: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb864a: jmp    2cb864e
    0x2cb864c: xor    ebp,ebp
    0x2cb864e: mov    eax,ebp
    0x2cb8650: add    rsp,0x8
    0x2cb8654: pop    rbx
    0x2cb8655: pop    rbp
    0x2cb8656: ret
    */
    throw "TODO: reconstruct 0x2cb85f0";
}
// XP2 pending 0x2cb8660
int32 GameCore::Lua::IGameEffects::lGetModifierReferenceCount(lua_State * L) {
    /* XP2 assembly
    0x2cb8660: push   rbx
    0x2cb8661: sub    rsp,0x10
    0x2cb8665: mov    rbx,rdi
    0x2cb8668: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb866d: cmp    eax,0x1
    0x2cb8670: je     2cb8683
    0x2cb8672: lea    rsi,[rip+0x2c745c]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8679: xor    eax,eax
    0x2cb867b: mov    rdi,rbx
    0x2cb867e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8683: mov    esi,0x1
    0x2cb8688: mov    rdi,rbx
    0x2cb868b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8690: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8694: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb869c: lea    rdi,[rsp+0xc]
    0x2cb86a1: lea    rsi,[rsp+0x8]
    0x2cb86a6: call   2cba300 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierReferenceCount(lua_State*)::$_7>(GameCore::Lua::IGameEffects::lGetModifierReferenceCount(lua_State*)::$_7)>
    0x2cb86ab: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb86af: mov    rdi,rbx
    0x2cb86b2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb86b7: mov    eax,0x1
    0x2cb86bc: add    rsp,0x10
    0x2cb86c0: pop    rbx
    0x2cb86c1: ret
    */
    throw "TODO: reconstruct 0x2cb8660";
}
// XP2 pending 0x2cb86d0
int32 GameCore::Lua::IGameEffects::lGetModifierSubjectCount(lua_State * L) {
    /* XP2 assembly
    0x2cb86d0: push   rbx
    0x2cb86d1: sub    rsp,0x10
    0x2cb86d5: mov    rbx,rdi
    0x2cb86d8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb86dd: cmp    eax,0x1
    0x2cb86e0: je     2cb86f3
    0x2cb86e2: lea    rsi,[rip+0x2c73ec]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb86e9: xor    eax,eax
    0x2cb86eb: mov    rdi,rbx
    0x2cb86ee: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb86f3: mov    esi,0x1
    0x2cb86f8: mov    rdi,rbx
    0x2cb86fb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8700: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8704: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb870c: lea    rdi,[rsp+0xc]
    0x2cb8711: lea    rsi,[rsp+0x8]
    0x2cb8716: call   2cba340 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierSubjectCount(lua_State*)::$_8>(GameCore::Lua::IGameEffects::lGetModifierSubjectCount(lua_State*)::$_8)>
    0x2cb871b: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb871f: mov    rdi,rbx
    0x2cb8722: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb8727: mov    eax,0x1
    0x2cb872c: add    rsp,0x10
    0x2cb8730: pop    rbx
    0x2cb8731: ret
    */
    throw "TODO: reconstruct 0x2cb86d0";
}
// XP2 pending 0x2cb8740
int32 GameCore::Lua::IGameEffects::lGetModifierSubjects(lua_State * L) {
    /* XP2 assembly
    0x2cb8740: push   rbp
    0x2cb8741: push   r15
    0x2cb8743: push   r14
    0x2cb8745: push   r12
    0x2cb8747: push   rbx
    0x2cb8748: sub    rsp,0x30
    0x2cb874c: mov    r15,rdi
    0x2cb874f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8754: cmp    eax,0x1
    0x2cb8757: je     2cb876a
    0x2cb8759: lea    rsi,[rip+0x2c7375]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8760: xor    eax,eax
    0x2cb8762: mov    rdi,r15
    0x2cb8765: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb876a: mov    esi,0x1
    0x2cb876f: mov    rdi,r15
    0x2cb8772: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8777: mov    DWORD PTR [rsp+0xc],eax
    0x2cb877b: xorps  xmm0,xmm0
    0x2cb877e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8783: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb878c: lea    rdi,[rsp+0xc]
    0x2cb8791: lea    rsi,[rsp+0x10]
    0x2cb8796: call   2cba380 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierSubjects(lua_State*)::$_9>(GameCore::Lua::IGameEffects::lGetModifierSubjects(lua_State*)::$_9)>
    0x2cb879b: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cb87a0: sub    rsi,QWORD PTR [rsp+0x10]
    0x2cb87a5: je     2cb880a
    0x2cb87a7: shr    rsi,0x2
    0x2cb87ab: xor    edx,edx
    0x2cb87ad: mov    rdi,r15
    0x2cb87b0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb87b5: mov    rdi,r15
    0x2cb87b8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb87bd: mov    r14d,eax
    0x2cb87c0: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cb87c5: mov    r12,QWORD PTR [rsp+0x18]
    0x2cb87ca: cmp    rbx,r12
    0x2cb87cd: je     2cb8803
    0x2cb87cf: mov    ebp,0x1
    0x2cb87d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb87e0: mov    esi,DWORD PTR [rbx]
    0x2cb87e2: mov    rdi,r15
    0x2cb87e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb87ea: mov    rdi,r15
    0x2cb87ed: mov    esi,r14d
    0x2cb87f0: mov    edx,ebp
    0x2cb87f2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb87f7: add    ebp,0x1
    0x2cb87fa: add    rbx,0x4
    0x2cb87fe: cmp    r12,rbx
    0x2cb8801: jne    2cb87e0
    0x2cb8803: mov    ebx,0x1
    0x2cb8808: jmp    2cb880c
    0x2cb880a: xor    ebx,ebx
    0x2cb880c: lea    rdi,[rsp+0x10]
    0x2cb8811: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb8816: mov    eax,ebx
    0x2cb8818: add    rsp,0x30
    0x2cb881c: pop    rbx
    0x2cb881d: pop    r12
    0x2cb881f: pop    r14
    0x2cb8821: pop    r15
    0x2cb8823: pop    rbp
    0x2cb8824: ret
    0x2cb8825: jmp    2cb8829
    0x2cb8827: jmp    2cb8829
    0x2cb8829: mov    rbx,rax
    0x2cb882c: lea    rdi,[rsp+0x10]
    0x2cb8831: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb8836: mov    rdi,rbx
    0x2cb8839: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8740";
}
// XP2 pending 0x2cb8840
int32 GameCore::Lua::IGameEffects::lGetModifierTrackedObjectCount(lua_State * L) {
    /* XP2 assembly
    0x2cb8840: push   rbx
    0x2cb8841: sub    rsp,0x10
    0x2cb8845: mov    rbx,rdi
    0x2cb8848: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb884d: cmp    eax,0x1
    0x2cb8850: je     2cb8863
    0x2cb8852: lea    rsi,[rip+0x2c727c]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb8859: xor    eax,eax
    0x2cb885b: mov    rdi,rbx
    0x2cb885e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8863: mov    esi,0x1
    0x2cb8868: mov    rdi,rbx
    0x2cb886b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8870: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8874: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb887c: lea    rdi,[rsp+0xc]
    0x2cb8881: lea    rsi,[rsp+0x8]
    0x2cb8886: call   2cba3c0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierTrackedObjectCount(lua_State*)::$_10>(GameCore::Lua::IGameEffects::lGetModifierTrackedObjectCount(lua_State*)::$_10)>
    0x2cb888b: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb888f: mov    rdi,rbx
    0x2cb8892: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb8897: mov    eax,0x1
    0x2cb889c: add    rsp,0x10
    0x2cb88a0: pop    rbx
    0x2cb88a1: ret
    */
    throw "TODO: reconstruct 0x2cb8840";
}
// XP2 pending 0x2cb88b0
int32 GameCore::Lua::IGameEffects::lGetModifierTrackedObjects(lua_State * L) {
    /* XP2 assembly
    0x2cb88b0: push   rbp
    0x2cb88b1: push   r15
    0x2cb88b3: push   r14
    0x2cb88b5: push   r12
    0x2cb88b7: push   rbx
    0x2cb88b8: sub    rsp,0x30
    0x2cb88bc: mov    r15,rdi
    0x2cb88bf: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb88c4: cmp    eax,0x1
    0x2cb88c7: je     2cb88da
    0x2cb88c9: lea    rsi,[rip+0x2c7205]        # 2f7fad5 <typeinfo name for GameCore::Lua::IGameEffects+0x3f5>
    0x2cb88d0: xor    eax,eax
    0x2cb88d2: mov    rdi,r15
    0x2cb88d5: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb88da: mov    esi,0x1
    0x2cb88df: mov    rdi,r15
    0x2cb88e2: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb88e7: mov    DWORD PTR [rsp+0xc],eax
    0x2cb88eb: xorps  xmm0,xmm0
    0x2cb88ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb88f3: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb88fc: lea    rdi,[rsp+0xc]
    0x2cb8901: lea    rsi,[rsp+0x10]
    0x2cb8906: call   2cba400 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierTrackedObjects(lua_State*)::$_11>(GameCore::Lua::IGameEffects::lGetModifierTrackedObjects(lua_State*)::$_11)>
    0x2cb890b: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cb8910: sub    rsi,QWORD PTR [rsp+0x10]
    0x2cb8915: sar    rsi,0x2
    0x2cb8919: xor    ebp,ebp
    0x2cb891b: cmp    rsi,0x2
    0x2cb891f: jb     2cb8978
    0x2cb8921: xor    edx,edx
    0x2cb8923: mov    rdi,r15
    0x2cb8926: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb892b: mov    rdi,r15
    0x2cb892e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8933: mov    r14d,eax
    0x2cb8936: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cb893b: mov    r12,QWORD PTR [rsp+0x18]
    0x2cb8940: mov    ebp,0x1
    0x2cb8945: cmp    rbx,r12
    0x2cb8948: je     2cb8978
    0x2cb894a: nop    WORD PTR [rax+rax*1+0x0]
    0x2cb8950: mov    esi,DWORD PTR [rbx]
    0x2cb8952: mov    rdi,r15
    0x2cb8955: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb895a: mov    rdi,r15
    0x2cb895d: mov    esi,r14d
    0x2cb8960: mov    edx,ebp
    0x2cb8962: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb8967: add    ebp,0x1
    0x2cb896a: add    rbx,0x4
    0x2cb896e: cmp    r12,rbx
    0x2cb8971: jne    2cb8950
    0x2cb8973: mov    ebp,0x1
    0x2cb8978: lea    rdi,[rsp+0x10]
    0x2cb897d: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb8982: mov    eax,ebp
    0x2cb8984: add    rsp,0x30
    0x2cb8988: pop    rbx
    0x2cb8989: pop    r12
    0x2cb898b: pop    r14
    0x2cb898d: pop    r15
    0x2cb898f: pop    rbp
    0x2cb8990: ret
    0x2cb8991: jmp    2cb8995
    0x2cb8993: jmp    2cb8995
    0x2cb8995: mov    rbx,rax
    0x2cb8998: lea    rdi,[rsp+0x10]
    0x2cb899d: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb89a2: mov    rdi,rbx
    0x2cb89a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb88b0";
}
// XP2 pending 0x2cb89b0
int32 GameCore::Lua::IGameEffects::lGetModifierTrackedOjectRequirementSet(lua_State * L) {
    /* XP2 assembly
    0x2cb89b0: push   rbp
    0x2cb89b1: push   rbx
    0x2cb89b2: sub    rsp,0x48
    0x2cb89b6: mov    rbx,rdi
    0x2cb89b9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb89be: cmp    eax,0x2
    0x2cb89c1: je     2cb89d4
    0x2cb89c3: lea    rsi,[rip+0x2c71d8]        # 2f7fba2 <typeinfo name for GameCore::Lua::IGameEffects+0x4c2>
    0x2cb89ca: xor    eax,eax
    0x2cb89cc: mov    rdi,rbx
    0x2cb89cf: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb89d4: mov    ebp,0x1
    0x2cb89d9: mov    esi,0x1
    0x2cb89de: mov    rdi,rbx
    0x2cb89e1: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb89e6: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb89ea: mov    esi,0x2
    0x2cb89ef: mov    rdi,rbx
    0x2cb89f2: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb89f7: mov    DWORD PTR [rsp+0x28],eax
    0x2cb89fb: lea    rax,[rsp+0x2c]
    0x2cb8a00: mov    QWORD PTR [rsp+0x30],rax
    0x2cb8a05: lea    rax,[rsp+0x28]
    0x2cb8a0a: mov    QWORD PTR [rsp+0x38],rax
    0x2cb8a0f: mov    DWORD PTR [rsp+0x24],0x0
    0x2cb8a17: lea    rax,[rsp+0x24]
    0x2cb8a1c: mov    QWORD PTR [rsp+0x40],rax
    0x2cb8a21: mov    rax,QWORD PTR [rsp+0x40]
    0x2cb8a26: mov    QWORD PTR [rsp+0x10],rax
    0x2cb8a2b: movups xmm0,XMMWORD PTR [rsp+0x30]
    0x2cb8a30: movups XMMWORD PTR [rsp],xmm0
    0x2cb8a34: call   2cba440 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierTrackedOjectRequirementSet(lua_State*)::$_12>(GameCore::Lua::IGameEffects::lGetModifierTrackedOjectRequirementSet(lua_State*)::$_12)>
    0x2cb8a39: mov    esi,DWORD PTR [rsp+0x24]
    0x2cb8a3d: test   esi,esi
    0x2cb8a3f: je     2cb8a4b
    0x2cb8a41: mov    rdi,rbx
    0x2cb8a44: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb8a49: jmp    2cb8a4d
    0x2cb8a4b: xor    ebp,ebp
    0x2cb8a4d: mov    eax,ebp
    0x2cb8a4f: add    rsp,0x48
    0x2cb8a53: pop    rbx
    0x2cb8a54: pop    rbp
    0x2cb8a55: ret
    */
    throw "TODO: reconstruct 0x2cb89b0";
}
// XP2 pending 0x2cb8a60
int32 GameCore::Lua::IGameEffects::lGetModifierText(lua_State * L) {
    /* XP2 assembly
    0x2cb8a60: push   rbp
    0x2cb8a61: push   rbx
    0x2cb8a62: sub    rsp,0x88
    0x2cb8a69: mov    rbx,rdi
    0x2cb8a6c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8a71: or     eax,0x1
    0x2cb8a74: cmp    eax,0x3
    0x2cb8a77: je     2cb8a8a
    0x2cb8a79: lea    rsi,[rip+0x2c7170]        # 2f7fbf0 <typeinfo name for GameCore::Lua::IGameEffects+0x510>
    0x2cb8a80: xor    eax,eax
    0x2cb8a82: mov    rdi,rbx
    0x2cb8a85: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8a8a: mov    QWORD PTR [rsp+0x50],0x0
    0x2cb8a93: mov    DWORD PTR [rsp+0x2c],0x0
    0x2cb8a9b: mov    DWORD PTR [rsp+0x28],0x0
    0x2cb8aa3: mov    esi,0x1
    0x2cb8aa8: mov    rdi,rbx
    0x2cb8aab: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb8ab0: cmp    eax,0x4
    0x2cb8ab3: je     2cb8ade
    0x2cb8ab5: cmp    eax,0x3
    0x2cb8ab8: jne    2cb8af2
    0x2cb8aba: mov    esi,0x1
    0x2cb8abf: mov    rdi,rbx
    0x2cb8ac2: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb8ac7: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb8acb: mov    esi,0x3
    0x2cb8ad0: mov    rdi,rbx
    0x2cb8ad3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb8ad8: mov    DWORD PTR [rsp+0x28],eax
    0x2cb8adc: jmp    2cb8b03
    0x2cb8ade: mov    esi,0x1
    0x2cb8ae3: mov    rdi,rbx
    0x2cb8ae6: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb8aeb: mov    QWORD PTR [rsp+0x50],rax
    0x2cb8af0: jmp    2cb8b03
    0x2cb8af2: lea    rsi,[rip+0x25471d]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb8af9: xor    eax,eax
    0x2cb8afb: mov    rdi,rbx
    0x2cb8afe: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8b03: mov    esi,0x2
    0x2cb8b08: xor    edx,edx
    0x2cb8b0a: mov    rdi,rbx
    0x2cb8b0d: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb8b12: mov    QWORD PTR [rsp+0x58],rax
    0x2cb8b17: xorps  xmm0,xmm0
    0x2cb8b1a: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cb8b1f: lea    rax,[rsp+0x50]
    0x2cb8b24: mov    QWORD PTR [rsp+0x60],rax
    0x2cb8b29: lea    rax,[rsp+0x58]
    0x2cb8b2e: mov    QWORD PTR [rsp+0x68],rax
    0x2cb8b33: lea    rax,[rsp+0x30]
    0x2cb8b38: mov    QWORD PTR [rsp+0x70],rax
    0x2cb8b3d: lea    rax,[rsp+0x2c]
    0x2cb8b42: mov    QWORD PTR [rsp+0x78],rax
    0x2cb8b47: mov    QWORD PTR [rsp+0x40],0x0
    0x2cb8b50: lea    rax,[rsp+0x28]
    0x2cb8b55: mov    QWORD PTR [rsp+0x80],rax
    0x2cb8b5d: mov    rax,QWORD PTR [rsp+0x80]
    0x2cb8b65: mov    QWORD PTR [rsp+0x20],rax
    0x2cb8b6a: movups xmm0,XMMWORD PTR [rsp+0x60]
    0x2cb8b6f: movups xmm1,XMMWORD PTR [rsp+0x70]
    0x2cb8b74: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cb8b79: movups XMMWORD PTR [rsp],xmm0
    0x2cb8b7d: call   2cba470 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierText(lua_State*)::$_13>(GameCore::Lua::IGameEffects::lGetModifierText(lua_State*)::$_13)>
    0x2cb8b82: mov    al,BYTE PTR [rsp+0x30]
    0x2cb8b86: test   al,0x1
    0x2cb8b88: je     2cb8b9f
    0x2cb8b8a: mov    rcx,QWORD PTR [rsp+0x38]
    0x2cb8b8f: test   rcx,rcx
    0x2cb8b92: je     2cb8bab
    0x2cb8b94: test   al,0x1
    0x2cb8b96: je     2cb8baf
    0x2cb8b98: mov    rsi,QWORD PTR [rsp+0x40]
    0x2cb8b9d: jmp    2cb8bb4
    0x2cb8b9f: mov    ecx,eax
    0x2cb8ba1: shr    cl,1
    0x2cb8ba3: movzx  ecx,cl
    0x2cb8ba6: test   rcx,rcx
    0x2cb8ba9: jne    2cb8b94
    0x2cb8bab: xor    ebp,ebp
    0x2cb8bad: jmp    2cb8bc1
    0x2cb8baf: lea    rsi,[rsp+0x31]
    0x2cb8bb4: mov    ebp,0x1
    0x2cb8bb9: mov    rdi,rbx
    0x2cb8bbc: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8bc1: lea    rdi,[rsp+0x30]
    0x2cb8bc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8bcb: mov    eax,ebp
    0x2cb8bcd: add    rsp,0x88
    0x2cb8bd4: pop    rbx
    0x2cb8bd5: pop    rbp
    0x2cb8bd6: ret
    0x2cb8bd7: mov    rbx,rax
    0x2cb8bda: lea    rdi,[rsp+0x30]
    0x2cb8bdf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8be4: mov    rdi,rbx
    0x2cb8be7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8a60";
}
// XP2 pending 0x2cb8bf0
int32 GameCore::Lua::IGameEffects::lGetModifierTextKey(lua_State * L) {
    /* XP2 assembly
    0x2cb8bf0: push   rbp
    0x2cb8bf1: push   rbx
    0x2cb8bf2: sub    rsp,0x78
    0x2cb8bf6: mov    rbx,rdi
    0x2cb8bf9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8bfe: or     eax,0x1
    0x2cb8c01: cmp    eax,0x3
    0x2cb8c04: je     2cb8c17
    0x2cb8c06: lea    rsi,[rip+0x2c7045]        # 2f7fc52 <typeinfo name for GameCore::Lua::IGameEffects+0x572>
    0x2cb8c0d: xor    eax,eax
    0x2cb8c0f: mov    rdi,rbx
    0x2cb8c12: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8c17: mov    DWORD PTR [rsp+0x2c],0x0
    0x2cb8c1f: mov    QWORD PTR [rsp+0x48],0x0
    0x2cb8c28: mov    esi,0x2
    0x2cb8c2d: xor    edx,edx
    0x2cb8c2f: mov    rdi,rbx
    0x2cb8c32: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb8c37: mov    QWORD PTR [rsp+0x50],rax
    0x2cb8c3c: xorps  xmm0,xmm0
    0x2cb8c3f: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cb8c44: mov    QWORD PTR [rsp+0x40],0x0
    0x2cb8c4d: mov    esi,0x1
    0x2cb8c52: mov    rdi,rbx
    0x2cb8c55: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb8c5a: cmp    eax,0x4
    0x2cb8c5d: je     2cb8c77
    0x2cb8c5f: cmp    eax,0x3
    0x2cb8c62: jne    2cb8c8b
    0x2cb8c64: mov    esi,0x1
    0x2cb8c69: mov    rdi,rbx
    0x2cb8c6c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb8c71: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb8c75: jmp    2cb8c9c
    0x2cb8c77: mov    esi,0x1
    0x2cb8c7c: mov    rdi,rbx
    0x2cb8c7f: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb8c84: mov    QWORD PTR [rsp+0x48],rax
    0x2cb8c89: jmp    2cb8c9c
    0x2cb8c8b: lea    rsi,[rip+0x254584]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb8c92: xor    eax,eax
    0x2cb8c94: mov    rdi,rbx
    0x2cb8c97: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8c9c: lea    rax,[rsp+0x48]
    0x2cb8ca1: mov    QWORD PTR [rsp+0x58],rax
    0x2cb8ca6: lea    rax,[rsp+0x30]
    0x2cb8cab: mov    QWORD PTR [rsp+0x60],rax
    0x2cb8cb0: lea    rax,[rsp+0x50]
    0x2cb8cb5: mov    QWORD PTR [rsp+0x68],rax
    0x2cb8cba: lea    rax,[rsp+0x2c]
    0x2cb8cbf: mov    QWORD PTR [rsp+0x70],rax
    0x2cb8cc4: movups xmm0,XMMWORD PTR [rsp+0x58]
    0x2cb8cc9: movups xmm1,XMMWORD PTR [rsp+0x68]
    0x2cb8cce: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cb8cd3: movups XMMWORD PTR [rsp],xmm0
    0x2cb8cd7: call   2cba4a0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetModifierTextKey(lua_State*)::$_14>(GameCore::Lua::IGameEffects::lGetModifierTextKey(lua_State*)::$_14)>
    0x2cb8cdc: mov    al,BYTE PTR [rsp+0x30]
    0x2cb8ce0: test   al,0x1
    0x2cb8ce2: je     2cb8cf9
    0x2cb8ce4: mov    rcx,QWORD PTR [rsp+0x38]
    0x2cb8ce9: test   rcx,rcx
    0x2cb8cec: je     2cb8d05
    0x2cb8cee: test   al,0x1
    0x2cb8cf0: je     2cb8d09
    0x2cb8cf2: mov    rsi,QWORD PTR [rsp+0x40]
    0x2cb8cf7: jmp    2cb8d0e
    0x2cb8cf9: mov    ecx,eax
    0x2cb8cfb: shr    cl,1
    0x2cb8cfd: movzx  ecx,cl
    0x2cb8d00: test   rcx,rcx
    0x2cb8d03: jne    2cb8cee
    0x2cb8d05: xor    ebp,ebp
    0x2cb8d07: jmp    2cb8d1b
    0x2cb8d09: lea    rsi,[rsp+0x31]
    0x2cb8d0e: mov    ebp,0x1
    0x2cb8d13: mov    rdi,rbx
    0x2cb8d16: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8d1b: lea    rdi,[rsp+0x30]
    0x2cb8d20: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8d25: mov    eax,ebp
    0x2cb8d27: add    rsp,0x78
    0x2cb8d2b: pop    rbx
    0x2cb8d2c: pop    rbp
    0x2cb8d2d: ret
    0x2cb8d2e: mov    rbx,rax
    0x2cb8d31: lea    rdi,[rsp+0x30]
    0x2cb8d36: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8d3b: mov    rdi,rbx
    0x2cb8d3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8bf0";
}
// XP2 pending 0x2cb8d50
int32 GameCore::Lua::IGameEffects::lGetObjectName(lua_State * L) {
    /* XP2 assembly
    0x2cb8d50: push   rbp
    0x2cb8d51: push   rbx
    0x2cb8d52: sub    rsp,0x28
    0x2cb8d56: mov    rbx,rdi
    0x2cb8d59: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8d5e: cmp    eax,0x1
    0x2cb8d61: je     2cb8d74
    0x2cb8d63: lea    rsi,[rip+0x2c6f3b]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8d6a: xor    eax,eax
    0x2cb8d6c: mov    rdi,rbx
    0x2cb8d6f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8d74: mov    esi,0x1
    0x2cb8d79: mov    rdi,rbx
    0x2cb8d7c: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8d81: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8d85: xorps  xmm0,xmm0
    0x2cb8d88: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8d8d: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb8d96: lea    rdi,[rsp+0xc]
    0x2cb8d9b: lea    rsi,[rsp+0x10]
    0x2cb8da0: call   2cba4d0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectName(lua_State*)::$_15>(GameCore::Lua::IGameEffects::lGetObjectName(lua_State*)::$_15)>
    0x2cb8da5: mov    al,BYTE PTR [rsp+0x10]
    0x2cb8da9: test   al,0x1
    0x2cb8dab: je     2cb8dc2
    0x2cb8dad: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb8db2: test   rcx,rcx
    0x2cb8db5: je     2cb8dce
    0x2cb8db7: test   al,0x1
    0x2cb8db9: je     2cb8dd2
    0x2cb8dbb: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb8dc0: jmp    2cb8dd7
    0x2cb8dc2: mov    ecx,eax
    0x2cb8dc4: shr    cl,1
    0x2cb8dc6: movzx  ecx,cl
    0x2cb8dc9: test   rcx,rcx
    0x2cb8dcc: jne    2cb8db7
    0x2cb8dce: xor    ebp,ebp
    0x2cb8dd0: jmp    2cb8de4
    0x2cb8dd2: lea    rsi,[rsp+0x11]
    0x2cb8dd7: mov    ebp,0x1
    0x2cb8ddc: mov    rdi,rbx
    0x2cb8ddf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8de4: lea    rdi,[rsp+0x10]
    0x2cb8de9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8dee: mov    eax,ebp
    0x2cb8df0: add    rsp,0x28
    0x2cb8df4: pop    rbx
    0x2cb8df5: pop    rbp
    0x2cb8df6: ret
    0x2cb8df7: mov    rbx,rax
    0x2cb8dfa: lea    rdi,[rsp+0x10]
    0x2cb8dff: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8e04: mov    rdi,rbx
    0x2cb8e07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8d50";
}
// XP2 pending 0x2cb8e10
int32 GameCore::Lua::IGameEffects::lGetObjectReferenceCount(lua_State * L) {
    /* XP2 assembly
    0x2cb8e10: push   rbx
    0x2cb8e11: sub    rsp,0x10
    0x2cb8e15: mov    rbx,rdi
    0x2cb8e18: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8e1d: cmp    eax,0x1
    0x2cb8e20: je     2cb8e33
    0x2cb8e22: lea    rsi,[rip+0x2c6e7c]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8e29: xor    eax,eax
    0x2cb8e2b: mov    rdi,rbx
    0x2cb8e2e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8e33: mov    esi,0x1
    0x2cb8e38: mov    rdi,rbx
    0x2cb8e3b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8e40: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8e44: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb8e4c: lea    rdi,[rsp+0xc]
    0x2cb8e51: lea    rsi,[rsp+0x8]
    0x2cb8e56: call   2cba510 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectReferenceCount(lua_State*)::$_16>(GameCore::Lua::IGameEffects::lGetObjectReferenceCount(lua_State*)::$_16)>
    0x2cb8e5b: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb8e5f: mov    rdi,rbx
    0x2cb8e62: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb8e67: mov    eax,0x1
    0x2cb8e6c: add    rsp,0x10
    0x2cb8e70: pop    rbx
    0x2cb8e71: ret
    */
    throw "TODO: reconstruct 0x2cb8e10";
}
// XP2 pending 0x2cb8e80
int32 GameCore::Lua::IGameEffects::lGetObjectString(lua_State * L) {
    /* XP2 assembly
    0x2cb8e80: push   rbp
    0x2cb8e81: push   rbx
    0x2cb8e82: sub    rsp,0x28
    0x2cb8e86: mov    rbx,rdi
    0x2cb8e89: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8e8e: cmp    eax,0x1
    0x2cb8e91: je     2cb8ea4
    0x2cb8e93: lea    rsi,[rip+0x2c6e0b]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8e9a: xor    eax,eax
    0x2cb8e9c: mov    rdi,rbx
    0x2cb8e9f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8ea4: mov    esi,0x1
    0x2cb8ea9: mov    rdi,rbx
    0x2cb8eac: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8eb1: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8eb5: xorps  xmm0,xmm0
    0x2cb8eb8: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8ebd: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb8ec6: lea    rdi,[rsp+0xc]
    0x2cb8ecb: lea    rsi,[rsp+0x10]
    0x2cb8ed0: call   2cba5d0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectString(lua_State*)::$_19>(GameCore::Lua::IGameEffects::lGetObjectString(lua_State*)::$_19)>
    0x2cb8ed5: mov    al,BYTE PTR [rsp+0x10]
    0x2cb8ed9: test   al,0x1
    0x2cb8edb: je     2cb8ef2
    0x2cb8edd: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb8ee2: test   rcx,rcx
    0x2cb8ee5: je     2cb8efe
    0x2cb8ee7: test   al,0x1
    0x2cb8ee9: je     2cb8f02
    0x2cb8eeb: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb8ef0: jmp    2cb8f07
    0x2cb8ef2: mov    ecx,eax
    0x2cb8ef4: shr    cl,1
    0x2cb8ef6: movzx  ecx,cl
    0x2cb8ef9: test   rcx,rcx
    0x2cb8efc: jne    2cb8ee7
    0x2cb8efe: xor    ebp,ebp
    0x2cb8f00: jmp    2cb8f14
    0x2cb8f02: lea    rsi,[rsp+0x11]
    0x2cb8f07: mov    ebp,0x1
    0x2cb8f0c: mov    rdi,rbx
    0x2cb8f0f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8f14: lea    rdi,[rsp+0x10]
    0x2cb8f19: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8f1e: mov    eax,ebp
    0x2cb8f20: add    rsp,0x28
    0x2cb8f24: pop    rbx
    0x2cb8f25: pop    rbp
    0x2cb8f26: ret
    0x2cb8f27: mov    rbx,rax
    0x2cb8f2a: lea    rdi,[rsp+0x10]
    0x2cb8f2f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8f34: mov    rdi,rbx
    0x2cb8f37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8e80";
}
// XP2 pending 0x2cb8f40
int32 GameCore::Lua::IGameEffects::lGetObjectType(lua_State * L) {
    /* XP2 assembly
    0x2cb8f40: push   rbp
    0x2cb8f41: push   rbx
    0x2cb8f42: sub    rsp,0x28
    0x2cb8f46: mov    rbx,rdi
    0x2cb8f49: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb8f4e: cmp    eax,0x1
    0x2cb8f51: je     2cb8f64
    0x2cb8f53: lea    rsi,[rip+0x2c6d4b]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb8f5a: xor    eax,eax
    0x2cb8f5c: mov    rdi,rbx
    0x2cb8f5f: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb8f64: mov    esi,0x1
    0x2cb8f69: mov    rdi,rbx
    0x2cb8f6c: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb8f71: mov    DWORD PTR [rsp+0xc],eax
    0x2cb8f75: xorps  xmm0,xmm0
    0x2cb8f78: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb8f7d: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb8f86: lea    rdi,[rsp+0xc]
    0x2cb8f8b: lea    rsi,[rsp+0x10]
    0x2cb8f90: call   2cba550 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectType(lua_State*)::$_17>(GameCore::Lua::IGameEffects::lGetObjectType(lua_State*)::$_17)>
    0x2cb8f95: mov    al,BYTE PTR [rsp+0x10]
    0x2cb8f99: test   al,0x1
    0x2cb8f9b: je     2cb8fb2
    0x2cb8f9d: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb8fa2: test   rcx,rcx
    0x2cb8fa5: je     2cb8fbe
    0x2cb8fa7: test   al,0x1
    0x2cb8fa9: je     2cb8fc2
    0x2cb8fab: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb8fb0: jmp    2cb8fc7
    0x2cb8fb2: mov    ecx,eax
    0x2cb8fb4: shr    cl,1
    0x2cb8fb6: movzx  ecx,cl
    0x2cb8fb9: test   rcx,rcx
    0x2cb8fbc: jne    2cb8fa7
    0x2cb8fbe: xor    ebp,ebp
    0x2cb8fc0: jmp    2cb8fd4
    0x2cb8fc2: lea    rsi,[rsp+0x11]
    0x2cb8fc7: mov    ebp,0x1
    0x2cb8fcc: mov    rdi,rbx
    0x2cb8fcf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb8fd4: lea    rdi,[rsp+0x10]
    0x2cb8fd9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8fde: mov    eax,ebp
    0x2cb8fe0: add    rsp,0x28
    0x2cb8fe4: pop    rbx
    0x2cb8fe5: pop    rbp
    0x2cb8fe6: ret
    0x2cb8fe7: mov    rbx,rax
    0x2cb8fea: lea    rdi,[rsp+0x10]
    0x2cb8fef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb8ff4: mov    rdi,rbx
    0x2cb8ff7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb8f40";
}
// XP2 pending 0x2cb9000
int32 GameCore::Lua::IGameEffects::lGetObjectsPlayerId(lua_State * L) {
    /* XP2 assembly
    0x2cb9000: push   rbp
    0x2cb9001: push   rbx
    0x2cb9002: push   rax
    0x2cb9003: mov    rbx,rdi
    0x2cb9006: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb900b: cmp    eax,0x1
    0x2cb900e: je     2cb9021
    0x2cb9010: lea    rsi,[rip+0x2c6c8e]        # 2f7fca5 <typeinfo name for GameCore::Lua::IGameEffects+0x5c5>
    0x2cb9017: xor    eax,eax
    0x2cb9019: mov    rdi,rbx
    0x2cb901c: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9021: mov    ebp,0x1
    0x2cb9026: mov    esi,0x1
    0x2cb902b: mov    rdi,rbx
    0x2cb902e: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9033: mov    DWORD PTR [rsp+0x4],eax
    0x2cb9037: mov    DWORD PTR [rsp],0xffffffff
    0x2cb903e: lea    rdi,[rsp+0x4]
    0x2cb9043: mov    rsi,rsp
    0x2cb9046: call   2cba590 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetObjectsPlayerId(lua_State*)::$_18>(GameCore::Lua::IGameEffects::lGetObjectsPlayerId(lua_State*)::$_18)>
    0x2cb904b: mov    esi,DWORD PTR [rsp]
    0x2cb904e: cmp    esi,0xffffffff
    0x2cb9051: je     2cb905d
    0x2cb9053: mov    rdi,rbx
    0x2cb9056: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb905b: jmp    2cb905f
    0x2cb905d: xor    ebp,ebp
    0x2cb905f: mov    eax,ebp
    0x2cb9061: add    rsp,0x8
    0x2cb9065: pop    rbx
    0x2cb9066: pop    rbp
    0x2cb9067: ret
    */
    throw "TODO: reconstruct 0x2cb9000";
}
// XP2 pending 0x2cb9070
int32 GameCore::Lua::IGameEffects::lGetRequirementCount(lua_State * L) {
    /* XP2 assembly
    0x2cb9070: push   rbx
    0x2cb9071: sub    rsp,0x10
    0x2cb9075: mov    rbx,rdi
    0x2cb9078: mov    DWORD PTR [rsp+0xc],0x0
    0x2cb9080: lea    rdi,[rsp+0xc]
    0x2cb9085: call   2cba610 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementCount(lua_State*)::$_20>(GameCore::Lua::IGameEffects::lGetRequirementCount(lua_State*)::$_20)>
    0x2cb908a: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb908e: mov    rdi,rbx
    0x2cb9091: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9096: mov    eax,0x1
    0x2cb909b: add    rsp,0x10
    0x2cb909f: pop    rbx
    0x2cb90a0: ret
    */
    throw "TODO: reconstruct 0x2cb9070";
}
// XP2 pending 0x2cb90b0
int32 GameCore::Lua::IGameEffects::lGetRequirements(lua_State * L) {
    /* XP2 assembly
    0x2cb90b0: push   rbp
    0x2cb90b1: push   r15
    0x2cb90b3: push   r14
    0x2cb90b5: push   r12
    0x2cb90b7: push   rbx
    0x2cb90b8: sub    rsp,0x20
    0x2cb90bc: mov    r15,rdi
    0x2cb90bf: xorps  xmm0,xmm0
    0x2cb90c2: movaps XMMWORD PTR [rsp],xmm0
    0x2cb90c6: mov    QWORD PTR [rsp+0x10],0x0
    0x2cb90cf: mov    rdi,rsp
    0x2cb90d2: call   2cba640 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirements(lua_State*)::$_21>(GameCore::Lua::IGameEffects::lGetRequirements(lua_State*)::$_21)>
    0x2cb90d7: mov    rsi,QWORD PTR [rsp+0x8]
    0x2cb90dc: sub    rsi,QWORD PTR [rsp]
    0x2cb90e0: je     2cb913a
    0x2cb90e2: shr    rsi,0x2
    0x2cb90e6: xor    edx,edx
    0x2cb90e8: mov    rdi,r15
    0x2cb90eb: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb90f0: mov    rdi,r15
    0x2cb90f3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb90f8: mov    r14d,eax
    0x2cb90fb: mov    rbx,QWORD PTR [rsp]
    0x2cb90ff: mov    r12,QWORD PTR [rsp+0x8]
    0x2cb9104: cmp    rbx,r12
    0x2cb9107: je     2cb9133
    0x2cb9109: mov    ebp,0x1
    0x2cb910e: xchg   ax,ax
    0x2cb9110: mov    esi,DWORD PTR [rbx]
    0x2cb9112: mov    rdi,r15
    0x2cb9115: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb911a: mov    rdi,r15
    0x2cb911d: mov    esi,r14d
    0x2cb9120: mov    edx,ebp
    0x2cb9122: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb9127: add    ebp,0x1
    0x2cb912a: add    rbx,0x4
    0x2cb912e: cmp    r12,rbx
    0x2cb9131: jne    2cb9110
    0x2cb9133: mov    ebx,0x1
    0x2cb9138: jmp    2cb913c
    0x2cb913a: xor    ebx,ebx
    0x2cb913c: mov    rdi,rsp
    0x2cb913f: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9144: mov    eax,ebx
    0x2cb9146: add    rsp,0x20
    0x2cb914a: pop    rbx
    0x2cb914b: pop    r12
    0x2cb914d: pop    r14
    0x2cb914f: pop    r15
    0x2cb9151: pop    rbp
    0x2cb9152: ret
    0x2cb9153: jmp    2cb9157
    0x2cb9155: jmp    2cb9157
    0x2cb9157: mov    rbx,rax
    0x2cb915a: mov    rdi,rsp
    0x2cb915d: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9162: mov    rdi,rbx
    0x2cb9165: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb90b0";
}
// XP2 pending 0x2cb9170
int32 GameCore::Lua::IGameEffects::lGetRequirementDefinition(lua_State * L) {
    /* XP2 assembly
    0x2cb9170: push   rbp
    0x2cb9171: push   r15
    0x2cb9173: push   r14
    0x2cb9175: push   r12
    0x2cb9177: push   rbx
    0x2cb9178: sub    rsp,0x20
    0x2cb917c: mov    rbx,rdi
    0x2cb917f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9184: cmp    eax,0x1
    0x2cb9187: je     2cb919a
    0x2cb9189: lea    rsi,[rip+0x2c6b4e]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb9190: xor    eax,eax
    0x2cb9192: mov    rdi,rbx
    0x2cb9195: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb919a: mov    esi,0x1
    0x2cb919f: mov    rdi,rbx
    0x2cb91a2: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb91a7: mov    DWORD PTR [rsp+0x1c],eax
    0x2cb91ab: xorps  xmm0,xmm0
    0x2cb91ae: movaps XMMWORD PTR [rsp],xmm0
    0x2cb91b2: lea    rdi,[rsp+0x1c]
    0x2cb91b7: mov    rsi,rsp
    0x2cb91ba: call   2cba670 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementDefinition(lua_State*)::$_22>(GameCore::Lua::IGameEffects::lGetRequirementDefinition(lua_State*)::$_22)>
    0x2cb91bf: cmp    QWORD PTR [rsp],0x0
    0x2cb91c4: je     2cb943f
    0x2cb91ca: xor    esi,esi
    0x2cb91cc: mov    edx,0x5
    0x2cb91d1: mov    rdi,rbx
    0x2cb91d4: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb91d9: mov    rdi,rbx
    0x2cb91dc: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb91e1: mov    r14d,eax
    0x2cb91e4: lea    rsi,[rip+0x24c635]        # 2f05820 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x450>
    0x2cb91eb: mov    edx,0x2
    0x2cb91f0: mov    ecx,0xbd6852ec
    0x2cb91f5: mov    rdi,rbx
    0x2cb91f8: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb91fd: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb9201: mov    DWORD PTR [rcx],eax
    0x2cb9203: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb9207: add    rcx,0x10
    0x2cb920b: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb920f: mov    rdi,QWORD PTR [rsp]
    0x2cb9213: mov    rax,QWORD PTR [rdi]
    0x2cb9216: call   QWORD PTR [rax+0x10]
    0x2cb9219: mov    rsi,rax
    0x2cb921c: add    rsi,0x1
    0x2cb9220: test   BYTE PTR [rax],0x1
    0x2cb9223: cmovne rsi,QWORD PTR [rax+0x10]
    0x2cb9228: mov    rdi,rbx
    0x2cb922b: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb9230: mov    rdi,rbx
    0x2cb9233: mov    esi,r14d
    0x2cb9236: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb923b: lea    rsi,[rip+0x2a7fdc]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cb9242: mov    edx,0x4
    0x2cb9247: mov    ecx,0xb8e79bb7
    0x2cb924c: mov    rdi,rbx
    0x2cb924f: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb9254: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb9258: mov    DWORD PTR [rcx],eax
    0x2cb925a: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb925e: add    rcx,0x10
    0x2cb9262: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb9266: mov    rdi,QWORD PTR [rsp]
    0x2cb926a: mov    rax,QWORD PTR [rdi]
    0x2cb926d: call   QWORD PTR [rax+0x18]
    0x2cb9270: mov    rdi,rbx
    0x2cb9273: mov    esi,eax
    0x2cb9275: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb927a: mov    rdi,rbx
    0x2cb927d: mov    esi,r14d
    0x2cb9280: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb9285: lea    rsi,[rip+0x2c6a90]        # 2f7fd1c <typeinfo name for GameCore::Lua::IGameEffects+0x63c>
    0x2cb928c: mov    edx,0x9
    0x2cb9291: mov    ecx,0x9476e1cd
    0x2cb9296: mov    rdi,rbx
    0x2cb9299: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb929e: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb92a2: mov    DWORD PTR [rcx],eax
    0x2cb92a4: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb92a8: add    rcx,0x10
    0x2cb92ac: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb92b0: mov    rdi,QWORD PTR [rsp]
    0x2cb92b4: mov    rax,QWORD PTR [rdi]
    0x2cb92b7: call   QWORD PTR [rax+0x48]
    0x2cb92ba: movzx  esi,al
    0x2cb92bd: mov    rdi,rbx
    0x2cb92c0: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb92c5: mov    rdi,rbx
    0x2cb92c8: mov    esi,r14d
    0x2cb92cb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb92d0: lea    rsi,[rip+0x257608]        # 2f108df <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>+0x38f>
    0x2cb92d7: mov    edx,0x9
    0x2cb92dc: mov    ecx,0xf380df5b
    0x2cb92e1: mov    rdi,rbx
    0x2cb92e4: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb92e9: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb92ed: mov    DWORD PTR [rcx],eax
    0x2cb92ef: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb92f3: add    rcx,0x10
    0x2cb92f7: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb92fb: mov    rdi,QWORD PTR [rsp]
    0x2cb92ff: mov    rax,QWORD PTR [rdi]
    0x2cb9302: call   QWORD PTR [rax+0x60]
    0x2cb9305: movzx  esi,al
    0x2cb9308: mov    rdi,rbx
    0x2cb930b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9310: mov    rdi,rbx
    0x2cb9313: mov    esi,r14d
    0x2cb9316: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb931b: lea    rsi,[rip+0x2c6a04]        # 2f7fd26 <typeinfo name for GameCore::Lua::IGameEffects+0x646>
    0x2cb9322: mov    edx,0xa
    0x2cb9327: mov    ecx,0xee4ab304
    0x2cb932c: mov    rdi,rbx
    0x2cb932f: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb9334: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb9338: mov    DWORD PTR [rcx],eax
    0x2cb933a: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb933e: add    rcx,0x10
    0x2cb9342: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb9346: mov    rdi,QWORD PTR [rsp]
    0x2cb934a: mov    rax,QWORD PTR [rdi]
    0x2cb934d: call   QWORD PTR [rax+0x38]
    0x2cb9350: mov    rdi,rbx
    0x2cb9353: mov    esi,eax
    0x2cb9355: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb935a: mov    rdi,rbx
    0x2cb935d: mov    esi,r14d
    0x2cb9360: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb9365: lea    rsi,[rip+0x1dcd36]        # 2e960a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x972>
    0x2cb936c: mov    edx,0x9
    0x2cb9371: mov    ecx,0x55753017
    0x2cb9376: mov    rdi,rbx
    0x2cb9379: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb937e: mov    rcx,QWORD PTR [rbx+0x48]
    0x2cb9382: mov    DWORD PTR [rcx],eax
    0x2cb9384: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb9388: add    rcx,0x10
    0x2cb938c: mov    QWORD PTR [rbx+0x48],rcx
    0x2cb9390: mov    rdi,QWORD PTR [rsp]
    0x2cb9394: mov    rax,QWORD PTR [rdi]
    0x2cb9397: call   QWORD PTR [rax+0x20]
    0x2cb939a: mov    r12,rax
    0x2cb939d: mov    rax,QWORD PTR [r12+0x8]
    0x2cb93a2: sub    rax,QWORD PTR [r12]
    0x2cb93a6: shr    rax,0x3
    0x2cb93aa: imul   edx,eax,0xeeeeeeef
    0x2cb93b0: xor    esi,esi
    0x2cb93b2: mov    rdi,rbx
    0x2cb93b5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb93ba: mov    rdi,rbx
    0x2cb93bd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb93c2: mov    r15d,eax
    0x2cb93c5: mov    rbp,QWORD PTR [r12]
    0x2cb93c9: mov    r12,QWORD PTR [r12+0x8]
    0x2cb93ce: cmp    rbp,r12
    0x2cb93d1: je     2cb942d
    0x2cb93d3: add    rbp,0x19
    0x2cb93d7: nop    WORD PTR [rax+rax*1+0x0]
    0x2cb93e0: test   BYTE PTR [rbp-0x19],0x1
    0x2cb93e4: jne    2cb93f0
    0x2cb93e6: lea    rsi,[rbp-0x18]
    0x2cb93ea: jmp    2cb93f4
    0x2cb93ec: nop    DWORD PTR [rax+0x0]
    0x2cb93f0: mov    rsi,QWORD PTR [rbp-0x9]
    0x2cb93f4: mov    rdi,rbx
    0x2cb93f7: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb93fc: test   BYTE PTR [rbp-0x1],0x1
    0x2cb9400: mov    rsi,rbp
    0x2cb9403: je     2cb9409
    0x2cb9405: mov    rsi,QWORD PTR [rbp+0xf]
    0x2cb9409: mov    rdi,rbx
    0x2cb940c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb9411: mov    rdi,rbx
    0x2cb9414: mov    esi,r15d
    0x2cb9417: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb941c: lea    rax,[rbp-0x19]
    0x2cb9420: add    rbp,0x78
    0x2cb9424: add    rax,0x78
    0x2cb9428: cmp    rax,r12
    0x2cb942b: jne    2cb93e0
    0x2cb942d: mov    ebp,0x1
    0x2cb9432: mov    rdi,rbx
    0x2cb9435: mov    esi,r14d
    0x2cb9438: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb943d: jmp    2cb9441
    0x2cb943f: xor    ebp,ebp
    0x2cb9441: mov    rdi,rsp
    0x2cb9444: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x2cb9449: mov    eax,ebp
    0x2cb944b: add    rsp,0x20
    0x2cb944f: pop    rbx
    0x2cb9450: pop    r12
    0x2cb9452: pop    r14
    0x2cb9454: pop    r15
    0x2cb9456: pop    rbp
    0x2cb9457: ret
    0x2cb9458: jmp    2cb9460
    0x2cb945a: jmp    2cb9460
    0x2cb945c: jmp    2cb9460
    0x2cb945e: jmp    2cb9460
    0x2cb9460: mov    rbx,rax
    0x2cb9463: mov    rdi,rsp
    0x2cb9466: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x2cb946b: mov    rdi,rbx
    0x2cb946e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9170";
}
// XP2 pending 0x2cb9480
int32 GameCore::Lua::IGameEffects::lGetRequirementContext(lua_State * L) {
    /* XP2 assembly
    0x2cb9480: push   rbx
    0x2cb9481: sub    rsp,0x10
    0x2cb9485: mov    rbx,rdi
    0x2cb9488: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb948d: cmp    eax,0x1
    0x2cb9490: je     2cb94a3
    0x2cb9492: lea    rsi,[rip+0x2c6845]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb9499: xor    eax,eax
    0x2cb949b: mov    rdi,rbx
    0x2cb949e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb94a3: mov    esi,0x1
    0x2cb94a8: mov    rdi,rbx
    0x2cb94ab: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb94b0: mov    DWORD PTR [rsp+0xc],eax
    0x2cb94b4: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb94bc: lea    rdi,[rsp+0xc]
    0x2cb94c1: lea    rsi,[rsp+0x8]
    0x2cb94c6: call   2cba6b0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementContext(lua_State*)::$_23>(GameCore::Lua::IGameEffects::lGetRequirementContext(lua_State*)::$_23)>
    0x2cb94cb: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb94cf: mov    rdi,rbx
    0x2cb94d2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb94d7: mov    eax,0x1
    0x2cb94dc: add    rsp,0x10
    0x2cb94e0: pop    rbx
    0x2cb94e1: ret
    */
    throw "TODO: reconstruct 0x2cb9480";
}
// XP2 pending 0x2cb94f0
int32 GameCore::Lua::IGameEffects::lGetRequirementReferenceCount(lua_State * L) {
    /* XP2 assembly
    0x2cb94f0: push   rbx
    0x2cb94f1: sub    rsp,0x10
    0x2cb94f5: mov    rbx,rdi
    0x2cb94f8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb94fd: cmp    eax,0x1
    0x2cb9500: je     2cb9513
    0x2cb9502: lea    rsi,[rip+0x2c67d5]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb9509: xor    eax,eax
    0x2cb950b: mov    rdi,rbx
    0x2cb950e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9513: mov    esi,0x1
    0x2cb9518: mov    rdi,rbx
    0x2cb951b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9520: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9524: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb952c: lea    rdi,[rsp+0xc]
    0x2cb9531: lea    rsi,[rsp+0x8]
    0x2cb9536: call   2cba6f0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementReferenceCount(lua_State*)::$_24>(GameCore::Lua::IGameEffects::lGetRequirementReferenceCount(lua_State*)::$_24)>
    0x2cb953b: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb953f: mov    rdi,rbx
    0x2cb9542: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9547: mov    eax,0x1
    0x2cb954c: add    rsp,0x10
    0x2cb9550: pop    rbx
    0x2cb9551: ret
    */
    throw "TODO: reconstruct 0x2cb94f0";
}
// XP2 pending 0x2cb9560
int32 GameCore::Lua::IGameEffects::lGetRequirementSubject(lua_State * L) {
    /* XP2 assembly
    0x2cb9560: push   rbx
    0x2cb9561: sub    rsp,0x10
    0x2cb9565: mov    rbx,rdi
    0x2cb9568: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb956d: cmp    eax,0x1
    0x2cb9570: je     2cb9583
    0x2cb9572: lea    rsi,[rip+0x2c6765]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb9579: xor    eax,eax
    0x2cb957b: mov    rdi,rbx
    0x2cb957e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9583: mov    esi,0x1
    0x2cb9588: mov    rdi,rbx
    0x2cb958b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9590: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9594: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb959c: lea    rdi,[rsp+0xc]
    0x2cb95a1: lea    rsi,[rsp+0x8]
    0x2cb95a6: call   2cba730 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSubject(lua_State*)::$_25>(GameCore::Lua::IGameEffects::lGetRequirementSubject(lua_State*)::$_25)>
    0x2cb95ab: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb95af: mov    rdi,rbx
    0x2cb95b2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb95b7: mov    eax,0x1
    0x2cb95bc: add    rsp,0x10
    0x2cb95c0: pop    rbx
    0x2cb95c1: ret
    */
    throw "TODO: reconstruct 0x2cb9560";
}
// XP2 pending 0x2cb95d0
int32 GameCore::Lua::IGameEffects::lGetRequirementState(lua_State * L) {
    /* XP2 assembly
    0x2cb95d0: push   rbp
    0x2cb95d1: push   rbx
    0x2cb95d2: sub    rsp,0x28
    0x2cb95d6: mov    rbx,rdi
    0x2cb95d9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb95de: cmp    eax,0x1
    0x2cb95e1: je     2cb95f4
    0x2cb95e3: lea    rsi,[rip+0x2c66f4]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb95ea: xor    eax,eax
    0x2cb95ec: mov    rdi,rbx
    0x2cb95ef: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb95f4: mov    esi,0x1
    0x2cb95f9: mov    rdi,rbx
    0x2cb95fc: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9601: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9605: xorps  xmm0,xmm0
    0x2cb9608: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb960d: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb9616: lea    rdi,[rsp+0xc]
    0x2cb961b: lea    rsi,[rsp+0x10]
    0x2cb9620: call   2cba770 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementState(lua_State*)::$_26>(GameCore::Lua::IGameEffects::lGetRequirementState(lua_State*)::$_26)>
    0x2cb9625: mov    al,BYTE PTR [rsp+0x10]
    0x2cb9629: test   al,0x1
    0x2cb962b: je     2cb9642
    0x2cb962d: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cb9632: test   rcx,rcx
    0x2cb9635: je     2cb964e
    0x2cb9637: test   al,0x1
    0x2cb9639: je     2cb9652
    0x2cb963b: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cb9640: jmp    2cb9657
    0x2cb9642: mov    ecx,eax
    0x2cb9644: shr    cl,1
    0x2cb9646: movzx  ecx,cl
    0x2cb9649: test   rcx,rcx
    0x2cb964c: jne    2cb9637
    0x2cb964e: xor    ebp,ebp
    0x2cb9650: jmp    2cb9664
    0x2cb9652: lea    rsi,[rsp+0x11]
    0x2cb9657: mov    ebp,0x1
    0x2cb965c: mov    rdi,rbx
    0x2cb965f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb9664: lea    rdi,[rsp+0x10]
    0x2cb9669: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb966e: mov    eax,ebp
    0x2cb9670: add    rsp,0x28
    0x2cb9674: pop    rbx
    0x2cb9675: pop    rbp
    0x2cb9676: ret
    0x2cb9677: mov    rbx,rax
    0x2cb967a: lea    rdi,[rsp+0x10]
    0x2cb967f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb9684: mov    rdi,rbx
    0x2cb9687: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb95d0";
}
// XP2 pending 0x2cb9690
int32 GameCore::Lua::IGameEffects::lGetRequirementInnerRequirements(lua_State * L) {
    /* XP2 assembly
    0x2cb9690: push   rbp
    0x2cb9691: push   r15
    0x2cb9693: push   r14
    0x2cb9695: push   r12
    0x2cb9697: push   rbx
    0x2cb9698: sub    rsp,0x30
    0x2cb969c: mov    r15,rdi
    0x2cb969f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb96a4: cmp    eax,0x1
    0x2cb96a7: je     2cb96ba
    0x2cb96a9: lea    rsi,[rip+0x2c662e]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb96b0: xor    eax,eax
    0x2cb96b2: mov    rdi,r15
    0x2cb96b5: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb96ba: mov    esi,0x1
    0x2cb96bf: mov    rdi,r15
    0x2cb96c2: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb96c7: mov    DWORD PTR [rsp+0xc],eax
    0x2cb96cb: xorps  xmm0,xmm0
    0x2cb96ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb96d3: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb96dc: lea    rdi,[rsp+0xc]
    0x2cb96e1: lea    rsi,[rsp+0x10]
    0x2cb96e6: call   2cba7b0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementInnerRequirements(lua_State*)::$_27>(GameCore::Lua::IGameEffects::lGetRequirementInnerRequirements(lua_State*)::$_27)>
    0x2cb96eb: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cb96f0: sub    rsi,QWORD PTR [rsp+0x10]
    0x2cb96f5: je     2cb975a
    0x2cb96f7: shr    rsi,0x2
    0x2cb96fb: xor    edx,edx
    0x2cb96fd: mov    rdi,r15
    0x2cb9700: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb9705: mov    rdi,r15
    0x2cb9708: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb970d: mov    r14d,eax
    0x2cb9710: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cb9715: mov    r12,QWORD PTR [rsp+0x18]
    0x2cb971a: cmp    rbx,r12
    0x2cb971d: je     2cb9753
    0x2cb971f: mov    ebp,0x1
    0x2cb9724: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb9730: mov    esi,DWORD PTR [rbx]
    0x2cb9732: mov    rdi,r15
    0x2cb9735: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb973a: mov    rdi,r15
    0x2cb973d: mov    esi,r14d
    0x2cb9740: mov    edx,ebp
    0x2cb9742: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb9747: add    ebp,0x1
    0x2cb974a: add    rbx,0x4
    0x2cb974e: cmp    r12,rbx
    0x2cb9751: jne    2cb9730
    0x2cb9753: mov    ebx,0x1
    0x2cb9758: jmp    2cb975c
    0x2cb975a: xor    ebx,ebx
    0x2cb975c: lea    rdi,[rsp+0x10]
    0x2cb9761: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9766: mov    eax,ebx
    0x2cb9768: add    rsp,0x30
    0x2cb976c: pop    rbx
    0x2cb976d: pop    r12
    0x2cb976f: pop    r14
    0x2cb9771: pop    r15
    0x2cb9773: pop    rbp
    0x2cb9774: ret
    0x2cb9775: jmp    2cb9779
    0x2cb9777: jmp    2cb9779
    0x2cb9779: mov    rbx,rax
    0x2cb977c: lea    rdi,[rsp+0x10]
    0x2cb9781: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9786: mov    rdi,rbx
    0x2cb9789: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9690";
}
// XP2 pending 0x2cb9790
int32 GameCore::Lua::IGameEffects::lGetRequirementInnerRequirementSets(lua_State * L) {
    /* XP2 assembly
    0x2cb9790: push   rbp
    0x2cb9791: push   r15
    0x2cb9793: push   r14
    0x2cb9795: push   r12
    0x2cb9797: push   rbx
    0x2cb9798: sub    rsp,0x30
    0x2cb979c: mov    r15,rdi
    0x2cb979f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb97a4: cmp    eax,0x1
    0x2cb97a7: je     2cb97ba
    0x2cb97a9: lea    rsi,[rip+0x2c652e]        # 2f7fcde <typeinfo name for GameCore::Lua::IGameEffects+0x5fe>
    0x2cb97b0: xor    eax,eax
    0x2cb97b2: mov    rdi,r15
    0x2cb97b5: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb97ba: mov    esi,0x1
    0x2cb97bf: mov    rdi,r15
    0x2cb97c2: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb97c7: mov    DWORD PTR [rsp+0xc],eax
    0x2cb97cb: xorps  xmm0,xmm0
    0x2cb97ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb97d3: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb97dc: lea    rdi,[rsp+0xc]
    0x2cb97e1: lea    rsi,[rsp+0x10]
    0x2cb97e6: call   2cba7f0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementInnerRequirementSets(lua_State*)::$_28>(GameCore::Lua::IGameEffects::lGetRequirementInnerRequirementSets(lua_State*)::$_28)>
    0x2cb97eb: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cb97f0: sub    rsi,QWORD PTR [rsp+0x10]
    0x2cb97f5: je     2cb985a
    0x2cb97f7: shr    rsi,0x2
    0x2cb97fb: xor    edx,edx
    0x2cb97fd: mov    rdi,r15
    0x2cb9800: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb9805: mov    rdi,r15
    0x2cb9808: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb980d: mov    r14d,eax
    0x2cb9810: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cb9815: mov    r12,QWORD PTR [rsp+0x18]
    0x2cb981a: cmp    rbx,r12
    0x2cb981d: je     2cb9853
    0x2cb981f: mov    ebp,0x1
    0x2cb9824: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb9830: mov    esi,DWORD PTR [rbx]
    0x2cb9832: mov    rdi,r15
    0x2cb9835: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb983a: mov    rdi,r15
    0x2cb983d: mov    esi,r14d
    0x2cb9840: mov    edx,ebp
    0x2cb9842: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb9847: add    ebp,0x1
    0x2cb984a: add    rbx,0x4
    0x2cb984e: cmp    r12,rbx
    0x2cb9851: jne    2cb9830
    0x2cb9853: mov    ebx,0x1
    0x2cb9858: jmp    2cb985c
    0x2cb985a: xor    ebx,ebx
    0x2cb985c: lea    rdi,[rsp+0x10]
    0x2cb9861: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9866: mov    eax,ebx
    0x2cb9868: add    rsp,0x30
    0x2cb986c: pop    rbx
    0x2cb986d: pop    r12
    0x2cb986f: pop    r14
    0x2cb9871: pop    r15
    0x2cb9873: pop    rbp
    0x2cb9874: ret
    0x2cb9875: jmp    2cb9879
    0x2cb9877: jmp    2cb9879
    0x2cb9879: mov    rbx,rax
    0x2cb987c: lea    rdi,[rsp+0x10]
    0x2cb9881: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9886: mov    rdi,rbx
    0x2cb9889: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9790";
}
// XP2 pending 0x2cb9890
int32 GameCore::Lua::IGameEffects::lGetRequirementText(lua_State * L) {
    /* XP2 assembly
    0x2cb9890: push   rbp
    0x2cb9891: push   rbx
    0x2cb9892: sub    rsp,0x78
    0x2cb9896: mov    rbx,rdi
    0x2cb9899: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb989e: or     eax,0x1
    0x2cb98a1: cmp    eax,0x3
    0x2cb98a4: je     2cb98b7
    0x2cb98a6: lea    rsi,[rip+0x2c6484]        # 2f7fd31 <typeinfo name for GameCore::Lua::IGameEffects+0x651>
    0x2cb98ad: xor    eax,eax
    0x2cb98af: mov    rdi,rbx
    0x2cb98b2: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb98b7: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x2cb98bf: mov    QWORD PTR [rsp+0x48],0x0
    0x2cb98c8: mov    esi,0x1
    0x2cb98cd: mov    rdi,rbx
    0x2cb98d0: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb98d5: cmp    eax,0x4
    0x2cb98d8: je     2cb98f2
    0x2cb98da: cmp    eax,0x3
    0x2cb98dd: jne    2cb9906
    0x2cb98df: mov    esi,0x1
    0x2cb98e4: mov    rdi,rbx
    0x2cb98e7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb98ec: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb98f0: jmp    2cb9917
    0x2cb98f2: mov    esi,0x1
    0x2cb98f7: mov    rdi,rbx
    0x2cb98fa: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb98ff: mov    QWORD PTR [rsp+0x48],rax
    0x2cb9904: jmp    2cb9917
    0x2cb9906: lea    rsi,[rip+0x253909]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb990d: xor    eax,eax
    0x2cb990f: mov    rdi,rbx
    0x2cb9912: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9917: mov    esi,0x2
    0x2cb991c: xor    edx,edx
    0x2cb991e: mov    rdi,rbx
    0x2cb9921: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb9926: mov    QWORD PTR [rsp+0x50],rax
    0x2cb992b: xorps  xmm0,xmm0
    0x2cb992e: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cb9933: lea    rax,[rsp+0x48]
    0x2cb9938: mov    QWORD PTR [rsp+0x58],rax
    0x2cb993d: lea    rax,[rsp+0x50]
    0x2cb9942: mov    QWORD PTR [rsp+0x60],rax
    0x2cb9947: lea    rax,[rsp+0x30]
    0x2cb994c: mov    QWORD PTR [rsp+0x68],rax
    0x2cb9951: mov    QWORD PTR [rsp+0x40],0x0
    0x2cb995a: lea    rax,[rsp+0x2c]
    0x2cb995f: mov    QWORD PTR [rsp+0x70],rax
    0x2cb9964: movups xmm0,XMMWORD PTR [rsp+0x58]
    0x2cb9969: movups xmm1,XMMWORD PTR [rsp+0x68]
    0x2cb996e: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cb9973: movups XMMWORD PTR [rsp],xmm0
    0x2cb9977: call   2cba830 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementText(lua_State*)::$_29>(GameCore::Lua::IGameEffects::lGetRequirementText(lua_State*)::$_29)>
    0x2cb997c: mov    al,BYTE PTR [rsp+0x30]
    0x2cb9980: test   al,0x1
    0x2cb9982: je     2cb9999
    0x2cb9984: mov    rcx,QWORD PTR [rsp+0x38]
    0x2cb9989: test   rcx,rcx
    0x2cb998c: je     2cb99a5
    0x2cb998e: test   al,0x1
    0x2cb9990: je     2cb99a9
    0x2cb9992: mov    rsi,QWORD PTR [rsp+0x40]
    0x2cb9997: jmp    2cb99ae
    0x2cb9999: mov    ecx,eax
    0x2cb999b: shr    cl,1
    0x2cb999d: movzx  ecx,cl
    0x2cb99a0: test   rcx,rcx
    0x2cb99a3: jne    2cb998e
    0x2cb99a5: xor    ebp,ebp
    0x2cb99a7: jmp    2cb99bb
    0x2cb99a9: lea    rsi,[rsp+0x31]
    0x2cb99ae: mov    ebp,0x1
    0x2cb99b3: mov    rdi,rbx
    0x2cb99b6: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb99bb: lea    rdi,[rsp+0x30]
    0x2cb99c0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb99c5: mov    eax,ebp
    0x2cb99c7: add    rsp,0x78
    0x2cb99cb: pop    rbx
    0x2cb99cc: pop    rbp
    0x2cb99cd: ret
    0x2cb99ce: mov    rbx,rax
    0x2cb99d1: lea    rdi,[rsp+0x30]
    0x2cb99d6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb99db: mov    rdi,rbx
    0x2cb99de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9890";
}
// XP2 pending 0x2cb99f0
int32 GameCore::Lua::IGameEffects::lGetRequirementTextKey(lua_State * L) {
    /* XP2 assembly
    0x2cb99f0: push   rbp
    0x2cb99f1: push   rbx
    0x2cb99f2: sub    rsp,0x78
    0x2cb99f6: mov    rbx,rdi
    0x2cb99f9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb99fe: or     eax,0x1
    0x2cb9a01: cmp    eax,0x3
    0x2cb9a04: je     2cb9a17
    0x2cb9a06: lea    rsi,[rip+0x2c6378]        # 2f7fd85 <typeinfo name for GameCore::Lua::IGameEffects+0x6a5>
    0x2cb9a0d: xor    eax,eax
    0x2cb9a0f: mov    rdi,rbx
    0x2cb9a12: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9a17: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x2cb9a1f: mov    QWORD PTR [rsp+0x48],0x0
    0x2cb9a28: mov    esi,0x2
    0x2cb9a2d: xor    edx,edx
    0x2cb9a2f: mov    rdi,rbx
    0x2cb9a32: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cb9a37: mov    QWORD PTR [rsp+0x50],rax
    0x2cb9a3c: xorps  xmm0,xmm0
    0x2cb9a3f: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2cb9a44: mov    QWORD PTR [rsp+0x40],0x0
    0x2cb9a4d: mov    esi,0x1
    0x2cb9a52: mov    rdi,rbx
    0x2cb9a55: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cb9a5a: cmp    eax,0x4
    0x2cb9a5d: je     2cb9a77
    0x2cb9a5f: cmp    eax,0x3
    0x2cb9a62: jne    2cb9a8b
    0x2cb9a64: mov    esi,0x1
    0x2cb9a69: mov    rdi,rbx
    0x2cb9a6c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb9a71: mov    DWORD PTR [rsp+0x2c],eax
    0x2cb9a75: jmp    2cb9a9c
    0x2cb9a77: mov    esi,0x1
    0x2cb9a7c: mov    rdi,rbx
    0x2cb9a7f: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cb9a84: mov    QWORD PTR [rsp+0x48],rax
    0x2cb9a89: jmp    2cb9a9c
    0x2cb9a8b: lea    rsi,[rip+0x253784]        # 2f0d216 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x3c6>
    0x2cb9a92: xor    eax,eax
    0x2cb9a94: mov    rdi,rbx
    0x2cb9a97: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9a9c: lea    rax,[rsp+0x48]
    0x2cb9aa1: mov    QWORD PTR [rsp+0x58],rax
    0x2cb9aa6: lea    rax,[rsp+0x30]
    0x2cb9aab: mov    QWORD PTR [rsp+0x60],rax
    0x2cb9ab0: lea    rax,[rsp+0x50]
    0x2cb9ab5: mov    QWORD PTR [rsp+0x68],rax
    0x2cb9aba: lea    rax,[rsp+0x2c]
    0x2cb9abf: mov    QWORD PTR [rsp+0x70],rax
    0x2cb9ac4: movups xmm0,XMMWORD PTR [rsp+0x58]
    0x2cb9ac9: movups xmm1,XMMWORD PTR [rsp+0x68]
    0x2cb9ace: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2cb9ad3: movups XMMWORD PTR [rsp],xmm0
    0x2cb9ad7: call   2cba860 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementTextKey(lua_State*)::$_30>(GameCore::Lua::IGameEffects::lGetRequirementTextKey(lua_State*)::$_30)>
    0x2cb9adc: mov    al,BYTE PTR [rsp+0x30]
    0x2cb9ae0: test   al,0x1
    0x2cb9ae2: je     2cb9af9
    0x2cb9ae4: mov    rcx,QWORD PTR [rsp+0x38]
    0x2cb9ae9: test   rcx,rcx
    0x2cb9aec: je     2cb9b05
    0x2cb9aee: test   al,0x1
    0x2cb9af0: je     2cb9b09
    0x2cb9af2: mov    rsi,QWORD PTR [rsp+0x40]
    0x2cb9af7: jmp    2cb9b0e
    0x2cb9af9: mov    ecx,eax
    0x2cb9afb: shr    cl,1
    0x2cb9afd: movzx  ecx,cl
    0x2cb9b00: test   rcx,rcx
    0x2cb9b03: jne    2cb9aee
    0x2cb9b05: xor    ebp,ebp
    0x2cb9b07: jmp    2cb9b1b
    0x2cb9b09: lea    rsi,[rsp+0x31]
    0x2cb9b0e: mov    ebp,0x1
    0x2cb9b13: mov    rdi,rbx
    0x2cb9b16: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb9b1b: lea    rdi,[rsp+0x30]
    0x2cb9b20: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb9b25: mov    eax,ebp
    0x2cb9b27: add    rsp,0x78
    0x2cb9b2b: pop    rbx
    0x2cb9b2c: pop    rbp
    0x2cb9b2d: ret
    0x2cb9b2e: mov    rbx,rax
    0x2cb9b31: lea    rdi,[rsp+0x30]
    0x2cb9b36: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cb9b3b: mov    rdi,rbx
    0x2cb9b3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb99f0";
}
// XP2 pending 0x2cb9b50
int32 GameCore::Lua::IGameEffects::lGetRequirementSetCount(lua_State * L) {
    /* XP2 assembly
    0x2cb9b50: push   rbx
    0x2cb9b51: sub    rsp,0x10
    0x2cb9b55: mov    rbx,rdi
    0x2cb9b58: mov    DWORD PTR [rsp+0xc],0x0
    0x2cb9b60: lea    rdi,[rsp+0xc]
    0x2cb9b65: call   2cba890 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetCount(lua_State*)::$_31>(GameCore::Lua::IGameEffects::lGetRequirementSetCount(lua_State*)::$_31)>
    0x2cb9b6a: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb9b6e: mov    rdi,rbx
    0x2cb9b71: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9b76: mov    eax,0x1
    0x2cb9b7b: add    rsp,0x10
    0x2cb9b7f: pop    rbx
    0x2cb9b80: ret
    */
    throw "TODO: reconstruct 0x2cb9b50";
}
// XP2 pending 0x2cb9b90
int32 GameCore::Lua::IGameEffects::lGetRequirementSets(lua_State * L) {
    /* XP2 assembly
    0x2cb9b90: push   rbp
    0x2cb9b91: push   r15
    0x2cb9b93: push   r14
    0x2cb9b95: push   r12
    0x2cb9b97: push   rbx
    0x2cb9b98: sub    rsp,0x20
    0x2cb9b9c: mov    r15,rdi
    0x2cb9b9f: xorps  xmm0,xmm0
    0x2cb9ba2: movaps XMMWORD PTR [rsp],xmm0
    0x2cb9ba6: mov    QWORD PTR [rsp+0x10],0x0
    0x2cb9baf: mov    rdi,rsp
    0x2cb9bb2: call   2cba8c0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSets(lua_State*)::$_32>(GameCore::Lua::IGameEffects::lGetRequirementSets(lua_State*)::$_32)>
    0x2cb9bb7: mov    rsi,QWORD PTR [rsp+0x8]
    0x2cb9bbc: sub    rsi,QWORD PTR [rsp]
    0x2cb9bc0: je     2cb9c1a
    0x2cb9bc2: shr    rsi,0x2
    0x2cb9bc6: xor    edx,edx
    0x2cb9bc8: mov    rdi,r15
    0x2cb9bcb: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb9bd0: mov    rdi,r15
    0x2cb9bd3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9bd8: mov    r14d,eax
    0x2cb9bdb: mov    rbx,QWORD PTR [rsp]
    0x2cb9bdf: mov    r12,QWORD PTR [rsp+0x8]
    0x2cb9be4: cmp    rbx,r12
    0x2cb9be7: je     2cb9c13
    0x2cb9be9: mov    ebp,0x1
    0x2cb9bee: xchg   ax,ax
    0x2cb9bf0: mov    esi,DWORD PTR [rbx]
    0x2cb9bf2: mov    rdi,r15
    0x2cb9bf5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9bfa: mov    rdi,r15
    0x2cb9bfd: mov    esi,r14d
    0x2cb9c00: mov    edx,ebp
    0x2cb9c02: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb9c07: add    ebp,0x1
    0x2cb9c0a: add    rbx,0x4
    0x2cb9c0e: cmp    r12,rbx
    0x2cb9c11: jne    2cb9bf0
    0x2cb9c13: mov    ebx,0x1
    0x2cb9c18: jmp    2cb9c1c
    0x2cb9c1a: xor    ebx,ebx
    0x2cb9c1c: mov    rdi,rsp
    0x2cb9c1f: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9c24: mov    eax,ebx
    0x2cb9c26: add    rsp,0x20
    0x2cb9c2a: pop    rbx
    0x2cb9c2b: pop    r12
    0x2cb9c2d: pop    r14
    0x2cb9c2f: pop    r15
    0x2cb9c31: pop    rbp
    0x2cb9c32: ret
    0x2cb9c33: jmp    2cb9c37
    0x2cb9c35: jmp    2cb9c37
    0x2cb9c37: mov    rbx,rax
    0x2cb9c3a: mov    rdi,rsp
    0x2cb9c3d: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cb9c42: mov    rdi,rbx
    0x2cb9c45: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9b90";
}
// XP2 pending 0x2cb9c50
int32 GameCore::Lua::IGameEffects::lGetRequirementSetDefinition(lua_State * L) {
    /* XP2 assembly
    0x2cb9c50: push   rbp
    0x2cb9c51: push   r15
    0x2cb9c53: push   r14
    0x2cb9c55: push   r13
    0x2cb9c57: push   r12
    0x2cb9c59: push   rbx
    0x2cb9c5a: sub    rsp,0x18
    0x2cb9c5e: mov    r13,rdi
    0x2cb9c61: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9c66: cmp    eax,0x1
    0x2cb9c69: je     2cb9c7c
    0x2cb9c6b: lea    rsi,[rip+0x2c616c]        # 2f7fdde <typeinfo name for GameCore::Lua::IGameEffects+0x6fe>
    0x2cb9c72: xor    eax,eax
    0x2cb9c74: mov    rdi,r13
    0x2cb9c77: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9c7c: mov    esi,0x1
    0x2cb9c81: mov    rdi,r13
    0x2cb9c84: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9c89: mov    DWORD PTR [rsp+0x14],eax
    0x2cb9c8d: xorps  xmm0,xmm0
    0x2cb9c90: movaps XMMWORD PTR [rsp],xmm0
    0x2cb9c94: lea    rdi,[rsp+0x14]
    0x2cb9c99: mov    rsi,rsp
    0x2cb9c9c: call   2cba8f0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetDefinition(lua_State*)::$_33>(GameCore::Lua::IGameEffects::lGetRequirementSetDefinition(lua_State*)::$_33)>
    0x2cb9ca1: cmp    QWORD PTR [rsp],0x0
    0x2cb9ca6: je     2cb9e27
    0x2cb9cac: xor    esi,esi
    0x2cb9cae: mov    edx,0x3
    0x2cb9cb3: mov    rdi,r13
    0x2cb9cb6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb9cbb: mov    rdi,r13
    0x2cb9cbe: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9cc3: mov    r14d,eax
    0x2cb9cc6: lea    rsi,[rip+0x24bb53]        # 2f05820 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x450>
    0x2cb9ccd: mov    edx,0x2
    0x2cb9cd2: mov    ecx,0xbd6852ec
    0x2cb9cd7: mov    rdi,r13
    0x2cb9cda: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb9cdf: mov    rcx,QWORD PTR [r13+0x48]
    0x2cb9ce3: mov    DWORD PTR [rcx],eax
    0x2cb9ce5: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb9ce9: add    rcx,0x10
    0x2cb9ced: mov    QWORD PTR [r13+0x48],rcx
    0x2cb9cf1: mov    rdi,QWORD PTR [rsp]
    0x2cb9cf5: mov    rax,QWORD PTR [rdi]
    0x2cb9cf8: call   QWORD PTR [rax+0x10]
    0x2cb9cfb: mov    rsi,rax
    0x2cb9cfe: add    rsi,0x1
    0x2cb9d02: test   BYTE PTR [rax],0x1
    0x2cb9d05: cmovne rsi,QWORD PTR [rax+0x10]
    0x2cb9d0a: mov    rdi,r13
    0x2cb9d0d: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb9d12: mov    rdi,r13
    0x2cb9d15: mov    esi,r14d
    0x2cb9d18: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb9d1d: lea    rsi,[rip+0x2a74fa]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cb9d24: mov    edx,0x4
    0x2cb9d29: mov    ecx,0xb8e79bb7
    0x2cb9d2e: mov    rdi,r13
    0x2cb9d31: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb9d36: mov    rcx,QWORD PTR [r13+0x48]
    0x2cb9d3a: mov    DWORD PTR [rcx],eax
    0x2cb9d3c: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb9d40: add    rcx,0x10
    0x2cb9d44: mov    QWORD PTR [r13+0x48],rcx
    0x2cb9d48: mov    rdi,QWORD PTR [rsp]
    0x2cb9d4c: mov    rax,QWORD PTR [rdi]
    0x2cb9d4f: call   QWORD PTR [rax+0x18]
    0x2cb9d52: mov    rdi,r13
    0x2cb9d55: mov    esi,eax
    0x2cb9d57: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9d5c: mov    rdi,r13
    0x2cb9d5f: mov    esi,r14d
    0x2cb9d62: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb9d67: mov    rdi,QWORD PTR [rsp]
    0x2cb9d6b: mov    rax,QWORD PTR [rdi]
    0x2cb9d6e: call   QWORD PTR [rax+0x20]
    0x2cb9d71: mov    r15,rax
    0x2cb9d74: lea    rsi,[rip+0x267169]        # 2f20ee4 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x974>
    0x2cb9d7b: mov    edx,0xc
    0x2cb9d80: mov    ecx,0xd862f97f
    0x2cb9d85: mov    rdi,r13
    0x2cb9d88: call   1e37120 <hks_obj_newlstringhashed(lua_State*, char const*, unsigned long, unsigned int)@plt>
    0x2cb9d8d: mov    rcx,QWORD PTR [r13+0x48]
    0x2cb9d91: mov    DWORD PTR [rcx],eax
    0x2cb9d93: mov    QWORD PTR [rcx+0x8],rdx
    0x2cb9d97: add    rcx,0x10
    0x2cb9d9b: mov    QWORD PTR [r13+0x48],rcx
    0x2cb9d9f: mov    rax,QWORD PTR [r15+0x8]
    0x2cb9da3: sub    rax,QWORD PTR [r15]
    0x2cb9da6: shr    rax,0x3
    0x2cb9daa: imul   esi,eax,0xaaaaaaab
    0x2cb9db0: xor    edx,edx
    0x2cb9db2: mov    rdi,r13
    0x2cb9db5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb9dba: mov    rdi,r13
    0x2cb9dbd: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9dc2: mov    r12d,eax
    0x2cb9dc5: mov    rbx,QWORD PTR [r15]
    0x2cb9dc8: mov    r15,QWORD PTR [r15+0x8]
    0x2cb9dcc: cmp    rbx,r15
    0x2cb9dcf: je     2cb9e15
    0x2cb9dd1: mov    ebp,0x1
    0x2cb9dd6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cb9de0: test   BYTE PTR [rbx],0x1
    0x2cb9de3: jne    2cb9df0
    0x2cb9de5: lea    rsi,[rbx+0x1]
    0x2cb9de9: jmp    2cb9df4
    0x2cb9deb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cb9df0: mov    rsi,QWORD PTR [rbx+0x10]
    0x2cb9df4: mov    rdi,r13
    0x2cb9df7: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cb9dfc: mov    rdi,r13
    0x2cb9dff: mov    esi,r12d
    0x2cb9e02: mov    edx,ebp
    0x2cb9e04: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cb9e09: add    ebp,0x1
    0x2cb9e0c: add    rbx,0x18
    0x2cb9e10: cmp    r15,rbx
    0x2cb9e13: jne    2cb9de0
    0x2cb9e15: mov    ebp,0x1
    0x2cb9e1a: mov    rdi,r13
    0x2cb9e1d: mov    esi,r14d
    0x2cb9e20: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cb9e25: jmp    2cb9e29
    0x2cb9e27: xor    ebp,ebp
    0x2cb9e29: mov    rdi,rsp
    0x2cb9e2c: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x2cb9e31: mov    eax,ebp
    0x2cb9e33: add    rsp,0x18
    0x2cb9e37: pop    rbx
    0x2cb9e38: pop    r12
    0x2cb9e3a: pop    r13
    0x2cb9e3c: pop    r14
    0x2cb9e3e: pop    r15
    0x2cb9e40: pop    rbp
    0x2cb9e41: ret
    0x2cb9e42: jmp    2cb9e4c
    0x2cb9e44: jmp    2cb9e4c
    0x2cb9e46: jmp    2cb9e4c
    0x2cb9e48: jmp    2cb9e4c
    0x2cb9e4a: jmp    2cb9e4c
    0x2cb9e4c: mov    rbx,rax
    0x2cb9e4f: mov    rdi,rsp
    0x2cb9e52: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x2cb9e57: mov    rdi,rbx
    0x2cb9e5a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9c50";
}
// XP2 pending 0x2cb9e60
int32 GameCore::Lua::IGameEffects::lGetRequirementSetContext(lua_State * L) {
    /* XP2 assembly
    0x2cb9e60: push   rbx
    0x2cb9e61: sub    rsp,0x10
    0x2cb9e65: mov    rbx,rdi
    0x2cb9e68: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9e6d: cmp    eax,0x1
    0x2cb9e70: je     2cb9e83
    0x2cb9e72: lea    rsi,[rip+0x2c5f65]        # 2f7fdde <typeinfo name for GameCore::Lua::IGameEffects+0x6fe>
    0x2cb9e79: xor    eax,eax
    0x2cb9e7b: mov    rdi,rbx
    0x2cb9e7e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9e83: mov    esi,0x1
    0x2cb9e88: mov    rdi,rbx
    0x2cb9e8b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9e90: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9e94: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb9e9c: lea    rdi,[rsp+0xc]
    0x2cb9ea1: lea    rsi,[rsp+0x8]
    0x2cb9ea6: call   2cba930 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetContext(lua_State*)::$_34>(GameCore::Lua::IGameEffects::lGetRequirementSetContext(lua_State*)::$_34)>
    0x2cb9eab: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb9eaf: mov    rdi,rbx
    0x2cb9eb2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9eb7: mov    eax,0x1
    0x2cb9ebc: add    rsp,0x10
    0x2cb9ec0: pop    rbx
    0x2cb9ec1: ret
    */
    throw "TODO: reconstruct 0x2cb9e60";
}
// XP2 pending 0x2cb9ed0
int32 GameCore::Lua::IGameEffects::lGetRequirementSetReferenceCount(lua_State * L) {
    /* XP2 assembly
    0x2cb9ed0: push   rbx
    0x2cb9ed1: sub    rsp,0x10
    0x2cb9ed5: mov    rbx,rdi
    0x2cb9ed8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9edd: cmp    eax,0x1
    0x2cb9ee0: je     2cb9ef3
    0x2cb9ee2: lea    rsi,[rip+0x2c5ef5]        # 2f7fdde <typeinfo name for GameCore::Lua::IGameEffects+0x6fe>
    0x2cb9ee9: xor    eax,eax
    0x2cb9eeb: mov    rdi,rbx
    0x2cb9eee: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9ef3: mov    esi,0x1
    0x2cb9ef8: mov    rdi,rbx
    0x2cb9efb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9f00: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9f04: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb9f0c: lea    rdi,[rsp+0xc]
    0x2cb9f11: lea    rsi,[rsp+0x8]
    0x2cb9f16: call   2cba970 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetReferenceCount(lua_State*)::$_35>(GameCore::Lua::IGameEffects::lGetRequirementSetReferenceCount(lua_State*)::$_35)>
    0x2cb9f1b: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb9f1f: mov    rdi,rbx
    0x2cb9f22: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9f27: mov    eax,0x1
    0x2cb9f2c: add    rsp,0x10
    0x2cb9f30: pop    rbx
    0x2cb9f31: ret
    */
    throw "TODO: reconstruct 0x2cb9ed0";
}
// XP2 pending 0x2cb9f40
int32 GameCore::Lua::IGameEffects::lGetRequirementSetSubject(lua_State * L) {
    /* XP2 assembly
    0x2cb9f40: push   rbx
    0x2cb9f41: sub    rsp,0x10
    0x2cb9f45: mov    rbx,rdi
    0x2cb9f48: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9f4d: cmp    eax,0x1
    0x2cb9f50: je     2cb9f63
    0x2cb9f52: lea    rsi,[rip+0x2c5e85]        # 2f7fdde <typeinfo name for GameCore::Lua::IGameEffects+0x6fe>
    0x2cb9f59: xor    eax,eax
    0x2cb9f5b: mov    rdi,rbx
    0x2cb9f5e: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9f63: mov    esi,0x1
    0x2cb9f68: mov    rdi,rbx
    0x2cb9f6b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9f70: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9f74: mov    DWORD PTR [rsp+0x8],0x0
    0x2cb9f7c: lea    rdi,[rsp+0xc]
    0x2cb9f81: lea    rsi,[rsp+0x8]
    0x2cb9f86: call   2cba9b0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetSubject(lua_State*)::$_36>(GameCore::Lua::IGameEffects::lGetRequirementSetSubject(lua_State*)::$_36)>
    0x2cb9f8b: mov    esi,DWORD PTR [rsp+0x8]
    0x2cb9f8f: mov    rdi,rbx
    0x2cb9f92: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb9f97: mov    eax,0x1
    0x2cb9f9c: add    rsp,0x10
    0x2cb9fa0: pop    rbx
    0x2cb9fa1: ret
    */
    throw "TODO: reconstruct 0x2cb9f40";
}
// XP2 pending 0x2cb9fb0
int32 GameCore::Lua::IGameEffects::lGetRequirementSetState(lua_State * L) {
    /* XP2 assembly
    0x2cb9fb0: push   rbp
    0x2cb9fb1: push   rbx
    0x2cb9fb2: sub    rsp,0x28
    0x2cb9fb6: mov    rbx,rdi
    0x2cb9fb9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cb9fbe: cmp    eax,0x1
    0x2cb9fc1: je     2cb9fd4
    0x2cb9fc3: lea    rsi,[rip+0x2c5e14]        # 2f7fdde <typeinfo name for GameCore::Lua::IGameEffects+0x6fe>
    0x2cb9fca: xor    eax,eax
    0x2cb9fcc: mov    rdi,rbx
    0x2cb9fcf: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cb9fd4: mov    esi,0x1
    0x2cb9fd9: mov    rdi,rbx
    0x2cb9fdc: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cb9fe1: mov    DWORD PTR [rsp+0xc],eax
    0x2cb9fe5: xorps  xmm0,xmm0
    0x2cb9fe8: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cb9fed: mov    QWORD PTR [rsp+0x20],0x0
    0x2cb9ff6: lea    rdi,[rsp+0xc]
    0x2cb9ffb: lea    rsi,[rsp+0x10]
    0x2cba000: call   2cba9f0 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetState(lua_State*)::$_37>(GameCore::Lua::IGameEffects::lGetRequirementSetState(lua_State*)::$_37)>
    0x2cba005: mov    al,BYTE PTR [rsp+0x10]
    0x2cba009: test   al,0x1
    0x2cba00b: je     2cba022
    0x2cba00d: mov    rcx,QWORD PTR [rsp+0x18]
    0x2cba012: test   rcx,rcx
    0x2cba015: je     2cba02e
    0x2cba017: test   al,0x1
    0x2cba019: je     2cba032
    0x2cba01b: mov    rsi,QWORD PTR [rsp+0x20]
    0x2cba020: jmp    2cba037
    0x2cba022: mov    ecx,eax
    0x2cba024: shr    cl,1
    0x2cba026: movzx  ecx,cl
    0x2cba029: test   rcx,rcx
    0x2cba02c: jne    2cba017
    0x2cba02e: xor    ebp,ebp
    0x2cba030: jmp    2cba044
    0x2cba032: lea    rsi,[rsp+0x11]
    0x2cba037: mov    ebp,0x1
    0x2cba03c: mov    rdi,rbx
    0x2cba03f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cba044: lea    rdi,[rsp+0x10]
    0x2cba049: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cba04e: mov    eax,ebp
    0x2cba050: add    rsp,0x28
    0x2cba054: pop    rbx
    0x2cba055: pop    rbp
    0x2cba056: ret
    0x2cba057: mov    rbx,rax
    0x2cba05a: lea    rdi,[rsp+0x10]
    0x2cba05f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2cba064: mov    rdi,rbx
    0x2cba067: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cb9fb0";
}
// XP2 pending 0x2cba070
int32 GameCore::Lua::IGameEffects::lGetRequirementSetInnerRequirements(lua_State * L) {
    /* XP2 assembly
    0x2cba070: push   rbp
    0x2cba071: push   r15
    0x2cba073: push   r14
    0x2cba075: push   r12
    0x2cba077: push   rbx
    0x2cba078: sub    rsp,0x30
    0x2cba07c: mov    r15,rdi
    0x2cba07f: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cba084: cmp    eax,0x1
    0x2cba087: je     2cba09a
    0x2cba089: lea    rsi,[rip+0x2c5d4e]        # 2f7fdde <typeinfo name for GameCore::Lua::IGameEffects+0x6fe>
    0x2cba090: xor    eax,eax
    0x2cba092: mov    rdi,r15
    0x2cba095: call   1e20ae0 <luaL_error(lua_State*, char const*, ...)@plt>
    0x2cba09a: mov    esi,0x1
    0x2cba09f: mov    rdi,r15
    0x2cba0a2: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cba0a7: mov    DWORD PTR [rsp+0xc],eax
    0x2cba0ab: xorps  xmm0,xmm0
    0x2cba0ae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2cba0b3: mov    QWORD PTR [rsp+0x20],0x0
    0x2cba0bc: lea    rdi,[rsp+0xc]
    0x2cba0c1: lea    rsi,[rsp+0x10]
    0x2cba0c6: call   2cbaa30 <void ExecuteGameCore<GameCore::Lua::IGameEffects::lGetRequirementSetInnerRequirements(lua_State*)::$_38>(GameCore::Lua::IGameEffects::lGetRequirementSetInnerRequirements(lua_State*)::$_38)>
    0x2cba0cb: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cba0d0: sub    rsi,QWORD PTR [rsp+0x10]
    0x2cba0d5: je     2cba13a
    0x2cba0d7: shr    rsi,0x2
    0x2cba0db: xor    edx,edx
    0x2cba0dd: mov    rdi,r15
    0x2cba0e0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cba0e5: mov    rdi,r15
    0x2cba0e8: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cba0ed: mov    r14d,eax
    0x2cba0f0: mov    rbx,QWORD PTR [rsp+0x10]
    0x2cba0f5: mov    r12,QWORD PTR [rsp+0x18]
    0x2cba0fa: cmp    rbx,r12
    0x2cba0fd: je     2cba133
    0x2cba0ff: mov    ebp,0x1
    0x2cba104: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cba110: mov    esi,DWORD PTR [rbx]
    0x2cba112: mov    rdi,r15
    0x2cba115: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cba11a: mov    rdi,r15
    0x2cba11d: mov    esi,r14d
    0x2cba120: mov    edx,ebp
    0x2cba122: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cba127: add    ebp,0x1
    0x2cba12a: add    rbx,0x4
    0x2cba12e: cmp    r12,rbx
    0x2cba131: jne    2cba110
    0x2cba133: mov    ebx,0x1
    0x2cba138: jmp    2cba13c
    0x2cba13a: xor    ebx,ebx
    0x2cba13c: lea    rdi,[rsp+0x10]
    0x2cba141: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cba146: mov    eax,ebx
    0x2cba148: add    rsp,0x30
    0x2cba14c: pop    rbx
    0x2cba14d: pop    r12
    0x2cba14f: pop    r14
    0x2cba151: pop    r15
    0x2cba153: pop    rbp
    0x2cba154: ret
    0x2cba155: jmp    2cba159
    0x2cba157: jmp    2cba159
    0x2cba159: mov    rbx,rax
    0x2cba15c: lea    rdi,[rsp+0x10]
    0x2cba161: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x2cba166: mov    rdi,rbx
    0x2cba169: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cba070";
}
#endif // XP2 scaffold
