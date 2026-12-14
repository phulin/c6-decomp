
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerResources
// XP2 pending 0x2cdc4a0
GameCore::Lua::IPlayerResources::IPlayerResources() {
    /* XP2 assembly
    0x2cdc4a0: mov    rax,QWORD PTR [rip+0xe438c1]        # 3b1fd68 <vtable for GameCore::Lua::IPlayerResources+0x2c7f8>
    0x2cdc4a7: add    rax,0x10
    0x2cdc4ab: mov    QWORD PTR [rdi],rax
    0x2cdc4ae: ret
    */
    throw "TODO: reconstruct 0x2cdc4a0";
}
// XP2 pending 0x2cdc2e0
void GameCore::Lua::IPlayerResources::Register(lua_State * L) {
    /* XP2 assembly
    0x2cdc2e0: push   r14
    0x2cdc2e2: push   rbx
    0x2cdc2e3: push   rax
    0x2cdc2e4: mov    r14,QWORD PTR [rip+0xe3e715]        # 3b1aa00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::ms_pkInitializer-0xec7c8>
    0x2cdc2eb: cmp    QWORD PTR [r14],0x0
    0x2cdc2ef: je     2cdc2f9
    0x2cdc2f1: add    rsp,0x8
    0x2cdc2f5: pop    rbx
    0x2cdc2f6: pop    r14
    0x2cdc2f8: ret
    0x2cdc2f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cdc2fe: lea    rdx,[rip+0x2a615e]        # 2f82463 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>+0x93>
    0x2cdc305: mov    edi,0x8
    0x2cdc30a: mov    ecx,0x1c
    0x2cdc30f: mov    r8d,0x33
    0x2cdc315: xor    r9d,r9d
    0x2cdc318: mov    esi,eax
    0x2cdc31a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cdc31f: mov    rbx,rax
    0x2cdc322: mov    QWORD PTR [rbx],0x0
    0x2cdc329: mov    rdi,rbx
    0x2cdc32c: call   1e95cd0 <GameCore::Lua::IPlayerResources::IPlayerResources()@plt>
    0x2cdc331: mov    rdi,QWORD PTR [r14]
    0x2cdc334: mov    QWORD PTR [r14],rbx
    0x2cdc337: test   rdi,rdi
    0x2cdc33a: je     2cdc2f1
    0x2cdc33c: add    rsp,0x8
    0x2cdc340: pop    rbx
    0x2cdc341: pop    r14
    0x2cdc343: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cdc2e0";
}
// XP2 pending 0x2cdc360
void GameCore::Lua::IPlayerResources::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdc360: push   rbp
    0x2cdc361: push   rbx
    0x2cdc362: push   rax
    0x2cdc363: mov    ebp,edx
    0x2cdc365: mov    rbx,rsi
    0x2cdc368: mov    rsi,QWORD PTR [rip+0xe42901]        # 3b1ec70 <GameCore::Lua::IPlayerResources::lGetResourceAmount(lua_State*)+0xe428a0>
    0x2cdc36f: lea    rcx,[rip+0x235bdc]        # 2f11f52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0xb2>
    0x2cdc376: xor    edx,edx
    0x2cdc378: xor    r8d,r8d
    0x2cdc37b: mov    rdi,rbx
    0x2cdc37e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc383: lea    rdx,[rip+0x235bc9]        # 2f11f53 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0xb3>
    0x2cdc38a: mov    rdi,rbx
    0x2cdc38d: mov    esi,ebp
    0x2cdc38f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc394: mov    rsi,QWORD PTR [rip+0xe3041d]        # 3b0c7b8 <GameCore::Lua::IPlayerResources::lHasResource(lua_State*)+0xe30388>
    0x2cdc39b: lea    rcx,[rip+0x235bc3]        # 2f11f65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0xc5>
    0x2cdc3a2: xor    edx,edx
    0x2cdc3a4: xor    r8d,r8d
    0x2cdc3a7: mov    rdi,rbx
    0x2cdc3aa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc3af: lea    rdx,[rip+0x235bb0]        # 2f11f66 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0xc6>
    0x2cdc3b6: mov    rdi,rbx
    0x2cdc3b9: mov    esi,ebp
    0x2cdc3bb: add    rsp,0x8
    0x2cdc3bf: pop    rbx
    0x2cdc3c0: pop    rbp
    0x2cdc3c1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdc360";
}
// XP2 pending 0x2cdc350
void GameCore::Lua::IPlayerResources::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdc350: jmp    1f56270 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdc350";
}
// XP2 pending 0x2cd62a0
const char * GameCore::Lua::IPlayerResources::GetTypeName() {
    /* XP2 assembly
    0x2cd62a0: lea    rax,[rip+0x239f73]        # 2f1021a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x25a>
    0x2cd62a7: ret
    */
    throw "TODO: reconstruct 0x2cd62a0";
}
// XP2 pending 0x2cdc3d0
int32 GameCore::Lua::IPlayerResources::lGetResourceAmount(lua_State * L) {
    /* XP2 assembly
    0x2cdc3d0: push   r14
    0x2cdc3d2: push   rbx
    0x2cdc3d3: push   rax
    0x2cdc3d4: mov    rbx,rdi
    0x2cdc3d7: mov    esi,0x2
    0x2cdc3dc: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2cdc3e1: mov    rdi,rsp
    0x2cdc3e4: mov    esi,eax
    0x2cdc3e6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2cdc3eb: mov    esi,0x1
    0x2cdc3f0: mov    edx,0x1
    0x2cdc3f5: mov    rdi,rbx
    0x2cdc3f8: call   1ec49a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc3fd: mov    r14,rax
    0x2cdc400: mov    edi,DWORD PTR [rsp]
    0x2cdc403: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2cdc408: xor    edx,edx
    0x2cdc40a: mov    ecx,0x1
    0x2cdc40f: mov    rdi,r14
    0x2cdc412: mov    esi,eax
    0x2cdc414: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2cdc419: mov    rdi,rbx
    0x2cdc41c: mov    esi,eax
    0x2cdc41e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc423: mov    eax,0x1
    0x2cdc428: add    rsp,0x8
    0x2cdc42c: pop    rbx
    0x2cdc42d: pop    r14
    0x2cdc42f: ret
    */
    throw "TODO: reconstruct 0x2cdc3d0";
}
// XP2 pending 0x2cdc430
int32 GameCore::Lua::IPlayerResources::lHasResource(lua_State * L) {
    /* XP2 assembly
    0x2cdc430: push   r14
    0x2cdc432: push   rbx
    0x2cdc433: push   rax
    0x2cdc434: mov    rbx,rdi
    0x2cdc437: mov    esi,0x2
    0x2cdc43c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2cdc441: mov    rdi,rsp
    0x2cdc444: mov    esi,eax
    0x2cdc446: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2cdc44b: mov    esi,0x1
    0x2cdc450: mov    edx,0x1
    0x2cdc455: mov    rdi,rbx
    0x2cdc458: call   1ec49a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc45d: mov    r14,rax
    0x2cdc460: mov    edi,DWORD PTR [rsp]
    0x2cdc463: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2cdc468: xor    edx,edx
    0x2cdc46a: mov    ecx,0x1
    0x2cdc46f: mov    rdi,r14
    0x2cdc472: mov    esi,eax
    0x2cdc474: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2cdc479: xor    esi,esi
    0x2cdc47b: test   eax,eax
    0x2cdc47d: setne  sil
    0x2cdc481: mov    rdi,rbx
    0x2cdc484: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdc489: mov    eax,0x1
    0x2cdc48e: add    rsp,0x8
    0x2cdc492: pop    rbx
    0x2cdc493: pop    r14
    0x2cdc495: ret
    */
    throw "TODO: reconstruct 0x2cdc430";
}
#endif // XP2 scaffold
