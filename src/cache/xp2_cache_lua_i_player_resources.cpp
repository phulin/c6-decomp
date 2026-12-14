
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerResources
// XP2 pending 0x2813fc0
GameCore::Cache::Lua::XP2::IPlayerResources::IPlayerResources() {
    /* XP2 assembly
    0x2813fc0: push   rbx
    0x2813fc1: mov    rbx,rdi
    0x2813fc4: call   1f6fb40 <GameCore::Cache::Lua::IPlayerResources::IPlayerResources()@plt>
    0x2813fc9: mov    rax,QWORD PTR [rip+0x130b790]        # 3b1f760 <vtable for GameCore::Cache::Lua::XP2::IPlayerResources+0x66930>
    0x2813fd0: add    rax,0x10
    0x2813fd4: mov    QWORD PTR [rbx],rax
    0x2813fd7: pop    rbx
    0x2813fd8: ret
    */
    throw "TODO: reconstruct 0x2813fc0";
}
// XP2 pending 0x2813ad0
void GameCore::Cache::Lua::XP2::IPlayerResources::Register(lua_State * L) {
    /* XP2 assembly
    0x2813ad0: push   r14
    0x2813ad2: push   rbx
    0x2813ad3: push   rax
    0x2813ad4: mov    r14,QWORD PTR [rip+0x130bbfd]        # 3b1f6d8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::ms_pkInitializer-0xe3518>
    0x2813adb: cmp    QWORD PTR [r14],0x0
    0x2813adf: je     2813ae9
    0x2813ae1: add    rsp,0x8
    0x2813ae5: pop    rbx
    0x2813ae6: pop    r14
    0x2813ae8: ret
    0x2813ae9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2813aee: lea    rdx,[rip+0x7034b7]        # 2f16fac <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x2c>
    0x2813af5: mov    edi,0x8
    0x2813afa: mov    ecx,0x14
    0x2813aff: mov    r8d,0x33
    0x2813b05: xor    r9d,r9d
    0x2813b08: mov    esi,eax
    0x2813b0a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2813b0f: mov    rbx,rax
    0x2813b12: mov    QWORD PTR [rbx],0x0
    0x2813b19: mov    rdi,rbx
    0x2813b1c: call   1eddca0 <GameCore::Cache::Lua::XP2::IPlayerResources::IPlayerResources()@plt>
    0x2813b21: mov    rdi,QWORD PTR [r14]
    0x2813b24: mov    QWORD PTR [r14],rbx
    0x2813b27: test   rdi,rdi
    0x2813b2a: je     2813ae1
    0x2813b2c: add    rsp,0x8
    0x2813b30: pop    rbx
    0x2813b31: pop    r14
    0x2813b33: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2813ad0";
}
// XP2 pending 0x2813b40
void GameCore::Cache::Lua::XP2::IPlayerResources::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2813b40: push   rbp
    0x2813b41: push   rbx
    0x2813b42: push   rax
    0x2813b43: mov    ebp,edx
    0x2813b45: mov    rbx,rsi
    0x2813b48: call   1edc8f0 <GameCore::Cache::Lua::IPlayerResources::PushMethods(lua_State*, int)@plt>
    0x2813b4d: mov    rsi,QWORD PTR [rip+0x12fc954]        # 3b104a8 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetReservedResourceAmount(lua_State*)+0x12fc7e8>
    0x2813b54: lea    rcx,[rip+0x7034b1]        # 2f1700c <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x8c>
    0x2813b5b: xor    edx,edx
    0x2813b5d: xor    r8d,r8d
    0x2813b60: mov    rdi,rbx
    0x2813b63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813b68: lea    rdx,[rip+0x70349e]        # 2f1700d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x8d>
    0x2813b6f: mov    rdi,rbx
    0x2813b72: mov    esi,ebp
    0x2813b74: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813b79: mov    rsi,QWORD PTR [rip+0x12fe320]        # 3b11ea0 <GameCore::Cache::Lua::XP2::IPlayerResources::lIsResourceBanned(lua_State*)+0x12fe180>
    0x2813b80: lea    rcx,[rip+0x7034a0]        # 2f17027 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xa7>
    0x2813b87: xor    edx,edx
    0x2813b89: xor    r8d,r8d
    0x2813b8c: mov    rdi,rbx
    0x2813b8f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813b94: lea    rdx,[rip+0x70348d]        # 2f17028 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xa8>
    0x2813b9b: mov    rdi,rbx
    0x2813b9e: mov    esi,ebp
    0x2813ba0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813ba5: mov    rsi,QWORD PTR [rip+0x130be64]        # 3b1fa10 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetResourceAccumulationPerTurn(lua_State*)+0x130bc90>
    0x2813bac: lea    rcx,[rip+0x703486]        # 2f17039 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xb9>
    0x2813bb3: xor    edx,edx
    0x2813bb5: xor    r8d,r8d
    0x2813bb8: mov    rdi,rbx
    0x2813bbb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813bc0: lea    rdx,[rip+0x703473]        # 2f1703a <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xba>
    0x2813bc7: mov    rdi,rbx
    0x2813bca: mov    esi,ebp
    0x2813bcc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813bd1: mov    rsi,QWORD PTR [rip+0x12fa920]        # 3b0e4f8 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetResourceImportPerTurn(lua_State*)+0x12fa718>
    0x2813bd8: lea    rcx,[rip+0x70347a]        # 2f17059 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xd9>
    0x2813bdf: xor    edx,edx
    0x2813be1: xor    r8d,r8d
    0x2813be4: mov    rdi,rbx
    0x2813be7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813bec: lea    rdx,[rip+0x703467]        # 2f1705a <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xda>
    0x2813bf3: mov    rdi,rbx
    0x2813bf6: mov    esi,ebp
    0x2813bf8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813bfd: mov    rsi,QWORD PTR [rip+0x1301d24]        # 3b15928 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetBonusResourcePerTurn(lua_State*)+0x1301ae8>
    0x2813c04: lea    rcx,[rip+0x703468]        # 2f17073 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xf3>
    0x2813c0b: xor    edx,edx
    0x2813c0d: xor    r8d,r8d
    0x2813c10: mov    rdi,rbx
    0x2813c13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813c18: lea    rdx,[rip+0x703455]        # 2f17074 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0xf4>
    0x2813c1f: mov    rdi,rbx
    0x2813c22: mov    esi,ebp
    0x2813c24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813c29: mov    rsi,QWORD PTR [rip+0x12f9b98]        # 3b0d7c8 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetUnitResourceDemandPerTurn(lua_State*)+0x12f9928>
    0x2813c30: lea    rcx,[rip+0x703455]        # 2f1708c <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x10c>
    0x2813c37: xor    edx,edx
    0x2813c39: xor    r8d,r8d
    0x2813c3c: mov    rdi,rbx
    0x2813c3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813c44: lea    rdx,[rip+0x703442]        # 2f1708d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x10d>
    0x2813c4b: mov    rdi,rbx
    0x2813c4e: mov    esi,ebp
    0x2813c50: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813c55: mov    rsi,QWORD PTR [rip+0x12f602c]        # 3b09c88 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetPowerResourceDemandPerTurn(lua_State*)+0x12f5d88>
    0x2813c5c: lea    rcx,[rip+0x703447]        # 2f170aa <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x12a>
    0x2813c63: xor    edx,edx
    0x2813c65: xor    r8d,r8d
    0x2813c68: mov    rdi,rbx
    0x2813c6b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813c70: lea    rdx,[rip+0x703434]        # 2f170ab <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x12b>
    0x2813c77: mov    rdi,rbx
    0x2813c7a: mov    esi,ebp
    0x2813c7c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813c81: mov    rsi,QWORD PTR [rip+0x12fd520]        # 3b111a8 <GameCore::Cache::Lua::XP2::IPlayerResources::lGetResourceStockpileCap(lua_State*)+0x12fd248>
    0x2813c88: lea    rcx,[rip+0x70343a]        # 2f170c9 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x149>
    0x2813c8f: xor    edx,edx
    0x2813c91: xor    r8d,r8d
    0x2813c94: mov    rdi,rbx
    0x2813c97: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813c9c: lea    rdx,[rip+0x703427]        # 2f170ca <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x14a>
    0x2813ca3: mov    rdi,rbx
    0x2813ca6: mov    esi,ebp
    0x2813ca8: add    rsp,0x8
    0x2813cac: pop    rbx
    0x2813cad: pop    rbp
    0x2813cae: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2813b40";
}
// XP2 pending 0x2813cc0
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetReservedResourceAmount(lua_State * L) {
    /* XP2 assembly
    0x2813cc0: push   r14
    0x2813cc2: push   rbx
    0x2813cc3: push   rax
    0x2813cc4: mov    rbx,rdi
    0x2813cc7: mov    esi,0x2
    0x2813ccc: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813cd1: mov    rdi,rsp
    0x2813cd4: mov    esi,eax
    0x2813cd6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813cdb: mov    esi,0x1
    0x2813ce0: mov    edx,0x1
    0x2813ce5: mov    rdi,rbx
    0x2813ce8: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813ced: mov    r14,rax
    0x2813cf0: mov    edi,DWORD PTR [rsp]
    0x2813cf3: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813cf8: mov    rdi,r14
    0x2813cfb: mov    esi,eax
    0x2813cfd: call   1e4b130 <GameCore::Cache::Player::Resources::GetReservedResourceAmount(GameCore::ResourceTypes) const@plt>
    0x2813d02: mov    rdi,rbx
    0x2813d05: mov    esi,eax
    0x2813d07: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813d0c: mov    eax,0x1
    0x2813d11: add    rsp,0x8
    0x2813d15: pop    rbx
    0x2813d16: pop    r14
    0x2813d18: ret
    */
    throw "TODO: reconstruct 0x2813cc0";
}
// XP2 pending 0x2813d20
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lIsResourceBanned(lua_State * L) {
    /* XP2 assembly
    0x2813d20: push   r14
    0x2813d22: push   rbx
    0x2813d23: push   rax
    0x2813d24: mov    rbx,rdi
    0x2813d27: mov    esi,0x2
    0x2813d2c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813d31: mov    rdi,rsp
    0x2813d34: mov    esi,eax
    0x2813d36: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813d3b: mov    esi,0x1
    0x2813d40: mov    edx,0x1
    0x2813d45: mov    rdi,rbx
    0x2813d48: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813d4d: mov    r14,rax
    0x2813d50: mov    edi,DWORD PTR [rsp]
    0x2813d53: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813d58: mov    rdi,r14
    0x2813d5b: mov    esi,eax
    0x2813d5d: call   1f99550 <GameCore::Cache::Player::Resources::IsResourceBanned(GameCore::ResourceTypes) const@plt>
    0x2813d62: movzx  esi,al
    0x2813d65: mov    rdi,rbx
    0x2813d68: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2813d6d: mov    eax,0x1
    0x2813d72: add    rsp,0x8
    0x2813d76: pop    rbx
    0x2813d77: pop    r14
    0x2813d79: ret
    */
    throw "TODO: reconstruct 0x2813d20";
}
// XP2 pending 0x2813d80
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetResourceAccumulationPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2813d80: push   r14
    0x2813d82: push   rbx
    0x2813d83: push   rax
    0x2813d84: mov    rbx,rdi
    0x2813d87: mov    esi,0x2
    0x2813d8c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813d91: mov    rdi,rsp
    0x2813d94: mov    esi,eax
    0x2813d96: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813d9b: mov    esi,0x1
    0x2813da0: mov    edx,0x1
    0x2813da5: mov    rdi,rbx
    0x2813da8: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813dad: mov    r14,rax
    0x2813db0: mov    edi,DWORD PTR [rsp]
    0x2813db3: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813db8: mov    rdi,r14
    0x2813dbb: mov    esi,eax
    0x2813dbd: call   1f12620 <GameCore::Cache::Player::Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes) const@plt>
    0x2813dc2: mov    rdi,rbx
    0x2813dc5: mov    esi,eax
    0x2813dc7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813dcc: mov    eax,0x1
    0x2813dd1: add    rsp,0x8
    0x2813dd5: pop    rbx
    0x2813dd6: pop    r14
    0x2813dd8: ret
    */
    throw "TODO: reconstruct 0x2813d80";
}
// XP2 pending 0x2813de0
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetResourceImportPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2813de0: push   r14
    0x2813de2: push   rbx
    0x2813de3: push   rax
    0x2813de4: mov    rbx,rdi
    0x2813de7: mov    esi,0x2
    0x2813dec: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813df1: mov    rdi,rsp
    0x2813df4: mov    esi,eax
    0x2813df6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813dfb: mov    esi,0x1
    0x2813e00: mov    edx,0x1
    0x2813e05: mov    rdi,rbx
    0x2813e08: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813e0d: mov    r14,rax
    0x2813e10: mov    edi,DWORD PTR [rsp]
    0x2813e13: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813e18: mov    rdi,r14
    0x2813e1b: mov    esi,eax
    0x2813e1d: call   1e4bb00 <GameCore::Cache::Player::Resources::GetResourceImportPerTurn(GameCore::ResourceTypes) const@plt>
    0x2813e22: mov    rdi,rbx
    0x2813e25: mov    esi,eax
    0x2813e27: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813e2c: mov    eax,0x1
    0x2813e31: add    rsp,0x8
    0x2813e35: pop    rbx
    0x2813e36: pop    r14
    0x2813e38: ret
    */
    throw "TODO: reconstruct 0x2813de0";
}
// XP2 pending 0x2813e40
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetBonusResourcePerTurn(lua_State * L) {
    /* XP2 assembly
    0x2813e40: push   r14
    0x2813e42: push   rbx
    0x2813e43: push   rax
    0x2813e44: mov    rbx,rdi
    0x2813e47: mov    esi,0x2
    0x2813e4c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813e51: mov    rdi,rsp
    0x2813e54: mov    esi,eax
    0x2813e56: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813e5b: mov    esi,0x1
    0x2813e60: mov    edx,0x1
    0x2813e65: mov    rdi,rbx
    0x2813e68: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813e6d: mov    r14,rax
    0x2813e70: mov    edi,DWORD PTR [rsp]
    0x2813e73: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813e78: mov    rdi,r14
    0x2813e7b: mov    esi,eax
    0x2813e7d: call   1f03650 <GameCore::Cache::Player::Resources::GetBonusResourcePerTurn(GameCore::ResourceTypes) const@plt>
    0x2813e82: mov    rdi,rbx
    0x2813e85: mov    esi,eax
    0x2813e87: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813e8c: mov    eax,0x1
    0x2813e91: add    rsp,0x8
    0x2813e95: pop    rbx
    0x2813e96: pop    r14
    0x2813e98: ret
    */
    throw "TODO: reconstruct 0x2813e40";
}
// XP2 pending 0x2813ea0
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetUnitResourceDemandPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2813ea0: push   r14
    0x2813ea2: push   rbx
    0x2813ea3: push   rax
    0x2813ea4: mov    rbx,rdi
    0x2813ea7: mov    esi,0x2
    0x2813eac: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813eb1: mov    rdi,rsp
    0x2813eb4: mov    esi,eax
    0x2813eb6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813ebb: mov    esi,0x1
    0x2813ec0: mov    edx,0x1
    0x2813ec5: mov    rdi,rbx
    0x2813ec8: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813ecd: mov    r14,rax
    0x2813ed0: mov    edi,DWORD PTR [rsp]
    0x2813ed3: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813ed8: mov    rdi,r14
    0x2813edb: mov    esi,eax
    0x2813edd: call   1ecc0c0 <GameCore::Cache::Player::Resources::GetUnitResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x2813ee2: mov    rdi,rbx
    0x2813ee5: mov    esi,eax
    0x2813ee7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813eec: mov    eax,0x1
    0x2813ef1: add    rsp,0x8
    0x2813ef5: pop    rbx
    0x2813ef6: pop    r14
    0x2813ef8: ret
    */
    throw "TODO: reconstruct 0x2813ea0";
}
// XP2 pending 0x2813f00
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetPowerResourceDemandPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2813f00: push   r14
    0x2813f02: push   rbx
    0x2813f03: push   rax
    0x2813f04: mov    rbx,rdi
    0x2813f07: mov    esi,0x2
    0x2813f0c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813f11: mov    rdi,rsp
    0x2813f14: mov    esi,eax
    0x2813f16: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813f1b: mov    esi,0x1
    0x2813f20: mov    edx,0x1
    0x2813f25: mov    rdi,rbx
    0x2813f28: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813f2d: mov    r14,rax
    0x2813f30: mov    edi,DWORD PTR [rsp]
    0x2813f33: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813f38: mov    rdi,r14
    0x2813f3b: mov    esi,eax
    0x2813f3d: call   1e50920 <GameCore::Cache::Player::Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes) const@plt>
    0x2813f42: mov    rdi,rbx
    0x2813f45: mov    esi,eax
    0x2813f47: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813f4c: mov    eax,0x1
    0x2813f51: add    rsp,0x8
    0x2813f55: pop    rbx
    0x2813f56: pop    r14
    0x2813f58: ret
    */
    throw "TODO: reconstruct 0x2813f00";
}
// XP2 pending 0x2813f60
int32 GameCore::Cache::Lua::XP2::IPlayerResources::lGetResourceStockpileCap(lua_State * L) {
    /* XP2 assembly
    0x2813f60: push   r14
    0x2813f62: push   rbx
    0x2813f63: push   rax
    0x2813f64: mov    rbx,rdi
    0x2813f67: mov    esi,0x2
    0x2813f6c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2813f71: mov    rdi,rsp
    0x2813f74: mov    esi,eax
    0x2813f76: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2813f7b: mov    esi,0x1
    0x2813f80: mov    edx,0x1
    0x2813f85: mov    rdi,rbx
    0x2813f88: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2813f8d: mov    r14,rax
    0x2813f90: mov    edi,DWORD PTR [rsp]
    0x2813f93: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x2813f98: mov    rdi,r14
    0x2813f9b: mov    esi,eax
    0x2813f9d: call   1f04840 <GameCore::Cache::Player::Resources::GetResourceStockpileCap(GameCore::ResourceTypes) const@plt>
    0x2813fa2: mov    rdi,rbx
    0x2813fa5: mov    esi,eax
    0x2813fa7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813fac: mov    eax,0x1
    0x2813fb1: add    rsp,0x8
    0x2813fb5: pop    rbx
    0x2813fb6: pop    r14
    0x2813fb8: ret
    */
    throw "TODO: reconstruct 0x2813f60";
}
#endif // XP2 scaffold
