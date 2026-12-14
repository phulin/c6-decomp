
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameEconomicManager
// XP2 pending 0x278c310
GameCore::Cache::Lua::IGameEconomicManager::IGameEconomicManager() {
    /* XP2 assembly
    0x278c310: mov    rax,QWORD PTR [rip+0x1380ff9]        # 3b0d310 <vtable for GameCore::Cache::Lua::IGameEconomicManager+0x56a10>
    0x278c317: add    rax,0x10
    0x278c31b: mov    QWORD PTR [rdi],rax
    0x278c31e: ret
    */
    throw "TODO: reconstruct 0x278c310";
}
// XP2 pending 0x278bc40
void GameCore::Cache::Lua::IGameEconomicManager::Register(lua_State * L) {
    /* XP2 assembly
    0x278bc40: push   r14
    0x278bc42: push   rbx
    0x278bc43: push   rax
    0x278bc44: mov    r14,QWORD PTR [rip+0x137a055]        # 3b05ca0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::ms_pkInitializer-0xfce90>
    0x278bc4b: cmp    QWORD PTR [r14],0x0
    0x278bc4f: je     278bc59
    0x278bc51: add    rsp,0x8
    0x278bc55: pop    rbx
    0x278bc56: pop    r14
    0x278bc58: ret
    0x278bc59: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x278bc5e: lea    rdx,[rip+0x7819b9]        # 2f0d61e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x5e>
    0x278bc65: mov    edi,0x8
    0x278bc6a: mov    ecx,0x19
    0x278bc6f: mov    r8d,0x33
    0x278bc75: xor    r9d,r9d
    0x278bc78: mov    esi,eax
    0x278bc7a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x278bc7f: mov    rbx,rax
    0x278bc82: mov    QWORD PTR [rbx],0x0
    0x278bc89: mov    rdi,rbx
    0x278bc8c: call   1eb85c0 <GameCore::Cache::Lua::IGameEconomicManager::IGameEconomicManager()@plt>
    0x278bc91: mov    rdi,QWORD PTR [r14]
    0x278bc94: mov    QWORD PTR [r14],rbx
    0x278bc97: test   rdi,rdi
    0x278bc9a: je     278bc51
    0x278bc9c: add    rsp,0x8
    0x278bca0: pop    rbx
    0x278bca1: pop    r14
    0x278bca3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x278bc40";
}
// XP2 pending 0x278bcc0
void GameCore::Cache::Lua::IGameEconomicManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x278bcc0: push   rbp
    0x278bcc1: push   rbx
    0x278bcc2: push   rax
    0x278bcc3: mov    ebp,edx
    0x278bcc5: mov    rbx,rsi
    0x278bcc8: mov    rsi,QWORD PTR [rip+0x1395ad9]        # 3b217a8 <GameCore::Cache::Lua::IGameEconomicManager::lGetMapResources(lua_State*)+0x1395898>
    0x278bccf: lea    rcx,[rip+0x7819a2]        # 2f0d678 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xb8>
    0x278bcd6: xor    edx,edx
    0x278bcd8: xor    r8d,r8d
    0x278bcdb: mov    rdi,rbx
    0x278bcde: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bce3: lea    rdx,[rip+0x78198f]        # 2f0d679 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xb9>
    0x278bcea: mov    rdi,rbx
    0x278bced: mov    esi,ebp
    0x278bcef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bcf4: mov    rsi,QWORD PTR [rip+0x1386555]        # 3b12250 <GameCore::Cache::Lua::IGameEconomicManager::lGetNumControlledResources(lua_State*)+0x1386280>
    0x278bcfb: lea    rcx,[rip+0x781987]        # 2f0d689 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xc9>
    0x278bd02: xor    edx,edx
    0x278bd04: xor    r8d,r8d
    0x278bd07: mov    rdi,rbx
    0x278bd0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bd0f: lea    rdx,[rip+0x781974]        # 2f0d68a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xca>
    0x278bd16: mov    rdi,rbx
    0x278bd19: mov    esi,ebp
    0x278bd1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bd20: mov    rsi,QWORD PTR [rip+0x137b829]        # 3b07550 <GameCore::Cache::Lua::IGameEconomicManager::lGetPlayerIndustries(lua_State*)+0x137b520>
    0x278bd27: lea    rcx,[rip+0x781976]        # 2f0d6a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xe4>
    0x278bd2e: xor    edx,edx
    0x278bd30: xor    r8d,r8d
    0x278bd33: mov    rdi,rbx
    0x278bd36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bd3b: lea    rdx,[rip+0x781963]        # 2f0d6a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xe5>
    0x278bd42: mov    rdi,rbx
    0x278bd45: mov    esi,ebp
    0x278bd47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bd4c: mov    rsi,QWORD PTR [rip+0x1384ae5]        # 3b10838 <GameCore::Cache::Lua::IGameEconomicManager::lGetPlayerCorporations(lua_State*)+0x1384738>
    0x278bd53: lea    rcx,[rip+0x78195f]        # 2f0d6b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xf9>
    0x278bd5a: xor    edx,edx
    0x278bd5c: xor    r8d,r8d
    0x278bd5f: mov    rdi,rbx
    0x278bd62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bd67: lea    rdx,[rip+0x78194c]        # 2f0d6ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0xfa>
    0x278bd6e: mov    rdi,rbx
    0x278bd71: mov    esi,ebp
    0x278bd73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bd78: mov    rsi,QWORD PTR [rip+0x137a229]        # 3b05fa8 <GameCore::Cache::Lua::IGameEconomicManager::lGetResourceMonopolyPlayer(lua_State*)+0x1379dd8>
    0x278bd7f: lea    rcx,[rip+0x78194a]        # 2f0d6d0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x110>
    0x278bd86: xor    edx,edx
    0x278bd88: xor    r8d,r8d
    0x278bd8b: mov    rdi,rbx
    0x278bd8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bd93: lea    rdx,[rip+0x781937]        # 2f0d6d1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x111>
    0x278bd9a: mov    rdi,rbx
    0x278bd9d: mov    esi,ebp
    0x278bd9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bda4: mov    rsi,QWORD PTR [rip+0x138f2bd]        # 3b1b068 <GameCore::Cache::Lua::IGameEconomicManager::lIsResourceMonopoly(lua_State*)+0x138ee48>
    0x278bdab: lea    rcx,[rip+0x781939]        # 2f0d6eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x12b>
    0x278bdb2: xor    edx,edx
    0x278bdb4: xor    r8d,r8d
    0x278bdb7: mov    rdi,rbx
    0x278bdba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bdbf: lea    rdx,[rip+0x781926]        # 2f0d6ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x12c>
    0x278bdc6: mov    rdi,rbx
    0x278bdc9: mov    esi,ebp
    0x278bdcb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bdd0: mov    rsi,QWORD PTR [rip+0x1391c11]        # 3b1d9e8 <GameCore::Cache::Lua::IGameEconomicManager::lCanHaveIndustry(lua_State*)+0x13916b8>
    0x278bdd7: lea    rcx,[rip+0x781921]        # 2f0d6ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x13f>
    0x278bdde: xor    edx,edx
    0x278bde0: xor    r8d,r8d
    0x278bde3: mov    rdi,rbx
    0x278bde6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bdeb: lea    rdx,[rip+0x78190e]        # 2f0d700 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x140>
    0x278bdf2: mov    rdi,rbx
    0x278bdf5: mov    esi,ebp
    0x278bdf7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bdfc: mov    rsi,QWORD PTR [rip+0x137c625]        # 3b08428 <GameCore::Cache::Lua::IGameEconomicManager::lCanHaveCorporation(lua_State*)+0x137c0e8>
    0x278be03: lea    rcx,[rip+0x781906]        # 2f0d710 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x150>
    0x278be0a: xor    edx,edx
    0x278be0c: xor    r8d,r8d
    0x278be0f: mov    rdi,rbx
    0x278be12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278be17: lea    rdx,[rip+0x7818f3]        # 2f0d711 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x151>
    0x278be1e: mov    rdi,rbx
    0x278be21: mov    esi,ebp
    0x278be23: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278be28: mov    rsi,QWORD PTR [rip+0x13906f1]        # 3b1c520 <GameCore::Cache::Lua::IGameEconomicManager::lHasIndustry(lua_State*)+0x13901d0>
    0x278be2f: lea    rcx,[rip+0x7818ee]        # 2f0d724 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x164>
    0x278be36: xor    edx,edx
    0x278be38: xor    r8d,r8d
    0x278be3b: mov    rdi,rbx
    0x278be3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278be43: lea    rdx,[rip+0x7818db]        # 2f0d725 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x165>
    0x278be4a: mov    rdi,rbx
    0x278be4d: mov    esi,ebp
    0x278be4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278be54: mov    rsi,QWORD PTR [rip+0x13856a5]        # 3b11500 <GameCore::Cache::Lua::IGameEconomicManager::lHasCorporation(lua_State*)+0x13851a0>
    0x278be5b: lea    rcx,[rip+0x7818cf]        # 2f0d731 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x171>
    0x278be62: xor    edx,edx
    0x278be64: xor    r8d,r8d
    0x278be67: mov    rdi,rbx
    0x278be6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278be6f: lea    rdx,[rip+0x7818bc]        # 2f0d732 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x172>
    0x278be76: mov    rdi,rbx
    0x278be79: mov    esi,ebp
    0x278be7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278be80: mov    rsi,QWORD PTR [rip+0x1380149]        # 3b0bfd0 <GameCore::Cache::Lua::IGameEconomicManager::lHasIndustryOf(lua_State*)+0x137fc60>
    0x278be87: lea    rcx,[rip+0x7818b3]        # 2f0d741 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x181>
    0x278be8e: xor    edx,edx
    0x278be90: xor    r8d,r8d
    0x278be93: mov    rdi,rbx
    0x278be96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278be9b: lea    rdx,[rip+0x7818a0]        # 2f0d742 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x182>
    0x278bea2: mov    rdi,rbx
    0x278bea5: mov    esi,ebp
    0x278bea7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278beac: mov    rsi,QWORD PTR [rip+0x139347d]        # 3b1f330 <GameCore::Cache::Lua::IGameEconomicManager::lHasCorporationOf(lua_State*)+0x1392fb0>
    0x278beb3: lea    rcx,[rip+0x781896]        # 2f0d750 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x190>
    0x278beba: xor    edx,edx
    0x278bebc: xor    r8d,r8d
    0x278bebf: mov    rdi,rbx
    0x278bec2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bec7: lea    rdx,[rip+0x781883]        # 2f0d751 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x191>
    0x278bece: mov    rdi,rbx
    0x278bed1: mov    esi,ebp
    0x278bed3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x278bed8: mov    rsi,QWORD PTR [rip+0x1384451]        # 3b10330 <GameCore::Cache::Lua::IGameEconomicManager::lGetCorporationName(lua_State*)+0x13840c0>
    0x278bedf: lea    rcx,[rip+0x78187c]        # 2f0d762 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x1a2>
    0x278bee6: xor    edx,edx
    0x278bee8: xor    r8d,r8d
    0x278beeb: mov    rdi,rbx
    0x278beee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278bef3: lea    rdx,[rip+0x781869]        # 2f0d763 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>+0x1a3>
    0x278befa: mov    rdi,rbx
    0x278befd: mov    esi,ebp
    0x278beff: add    rsp,0x8
    0x278bf03: pop    rbx
    0x278bf04: pop    rbp
    0x278bf05: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x278bcc0";
}
// XP2 pending 0x278bcb0
void GameCore::Cache::Lua::IGameEconomicManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x278bcb0: jmp    1e87070 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x278bcb0";
}
// XP2 pending 0x278b230
const char * GameCore::Cache::Lua::IGameEconomicManager::GetTypeName() {
    /* XP2 assembly
    0x278b230: lea    rax,[rip+0x7820f6]        # 2f0d32d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x4dd>
    0x278b237: ret
    */
    throw "TODO: reconstruct 0x278b230";
}
// XP2 pending 0x278bf10
int32 GameCore::Cache::Lua::IGameEconomicManager::lGetMapResources(lua_State * L) {
    /* XP2 assembly
    0x278bf10: push   rbp
    0x278bf11: push   r14
    0x278bf13: push   rbx
    0x278bf14: sub    rsp,0x20
    0x278bf18: mov    rbx,rdi
    0x278bf1b: mov    esi,0x1
    0x278bf20: mov    edx,0x1
    0x278bf25: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278bf2a: mov    rbp,rax
    0x278bf2d: mov    r14,rsp
    0x278bf30: mov    rdi,r14
    0x278bf33: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278bf38: mov    rdi,rbp
    0x278bf3b: mov    rsi,r14
    0x278bf3e: call   1ed9660 <GameCore::Cache::Game::Economic::Manager::GetMapResourceList(eastl::vector<int, eastl::allocator>&) const@plt>
    0x278bf43: mov    rdi,rsp
    0x278bf46: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278bf4b: xor    edx,edx
    0x278bf4d: mov    rdi,rbx
    0x278bf50: mov    esi,eax
    0x278bf52: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278bf57: mov    rdi,rsp
    0x278bf5a: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278bf5f: test   eax,eax
    0x278bf61: je     278bfa2
    0x278bf63: xor    ebp,ebp
    0x278bf65: mov    r14,rsp
    0x278bf68: nop    DWORD PTR [rax+rax*1+0x0]
    0x278bf70: mov    rdi,r14
    0x278bf73: mov    esi,ebp
    0x278bf75: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278bf7a: mov    esi,DWORD PTR [rax]
    0x278bf7c: mov    rdi,rbx
    0x278bf7f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278bf84: mov    esi,0xfffffffe
    0x278bf89: mov    rdi,rbx
    0x278bf8c: mov    edx,ebp
    0x278bf8e: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278bf93: add    ebp,0x1
    0x278bf96: mov    rdi,r14
    0x278bf99: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278bf9e: cmp    ebp,eax
    0x278bfa0: jb     278bf70
    0x278bfa2: mov    rdi,rsp
    0x278bfa5: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278bfaa: mov    eax,0x1
    0x278bfaf: add    rsp,0x20
    0x278bfb3: pop    rbx
    0x278bfb4: pop    r14
    0x278bfb6: pop    rbp
    0x278bfb7: ret
    0x278bfb8: jmp    278bfba
    0x278bfba: mov    rbx,rax
    0x278bfbd: mov    rdi,rsp
    0x278bfc0: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278bfc5: mov    rdi,rbx
    0x278bfc8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278bf10";
}
// XP2 pending 0x278bfd0
int32 GameCore::Cache::Lua::IGameEconomicManager::lGetNumControlledResources(lua_State * L) {
    /* XP2 assembly
    0x278bfd0: push   rbp
    0x278bfd1: push   r14
    0x278bfd3: push   rbx
    0x278bfd4: mov    rbx,rdi
    0x278bfd7: mov    esi,0x1
    0x278bfdc: mov    edx,0x1
    0x278bfe1: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278bfe6: mov    r14,rax
    0x278bfe9: mov    esi,0x2
    0x278bfee: mov    rdi,rbx
    0x278bff1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278bff6: mov    ebp,eax
    0x278bff8: mov    esi,0x3
    0x278bffd: mov    rdi,rbx
    0x278c000: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c005: mov    rdi,r14
    0x278c008: mov    esi,ebp
    0x278c00a: mov    edx,eax
    0x278c00c: call   1f2f260 <GameCore::Cache::Game::Economic::Manager::GetNumControlledResources(GameCore::PlayerTypes, GameCore::ResourceTypes) const@plt>
    0x278c011: mov    rdi,rbx
    0x278c014: mov    esi,eax
    0x278c016: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278c01b: mov    eax,0x1
    0x278c020: pop    rbx
    0x278c021: pop    r14
    0x278c023: pop    rbp
    0x278c024: ret
    */
    throw "TODO: reconstruct 0x278bfd0";
}
// XP2 pending 0x278c030
int32 GameCore::Cache::Lua::IGameEconomicManager::lGetPlayerIndustries(lua_State * L) {
    /* XP2 assembly
    0x278c030: push   rbp
    0x278c031: push   r15
    0x278c033: push   r14
    0x278c035: push   rbx
    0x278c036: sub    rsp,0x28
    0x278c03a: mov    rbx,rdi
    0x278c03d: mov    esi,0x1
    0x278c042: mov    edx,0x1
    0x278c047: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c04c: mov    r14,rax
    0x278c04f: mov    esi,0x2
    0x278c054: mov    rdi,rbx
    0x278c057: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c05c: mov    ebp,eax
    0x278c05e: lea    r15,[rsp+0x8]
    0x278c063: mov    rdi,r15
    0x278c066: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278c06b: mov    rdi,r14
    0x278c06e: mov    esi,ebp
    0x278c070: mov    rdx,r15
    0x278c073: call   1ea6720 <GameCore::Cache::Game::Economic::Manager::GetPlayerIndustries(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278c078: lea    rdi,[rsp+0x8]
    0x278c07d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278c082: test   eax,eax
    0x278c084: je     278c0c2
    0x278c086: xor    ebp,ebp
    0x278c088: lea    r14,[rsp+0x8]
    0x278c08d: nop    DWORD PTR [rax]
    0x278c090: mov    rdi,r14
    0x278c093: mov    esi,ebp
    0x278c095: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278c09a: mov    esi,DWORD PTR [rax]
    0x278c09c: mov    rdi,rbx
    0x278c09f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278c0a4: mov    esi,0xfffffffe
    0x278c0a9: mov    rdi,rbx
    0x278c0ac: mov    edx,ebp
    0x278c0ae: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278c0b3: add    ebp,0x2
    0x278c0b6: mov    rdi,r14
    0x278c0b9: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278c0be: cmp    ebp,eax
    0x278c0c0: jb     278c090
    0x278c0c2: lea    rdi,[rsp+0x8]
    0x278c0c7: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278c0cc: mov    eax,0x1
    0x278c0d1: add    rsp,0x28
    0x278c0d5: pop    rbx
    0x278c0d6: pop    r14
    0x278c0d8: pop    r15
    0x278c0da: pop    rbp
    0x278c0db: ret
    0x278c0dc: jmp    278c0de
    0x278c0de: mov    rbx,rax
    0x278c0e1: lea    rdi,[rsp+0x8]
    0x278c0e6: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278c0eb: mov    rdi,rbx
    0x278c0ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278c030";
}
// XP2 pending 0x278c100
int32 GameCore::Cache::Lua::IGameEconomicManager::lGetPlayerCorporations(lua_State * L) {
    /* XP2 assembly
    0x278c100: push   rbp
    0x278c101: push   r15
    0x278c103: push   r14
    0x278c105: push   rbx
    0x278c106: sub    rsp,0x28
    0x278c10a: mov    rbx,rdi
    0x278c10d: mov    esi,0x1
    0x278c112: mov    edx,0x1
    0x278c117: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c11c: mov    r14,rax
    0x278c11f: mov    esi,0x2
    0x278c124: mov    rdi,rbx
    0x278c127: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c12c: mov    ebp,eax
    0x278c12e: lea    r15,[rsp+0x8]
    0x278c133: mov    rdi,r15
    0x278c136: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x278c13b: mov    rdi,r14
    0x278c13e: mov    esi,ebp
    0x278c140: mov    rdx,r15
    0x278c143: call   1f421c0 <GameCore::Cache::Game::Economic::Manager::GetPlayerCorporations(GameCore::PlayerTypes, eastl::vector<int, eastl::allocator>&) const@plt>
    0x278c148: lea    rdi,[rsp+0x8]
    0x278c14d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278c152: test   eax,eax
    0x278c154: je     278c192
    0x278c156: xor    ebp,ebp
    0x278c158: lea    r14,[rsp+0x8]
    0x278c15d: nop    DWORD PTR [rax]
    0x278c160: mov    rdi,r14
    0x278c163: mov    esi,ebp
    0x278c165: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x278c16a: mov    esi,DWORD PTR [rax]
    0x278c16c: mov    rdi,rbx
    0x278c16f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278c174: mov    esi,0xfffffffe
    0x278c179: mov    rdi,rbx
    0x278c17c: mov    edx,ebp
    0x278c17e: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x278c183: add    ebp,0x2
    0x278c186: mov    rdi,r14
    0x278c189: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x278c18e: cmp    ebp,eax
    0x278c190: jb     278c160
    0x278c192: lea    rdi,[rsp+0x8]
    0x278c197: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278c19c: mov    eax,0x1
    0x278c1a1: add    rsp,0x28
    0x278c1a5: pop    rbx
    0x278c1a6: pop    r14
    0x278c1a8: pop    r15
    0x278c1aa: pop    rbp
    0x278c1ab: ret
    0x278c1ac: jmp    278c1ae
    0x278c1ae: mov    rbx,rax
    0x278c1b1: lea    rdi,[rsp+0x8]
    0x278c1b6: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x278c1bb: mov    rdi,rbx
    0x278c1be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278c100";
}
// XP2 pending 0x278c1d0
int32 GameCore::Cache::Lua::IGameEconomicManager::lGetResourceMonopolyPlayer(lua_State * L) {
    /* XP2 assembly
    0x278c1d0: push   r14
    0x278c1d2: push   rbx
    0x278c1d3: push   rax
    0x278c1d4: mov    rbx,rdi
    0x278c1d7: mov    esi,0x1
    0x278c1dc: mov    edx,0x1
    0x278c1e1: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c1e6: mov    r14,rax
    0x278c1e9: mov    esi,0x2
    0x278c1ee: mov    rdi,rbx
    0x278c1f1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c1f6: cmp    eax,0xffffffff
    0x278c1f9: je     278c20f
    0x278c1fb: mov    rdi,r14
    0x278c1fe: mov    esi,eax
    0x278c200: call   1f1ff20 <GameCore::Cache::Game::Economic::Manager::GetResourceMonopolyPlayer(GameCore::ResourceTypes) const@plt>
    0x278c205: mov    rdi,rbx
    0x278c208: mov    esi,eax
    0x278c20a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278c20f: mov    eax,0x1
    0x278c214: add    rsp,0x8
    0x278c218: pop    rbx
    0x278c219: pop    r14
    0x278c21b: ret
    */
    throw "TODO: reconstruct 0x278c1d0";
}
// XP2 pending 0x278c220
int32 GameCore::Cache::Lua::IGameEconomicManager::lIsResourceMonopoly(lua_State * L) {
    /* XP2 assembly
    0x278c220: push   r14
    0x278c222: push   rbx
    0x278c223: push   rax
    0x278c224: mov    rbx,rdi
    0x278c227: mov    esi,0x1
    0x278c22c: mov    edx,0x1
    0x278c231: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c236: mov    r14,rax
    0x278c239: mov    esi,0x2
    0x278c23e: mov    rdi,rbx
    0x278c241: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c246: cmp    eax,0xffffffff
    0x278c249: je     278c260
    0x278c24b: mov    rdi,r14
    0x278c24e: mov    esi,eax
    0x278c250: call   1e86990 <GameCore::Cache::Game::Economic::Manager::IsResourceMonopoly(GameCore::ResourceTypes) const@plt>
    0x278c255: movzx  esi,al
    0x278c258: mov    rdi,rbx
    0x278c25b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x278c260: mov    eax,0x1
    0x278c265: add    rsp,0x8
    0x278c269: pop    rbx
    0x278c26a: pop    r14
    0x278c26c: ret
    */
    throw "TODO: reconstruct 0x278c220";
}
// XP2 pending 0x278c270
int32 GameCore::Cache::Lua::IGameEconomicManager::lGetCorporationName(lua_State * L) {
    /* XP2 assembly
    0x278c270: push   rbp
    0x278c271: push   r15
    0x278c273: push   r14
    0x278c275: push   rbx
    0x278c276: push   rax
    0x278c277: mov    rbx,rdi
    0x278c27a: mov    esi,0x1
    0x278c27f: mov    edx,0x1
    0x278c284: call   1e425c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x278c289: mov    r14,rax
    0x278c28c: mov    esi,0x2
    0x278c291: mov    rdi,rbx
    0x278c294: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c299: mov    ebp,eax
    0x278c29b: mov    esi,0x3
    0x278c2a0: mov    rdi,rbx
    0x278c2a3: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x278c2a8: cmp    ebp,0xffffffff
    0x278c2ab: je     278c2df
    0x278c2ad: cmp    eax,0xffffffff
    0x278c2b0: je     278c2df
    0x278c2b2: mov    r15,rsp
    0x278c2b5: mov    rdi,r15
    0x278c2b8: mov    rsi,r14
    0x278c2bb: mov    edx,ebp
    0x278c2bd: mov    ecx,eax
    0x278c2bf: call   1e84fd0 <GameCore::Cache::Game::Economic::Manager::GetCorporationName(GameCore::PlayerTypes, GameCore::ResourceTypes) const@plt>
    0x278c2c4: mov    rdi,r15
    0x278c2c7: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x278c2cc: mov    rdi,rbx
    0x278c2cf: mov    rsi,rax
    0x278c2d2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x278c2d7: mov    rdi,rsp
    0x278c2da: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x278c2df: mov    eax,0x1
    0x278c2e4: add    rsp,0x8
    0x278c2e8: pop    rbx
    0x278c2e9: pop    r14
    0x278c2eb: pop    r15
    0x278c2ed: pop    rbp
    0x278c2ee: ret
    0x278c2ef: mov    rbx,rax
    0x278c2f2: mov    rdi,rsp
    0x278c2f5: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x278c2fa: mov    rdi,rbx
    0x278c2fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x278c270";
}
// XP2 pending 0x278c330
int32 GameCore::Cache::Lua::IGameEconomicManager::lCanHaveIndustry(lua_State * L) {
    /* XP2 assembly
    0x278c330: mov    rsi,QWORD PTR [rip+0x1391229]        # 3b1d560 <GameCore::Cache::Game::Economic::Manager::CanHaveIndustry(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13d5220>
    0x278c337: xor    edx,edx
    0x278c339: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278c330";
}
// XP2 pending 0x278c340
int32 GameCore::Cache::Lua::IGameEconomicManager::lCanHaveCorporation(lua_State * L) {
    /* XP2 assembly
    0x278c340: mov    rsi,QWORD PTR [rip+0x1395179]        # 3b214c0 <GameCore::Cache::Game::Economic::Manager::CanHaveCorporation(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13d9130>
    0x278c347: xor    edx,edx
    0x278c349: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278c340";
}
// XP2 pending 0x278c350
int32 GameCore::Cache::Lua::IGameEconomicManager::lHasIndustry(lua_State * L) {
    /* XP2 assembly
    0x278c350: mov    rsi,QWORD PTR [rip+0x137b5c1]        # 3b07918 <GameCore::Cache::Game::Economic::Manager::HasIndustry(GameCore::PlayerTypes) const+0x13bf798>
    0x278c357: xor    edx,edx
    0x278c359: jmp    1ecad70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278c350";
}
// XP2 pending 0x278c360
int32 GameCore::Cache::Lua::IGameEconomicManager::lHasCorporation(lua_State * L) {
    /* XP2 assembly
    0x278c360: mov    rsi,QWORD PTR [rip+0x13826f9]        # 3b0ea60 <GameCore::Cache::Game::Economic::Manager::HasCorporation(GameCore::PlayerTypes) const+0x13c6890>
    0x278c367: xor    edx,edx
    0x278c369: jmp    1ecad70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278c360";
}
// XP2 pending 0x278c370
int32 GameCore::Cache::Lua::IGameEconomicManager::lHasIndustryOf(lua_State * L) {
    /* XP2 assembly
    0x278c370: mov    rsi,QWORD PTR [rip+0x137f1b1]        # 3b0b528 <GameCore::Cache::Game::Economic::Manager::HasIndustryOf(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13c32d8>
    0x278c377: xor    edx,edx
    0x278c379: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278c370";
}
// XP2 pending 0x278c380
int32 GameCore::Cache::Lua::IGameEconomicManager::lHasCorporationOf(lua_State * L) {
    /* XP2 assembly
    0x278c380: mov    rsi,QWORD PTR [rip+0x137f599]        # 3b0b920 <GameCore::Cache::Game::Economic::Manager::HasCorporationOf(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13c3670>
    0x278c387: xor    edx,edx
    0x278c389: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x278c380";
}
#endif // XP2 scaffold
