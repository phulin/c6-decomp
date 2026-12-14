
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::ICity
// XP2 pending 0x280db30
GameCore::Cache::Lua::XP1::ICity::ICity() {
    /* XP2 assembly
    0x280db30: push   rbx
    0x280db31: mov    rbx,rdi
    0x280db34: call   1eba9a0 <GameCore::Cache::Lua::ICity::ICity()@plt>
    0x280db39: mov    rax,QWORD PTR [rip+0x1307178]        # 3b14cb8 <vtable for GameCore::Cache::Lua::XP1::ICity+0x5c3c8>
    0x280db40: add    rax,0x10
    0x280db44: mov    QWORD PTR [rbx],rax
    0x280db47: pop    rbx
    0x280db48: ret
    */
    throw "TODO: reconstruct 0x280db30";
}
// XP2 pending 0x280d800
void GameCore::Cache::Lua::XP1::ICity::Register(lua_State * L) {
    /* XP2 assembly
    0x280d800: push   r14
    0x280d802: push   rbx
    0x280d803: push   rax
    0x280d804: mov    r14,QWORD PTR [rip+0x12fd08d]        # 3b0a898 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::ms_pkInitializer-0xf80c8>
    0x280d80b: cmp    QWORD PTR [r14],0x0
    0x280d80f: je     280d819
    0x280d811: add    rsp,0x8
    0x280d815: pop    rbx
    0x280d816: pop    r14
    0x280d818: ret
    0x280d819: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280d81e: lea    rdx,[rip+0x70878e]        # 2f15fb3 <typeinfo name for GameCore::Cache::Congress::Manager+0x23>
    0x280d825: mov    edi,0x8
    0x280d82a: mov    ecx,0x26
    0x280d82f: mov    r8d,0x33
    0x280d835: xor    r9d,r9d
    0x280d838: mov    esi,eax
    0x280d83a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280d83f: mov    rbx,rax
    0x280d842: mov    QWORD PTR [rbx],0x0
    0x280d849: mov    rdi,rbx
    0x280d84c: call   1f2d9a0 <GameCore::Cache::Lua::XP1::ICity::ICity()@plt>
    0x280d851: mov    rdi,QWORD PTR [r14]
    0x280d854: mov    QWORD PTR [r14],rbx
    0x280d857: test   rdi,rdi
    0x280d85a: je     280d811
    0x280d85c: add    rsp,0x8
    0x280d860: pop    rbx
    0x280d861: pop    r14
    0x280d863: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280d800";
}
// XP2 pending 0x280d870
void GameCore::Cache::Lua::XP1::ICity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280d870: push   rbp
    0x280d871: push   rbx
    0x280d872: push   rax
    0x280d873: mov    ebp,edx
    0x280d875: mov    rbx,rsi
    0x280d878: call   1ee64e0 <GameCore::Cache::Lua::ICity::PushMethods(lua_State*, int)@plt>
    0x280d87d: mov    rsi,QWORD PTR [rip+0x1312f5c]        # 3b207e0 <GameCore::Cache::Lua::XP1::ICity::lGetCulturalIdentity(lua_State*)+0x1312ea0>
    0x280d884: lea    rcx,[rip+0x70877d]        # 2f16008 <typeinfo name for GameCore::Cache::Congress::Manager+0x78>
    0x280d88b: xor    edx,edx
    0x280d88d: xor    r8d,r8d
    0x280d890: mov    rdi,rbx
    0x280d893: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280d898: lea    rdx,[rip+0x70876a]        # 2f16009 <typeinfo name for GameCore::Cache::Congress::Manager+0x79>
    0x280d89f: mov    rdi,rbx
    0x280d8a2: mov    esi,ebp
    0x280d8a4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280d8a9: mov    rsi,QWORD PTR [rip+0x1307d78]        # 3b15628 <GameCore::Cache::Lua::XP1::ICity::lGetLoyaltyAdvice(lua_State*)+0x1307cb8>
    0x280d8b0: lea    rcx,[rip+0x708766]        # 2f1601d <typeinfo name for GameCore::Cache::Congress::Manager+0x8d>
    0x280d8b7: xor    edx,edx
    0x280d8b9: xor    r8d,r8d
    0x280d8bc: mov    rdi,rbx
    0x280d8bf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280d8c4: lea    rdx,[rip+0x708753]        # 2f1601e <typeinfo name for GameCore::Cache::Congress::Manager+0x8e>
    0x280d8cb: mov    rdi,rbx
    0x280d8ce: mov    esi,ebp
    0x280d8d0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280d8d5: mov    rsi,QWORD PTR [rip+0x130b014]        # 3b188f0 <GameCore::Cache::Lua::XP1::ICity::lGetAssignedGovernor(lua_State*)+0x130af10>
    0x280d8dc: lea    rcx,[rip+0x7039f3]        # 2f112d6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x146>
    0x280d8e3: xor    edx,edx
    0x280d8e5: xor    r8d,r8d
    0x280d8e8: mov    rdi,rbx
    0x280d8eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280d8f0: lea    rdx,[rip+0x7039e0]        # 2f112d7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>+0x147>
    0x280d8f7: mov    rdi,rbx
    0x280d8fa: mov    esi,ebp
    0x280d8fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280d901: mov    rsi,QWORD PTR [rip+0x130ebc8]        # 3b1c4d0 <GameCore::Cache::Lua::XP1::ICity::lGetAllAssignedGovernors(lua_State*)+0x130ea70>
    0x280d908: lea    rcx,[rip+0x708720]        # 2f1602f <typeinfo name for GameCore::Cache::Congress::Manager+0x9f>
    0x280d90f: xor    edx,edx
    0x280d911: xor    r8d,r8d
    0x280d914: mov    rdi,rbx
    0x280d917: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280d91c: lea    rdx,[rip+0x70870d]        # 2f16030 <typeinfo name for GameCore::Cache::Congress::Manager+0xa0>
    0x280d923: mov    rdi,rbx
    0x280d926: mov    esi,ebp
    0x280d928: add    rsp,0x8
    0x280d92c: pop    rbx
    0x280d92d: pop    rbp
    0x280d92e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280d870";
}
// XP2 pending 0x280d940
int32 GameCore::Cache::Lua::XP1::ICity::lGetCulturalIdentity(lua_State * L) {
    /* XP2 assembly
    0x280d940: push   rbx
    0x280d941: mov    rbx,rdi
    0x280d944: mov    esi,0x1
    0x280d949: mov    edx,0x1
    0x280d94e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280d953: mov    rdi,rax
    0x280d956: call   1f9d490 <GameCore::Cache::City::Instance::EditCulturalIdentity()@plt>
    0x280d95b: mov    rdi,rbx
    0x280d95e: mov    rsi,rax
    0x280d961: call   1e25a20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::Push(lua_State*, GameCore::Cache::City::CulturalIdentity*)@plt>
    0x280d966: mov    eax,0x1
    0x280d96b: pop    rbx
    0x280d96c: ret
    */
    throw "TODO: reconstruct 0x280d940";
}
// XP2 pending 0x280d970
int32 GameCore::Cache::Lua::XP1::ICity::lGetLoyaltyAdvice(lua_State * L) {
    /* XP2 assembly
    0x280d970: push   rbx
    0x280d971: sub    rsp,0x20
    0x280d975: mov    rbx,rdi
    0x280d978: mov    esi,0x1
    0x280d97d: mov    edx,0x1
    0x280d982: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280d987: lea    rdi,[rsp+0x8]
    0x280d98c: mov    rsi,rax
    0x280d98f: call   1ee90d0 <GameCore::Cache::City::Instance::GetLoyaltyAdvice() const@plt>
    0x280d994: test   BYTE PTR [rsp+0x8],0x1
    0x280d999: lea    rsi,[rsp+0x9]
    0x280d99e: cmovne rsi,QWORD PTR [rsp+0x18]
    0x280d9a4: mov    rdi,rbx
    0x280d9a7: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280d9ac: lea    rdi,[rsp+0x8]
    0x280d9b1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280d9b6: mov    eax,0x1
    0x280d9bb: add    rsp,0x20
    0x280d9bf: pop    rbx
    0x280d9c0: ret
    0x280d9c1: mov    rbx,rax
    0x280d9c4: lea    rdi,[rsp+0x8]
    0x280d9c9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280d9ce: mov    rdi,rbx
    0x280d9d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280d970";
}
// XP2 pending 0x280d9e0
int32 GameCore::Cache::Lua::XP1::ICity::lGetAssignedGovernor(lua_State * L) {
    /* XP2 assembly
    0x280d9e0: push   rbp
    0x280d9e1: push   r15
    0x280d9e3: push   r14
    0x280d9e5: push   rbx
    0x280d9e6: push   rax
    0x280d9e7: mov    rbx,rdi
    0x280d9ea: mov    r14d,0x1
    0x280d9f0: mov    esi,0x1
    0x280d9f5: mov    edx,0x1
    0x280d9fa: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280d9ff: mov    rbp,rax
    0x280da02: test   rbp,rbp
    0x280da05: je     280da41
    0x280da07: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x280da0c: mov    r15,rax
    0x280da0f: mov    rdi,rbp
    0x280da12: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x280da17: mov    rdi,r15
    0x280da1a: mov    esi,eax
    0x280da1c: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x280da21: mov    rdi,rax
    0x280da24: call   1e9dee0 <GameCore::Cache::Player::Instance::GetGovernors() const@plt>
    0x280da29: mov    rdi,rax
    0x280da2c: mov    rsi,rbp
    0x280da2f: call   1f68910 <GameCore::Cache::Player::Governors::GetAssignedGovernor(GameCore::Cache::City::Instance*) const@plt>
    0x280da34: mov    rdi,rbx
    0x280da37: mov    rsi,rax
    0x280da3a: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x280da3f: jmp    280da44
    0x280da41: xor    r14d,r14d
    0x280da44: mov    eax,r14d
    0x280da47: add    rsp,0x8
    0x280da4b: pop    rbx
    0x280da4c: pop    r14
    0x280da4e: pop    r15
    0x280da50: pop    rbp
    0x280da51: ret
    */
    throw "TODO: reconstruct 0x280d9e0";
}
// XP2 pending 0x280da60
int32 GameCore::Cache::Lua::XP1::ICity::lGetAllAssignedGovernors(lua_State * L) {
    /* XP2 assembly
    0x280da60: push   rbp
    0x280da61: push   r15
    0x280da63: push   r14
    0x280da65: push   r13
    0x280da67: push   r12
    0x280da69: push   rbx
    0x280da6a: push   rax
    0x280da6b: mov    r15,rdi
    0x280da6e: mov    r13d,0x1
    0x280da74: mov    esi,0x1
    0x280da79: mov    edx,0x1
    0x280da7e: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280da83: mov    r14,rax
    0x280da86: test   r14,r14
    0x280da89: je     280db1b
    0x280da8f: xor    esi,esi
    0x280da91: xor    edx,edx
    0x280da93: mov    rdi,r15
    0x280da96: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280da9b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x280daa0: mov    rdi,rax
    0x280daa3: call   1edb130 <GameCore::Cache::Player::Manager::GetAliveMajors() const@plt>
    0x280daa8: mov    rbp,rax
    0x280daab: mov    rdi,rbp
    0x280daae: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x280dab3: mov    rbx,rax
    0x280dab6: mov    rdi,rbp
    0x280dab9: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x280dabe: mov    r12,rax
    0x280dac1: cmp    rbx,r12
    0x280dac4: je     280db1e
    0x280dac6: mov    r13d,0x1
    0x280dacc: nop    DWORD PTR [rax+0x0]
    0x280dad0: mov    rdi,QWORD PTR [rbx]
    0x280dad3: call   1e9dee0 <GameCore::Cache::Player::Instance::GetGovernors() const@plt>
    0x280dad8: mov    rdi,rax
    0x280dadb: mov    rsi,r14
    0x280dade: call   1f68910 <GameCore::Cache::Player::Governors::GetAssignedGovernor(GameCore::Cache::City::Instance*) const@plt>
    0x280dae3: test   rax,rax
    0x280dae6: je     280db0a
    0x280dae8: mov    rdi,r15
    0x280daeb: mov    rsi,rax
    0x280daee: call   1e0fb30 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::Push(lua_State*, GameCore::Cache::Governor::Instance*)@plt>
    0x280daf3: lea    ebp,[r13+0x1]
    0x280daf7: mov    esi,0xfffffffe
    0x280dafc: mov    rdi,r15
    0x280daff: mov    edx,r13d
    0x280db02: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x280db07: mov    r13d,ebp
    0x280db0a: add    rbx,0x8
    0x280db0e: cmp    r12,rbx
    0x280db11: jne    280dad0
    0x280db13: mov    r13d,0x1
    0x280db19: jmp    280db1e
    0x280db1b: xor    r13d,r13d
    0x280db1e: mov    eax,r13d
    0x280db21: add    rsp,0x8
    0x280db25: pop    rbx
    0x280db26: pop    r12
    0x280db28: pop    r13
    0x280db2a: pop    r14
    0x280db2c: pop    r15
    0x280db2e: pop    rbp
    0x280db2f: ret
    */
    throw "TODO: reconstruct 0x280da60";
}
#endif // XP2 scaffold
