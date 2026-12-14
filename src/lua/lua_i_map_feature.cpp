
#if 0 // XP2 scaffold
// GameCore::Lua::IMapFeature
// XP2 pending 0x2cc5c80
void GameCore::Lua::IMapFeature::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cc5c80: push   rbp
    0x2cc5c81: push   rbx
    0x2cc5c82: push   rax
    0x2cc5c83: mov    ebp,esi
    0x2cc5c85: mov    rbx,rdi
    0x2cc5c88: mov    rsi,QWORD PTR [rip+0xe5b889]        # 3b21518 <GameCore::Lua::IMapFeature::lGetType(lua_State*)+0xe5b808>
    0x2cc5c8f: lea    rcx,[rip+0x246c69]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x2cc5c96: xor    edx,edx
    0x2cc5c98: xor    r8d,r8d
    0x2cc5c9b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc5ca0: lea    rdx,[rip+0x246c59]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x2cc5ca7: mov    rdi,rbx
    0x2cc5caa: mov    esi,ebp
    0x2cc5cac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc5cb1: mov    rsi,QWORD PTR [rip+0xe4e9a0]        # 3b14658 <GameCore::Lua::IMapFeature::lGetDirection(lua_State*)+0xe4e8f8>
    0x2cc5cb8: lea    rcx,[rip+0x2bac8c]        # 2f8094b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x18b>
    0x2cc5cbf: xor    edx,edx
    0x2cc5cc1: xor    r8d,r8d
    0x2cc5cc4: mov    rdi,rbx
    0x2cc5cc7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc5ccc: lea    rdx,[rip+0x2bac79]        # 2f8094c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x18c>
    0x2cc5cd3: mov    rdi,rbx
    0x2cc5cd6: mov    esi,ebp
    0x2cc5cd8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc5cdd: mov    rsi,QWORD PTR [rip+0xe4c48c]        # 3b12170 <GameCore::Lua::IMapFeature::lGetPlots(lua_State*)+0xe4c3c0>
    0x2cc5ce4: lea    rcx,[rip+0x2bac6e]        # 2f80959 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x199>
    0x2cc5ceb: xor    edx,edx
    0x2cc5ced: xor    r8d,r8d
    0x2cc5cf0: mov    rdi,rbx
    0x2cc5cf3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc5cf8: lea    rdx,[rip+0x2bac5b]        # 2f8095a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x19a>
    0x2cc5cff: mov    rdi,rbx
    0x2cc5d02: mov    esi,ebp
    0x2cc5d04: add    rsp,0x8
    0x2cc5d08: pop    rbx
    0x2cc5d09: pop    rbp
    0x2cc5d0a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cc5c80";
}
// XP2 pending 0x2cc5ec0
void GameCore::Lua::IMapFeature::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cc5ec0: jmp    1f5b4a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cc5ec0";
}
// XP2 pending 0x2cc5fc0
const char * GameCore::Lua::IMapFeature::GetTypeName() {
    /* XP2 assembly
    0x2cc5fc0: lea    rax,[rip+0x2ba99c]        # 2f80963 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x1a3>
    0x2cc5fc7: ret
    */
    throw "TODO: reconstruct 0x2cc5fc0";
}
// XP2 pending 0x2cc5d10
int32 GameCore::Lua::IMapFeature::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2cc5d10: push   rbx
    0x2cc5d11: sub    rsp,0x10
    0x2cc5d15: mov    rbx,rdi
    0x2cc5d18: mov    esi,0x1
    0x2cc5d1d: mov    edx,0x1
    0x2cc5d22: call   1f03780 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5d27: mov    rdi,rax
    0x2cc5d2a: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x2cc5d2f: mov    QWORD PTR [rsp+0x8],rax
    0x2cc5d34: lea    rdi,[rsp+0x8]
    0x2cc5d39: call   1e375d0 <GameCore::Map::Feature::Instance::GetType() const@plt>
    0x2cc5d3e: mov    rdi,rbx
    0x2cc5d41: mov    esi,eax
    0x2cc5d43: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5d48: mov    eax,0x1
    0x2cc5d4d: add    rsp,0x10
    0x2cc5d51: pop    rbx
    0x2cc5d52: ret
    */
    throw "TODO: reconstruct 0x2cc5d10";
}
// XP2 pending 0x2cc5d60
int32 GameCore::Lua::IMapFeature::lGetDirection(lua_State * L) {
    /* XP2 assembly
    0x2cc5d60: push   rbx
    0x2cc5d61: sub    rsp,0x10
    0x2cc5d65: mov    rbx,rdi
    0x2cc5d68: mov    esi,0x1
    0x2cc5d6d: mov    edx,0x1
    0x2cc5d72: call   1f03780 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5d77: mov    rdi,rax
    0x2cc5d7a: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x2cc5d7f: mov    QWORD PTR [rsp+0x8],rax
    0x2cc5d84: lea    rdi,[rsp+0x8]
    0x2cc5d89: call   1e4f5b0 <GameCore::Map::Feature::Instance::GetDirection() const@plt>
    0x2cc5d8e: mov    rdi,rbx
    0x2cc5d91: mov    esi,eax
    0x2cc5d93: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5d98: mov    eax,0x1
    0x2cc5d9d: add    rsp,0x10
    0x2cc5da1: pop    rbx
    0x2cc5da2: ret
    */
    throw "TODO: reconstruct 0x2cc5d60";
}
// XP2 pending 0x2cc5db0
int32 GameCore::Lua::IMapFeature::lGetPlots(lua_State * L) {
    /* XP2 assembly
    0x2cc5db0: push   rbp
    0x2cc5db1: push   r15
    0x2cc5db3: push   r14
    0x2cc5db5: push   r12
    0x2cc5db7: push   rbx
    0x2cc5db8: sub    rsp,0x10
    0x2cc5dbc: mov    r14,rdi
    0x2cc5dbf: mov    esi,0x1
    0x2cc5dc4: mov    edx,0x1
    0x2cc5dc9: call   1f03780 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc5dce: mov    r15,rax
    0x2cc5dd1: mov    rdi,r15
    0x2cc5dd4: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x2cc5dd9: mov    QWORD PTR [rsp+0x8],rax
    0x2cc5dde: lea    rdi,[rsp+0x8]
    0x2cc5de3: call   1f8dde0 <GameCore::Map::Feature::Instance::GetLayout() const@plt>
    0x2cc5de8: mov    rbx,rax
    0x2cc5deb: test   rbx,rbx
    0x2cc5dee: je     2cc5e6e
    0x2cc5df0: mov    rdi,rbx
    0x2cc5df3: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2cc5df8: mov    rdi,rax
    0x2cc5dfb: call   1e67300 <eastl::vector<unsigned short, eastl::allocator>::size() const@plt>
    0x2cc5e00: xor    edx,edx
    0x2cc5e02: mov    rdi,r14
    0x2cc5e05: mov    esi,eax
    0x2cc5e07: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc5e0c: mov    rdi,rbx
    0x2cc5e0f: call   1f9d2b0 <GameCore::Map::FeatureLayout::GetPlots() const@plt>
    0x2cc5e14: mov    r15,rax
    0x2cc5e17: mov    rdi,r15
    0x2cc5e1a: call   1e92cb0 <eastl::vector<unsigned short, eastl::allocator>::begin() const@plt>
    0x2cc5e1f: mov    rbx,rax
    0x2cc5e22: mov    rdi,r15
    0x2cc5e25: call   1ef1630 <eastl::vector<unsigned short, eastl::allocator>::end() const@plt>
    0x2cc5e2a: mov    r15,rax
    0x2cc5e2d: cmp    rbx,r15
    0x2cc5e30: je     2cc5ea1
    0x2cc5e32: mov    r12d,0x1
    0x2cc5e38: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cc5e40: movzx  esi,WORD PTR [rbx]
    0x2cc5e43: mov    rdi,r14
    0x2cc5e46: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5e4b: lea    ebp,[r12+0x1]
    0x2cc5e50: mov    esi,0xfffffffe
    0x2cc5e55: mov    rdi,r14
    0x2cc5e58: mov    edx,r12d
    0x2cc5e5b: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc5e60: add    rbx,0x2
    0x2cc5e64: mov    r12d,ebp
    0x2cc5e67: cmp    r15,rbx
    0x2cc5e6a: jne    2cc5e40
    0x2cc5e6c: jmp    2cc5ea1
    0x2cc5e6e: mov    esi,0x1
    0x2cc5e73: xor    edx,edx
    0x2cc5e75: mov    rdi,r14
    0x2cc5e78: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc5e7d: mov    rdi,r15
    0x2cc5e80: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2cc5e85: mov    rdi,r14
    0x2cc5e88: mov    esi,eax
    0x2cc5e8a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5e8f: mov    esi,0xfffffffe
    0x2cc5e94: mov    edx,0x1
    0x2cc5e99: mov    rdi,r14
    0x2cc5e9c: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc5ea1: mov    eax,0x1
    0x2cc5ea6: add    rsp,0x10
    0x2cc5eaa: pop    rbx
    0x2cc5eab: pop    r12
    0x2cc5ead: pop    r14
    0x2cc5eaf: pop    r15
    0x2cc5eb1: pop    rbp
    0x2cc5eb2: ret
    */
    throw "TODO: reconstruct 0x2cc5db0";
}
#endif // XP2 scaffold
