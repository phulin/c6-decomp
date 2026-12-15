#include "GameCore/Cache/Lua/IGameEconomicManager.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278bc40
void IGameEconomicManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameEconomicManager>();
}

// Linux XP2 RVA 0x278bcc0
void IGameEconomicManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetMapResources", lGetMapResources);
    GameCore::Lua::detail::setMethod(L, t, "GetNumControlledResources", lGetNumControlledResources);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerIndustries", lGetPlayerIndustries);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerCorporations", lGetPlayerCorporations);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceMonopolyPlayer", lGetResourceMonopolyPlayer);
    GameCore::Lua::detail::setMethod(L, t, "IsResourceMonopoly", lIsResourceMonopoly);
    GameCore::Lua::detail::setMethod(L, t, "CanHaveIndustry", lCanHaveIndustry);
    GameCore::Lua::detail::setMethod(L, t, "CanHaveCorporation", lCanHaveCorporation);
    GameCore::Lua::detail::setMethod(L, t, "HasIndustry", lHasIndustry);
    GameCore::Lua::detail::setMethod(L, t, "HasCorporation", lHasCorporation);
    GameCore::Lua::detail::setMethod(L, t, "HasIndustryOf", lHasIndustryOf);
    GameCore::Lua::detail::setMethod(L, t, "HasCorporationOf", lHasCorporationOf);
    GameCore::Lua::detail::setMethod(L, t, "GetCorporationName", lGetCorporationName);
}

// XP2 pending 0x278bf10
int32_t IGameEconomicManager::lGetMapResources(lua_State * L) {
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
    xp2::unimplemented(0x278bf10);
}

// XP2 pending 0x278bfd0
int32_t IGameEconomicManager::lGetNumControlledResources(lua_State * L) {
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
    xp2::unimplemented(0x278bfd0);
}

// XP2 pending 0x278c030
int32_t IGameEconomicManager::lGetPlayerIndustries(lua_State * L) {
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
    xp2::unimplemented(0x278c030);
}

// XP2 pending 0x278c100
int32_t IGameEconomicManager::lGetPlayerCorporations(lua_State * L) {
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
    xp2::unimplemented(0x278c100);
}

// XP2 pending 0x278c1d0
int32_t IGameEconomicManager::lGetResourceMonopolyPlayer(lua_State * L) {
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
    xp2::unimplemented(0x278c1d0);
}

// XP2 pending 0x278c220
int32_t IGameEconomicManager::lIsResourceMonopoly(lua_State * L) {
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
    xp2::unimplemented(0x278c220);
}

// XP2 pending 0x278c270
int32_t IGameEconomicManager::lGetCorporationName(lua_State * L) {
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
    xp2::unimplemented(0x278c270);
}

// Linux XP2 RVA 0x278c310
IGameEconomicManager::IGameEconomicManager() = default;

// XP2 pending 0x278c330
int32_t IGameEconomicManager::lCanHaveIndustry(lua_State * L) {
    /* XP2 assembly
    0x278c330: mov    rsi,QWORD PTR [rip+0x1391229]        # 3b1d560 <GameCore::Cache::Game::Economic::Manager::CanHaveIndustry(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13d5220>
    0x278c337: xor    edx,edx
    0x278c339: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    xp2::unimplemented(0x278c330);
}

// XP2 pending 0x278c340
int32_t IGameEconomicManager::lCanHaveCorporation(lua_State * L) {
    /* XP2 assembly
    0x278c340: mov    rsi,QWORD PTR [rip+0x1395179]        # 3b214c0 <GameCore::Cache::Game::Economic::Manager::CanHaveCorporation(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13d9130>
    0x278c347: xor    edx,edx
    0x278c349: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    xp2::unimplemented(0x278c340);
}

// XP2 pending 0x278c350
int32_t IGameEconomicManager::lHasIndustry(lua_State * L) {
    /* XP2 assembly
    0x278c350: mov    rsi,QWORD PTR [rip+0x137b5c1]        # 3b07918 <GameCore::Cache::Game::Economic::Manager::HasIndustry(GameCore::PlayerTypes) const+0x13bf798>
    0x278c357: xor    edx,edx
    0x278c359: jmp    1ecad70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x278c350);
}

// XP2 pending 0x278c360
int32_t IGameEconomicManager::lHasCorporation(lua_State * L) {
    /* XP2 assembly
    0x278c360: mov    rsi,QWORD PTR [rip+0x13826f9]        # 3b0ea60 <GameCore::Cache::Game::Economic::Manager::HasCorporation(GameCore::PlayerTypes) const+0x13c6890>
    0x278c367: xor    edx,edx
    0x278c369: jmp    1ecad70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x278c360);
}

// XP2 pending 0x278c370
int32_t IGameEconomicManager::lHasIndustryOf(lua_State * L) {
    /* XP2 assembly
    0x278c370: mov    rsi,QWORD PTR [rip+0x137f1b1]        # 3b0b528 <GameCore::Cache::Game::Economic::Manager::HasIndustryOf(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13c32d8>
    0x278c377: xor    edx,edx
    0x278c379: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    xp2::unimplemented(0x278c370);
}

// XP2 pending 0x278c380
int32_t IGameEconomicManager::lHasCorporationOf(lua_State * L) {
    /* XP2 assembly
    0x278c380: mov    rsi,QWORD PTR [rip+0x137f599]        # 3b0b920 <GameCore::Cache::Game::Economic::Manager::HasCorporationOf(GameCore::PlayerTypes, GameCore::ResourceTypes) const+0x13c3670>
    0x278c387: xor    edx,edx
    0x278c389: jmp    1e48230 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const)@plt>
    */
    xp2::unimplemented(0x278c380);
}

// Linux XP2 RVA 0x278b230
const char* IGameEconomicManager::GetTypeName() { return "CacheGameEconomicManager"; }

// Linux XP2 RVA 0x278bcb0
void IGameEconomicManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
