#include "GameCore/Cache/Lua/IPlayerResources.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a6df0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerResources>();
}

// Linux XP2 RVA 0x27a6e70
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetResourceAmount", lGetResourceAmount);
    GameCore::Lua::detail::setMethod(L, t, "HasResource", lHasResource);
    GameCore::Lua::detail::setMethod(L, t, "GetExportedResourceAmount", lGetExportedResourceAmount);
    GameCore::Lua::detail::setMethod(L, t, "HasExportedResource", lHasExportedResource);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceAllocationCities", lGetResourceAllocationCities);
    GameCore::Lua::detail::setMethod(L, t, "GetCityResourceAllocations", lGetCityResourceAllocations);
    GameCore::Lua::detail::setMethod(L, t, "IsResourceVisible", lIsResourceVisible);
    GameCore::Lua::detail::setMethod(L, t, "IsResourceExtractableAt", lIsResourceExtractableAt);
    GameCore::Lua::detail::setMethod(L, t, "GetResourcesExtractedByCity", lGetResourcesExtractedByCity);
}

// XP2 pending 0x27a7010
int32_t IPlayerResources::lGetResourceAmount(lua_State * L) {
    /* XP2 assembly
    0x27a7010: push   r14
    0x27a7012: push   rbx
    0x27a7013: push   rax
    0x27a7014: mov    rbx,rdi
    0x27a7017: mov    esi,0x2
    0x27a701c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a7021: mov    rdi,rsp
    0x27a7024: mov    esi,eax
    0x27a7026: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a702b: mov    esi,0x1
    0x27a7030: mov    edx,0x1
    0x27a7035: mov    rdi,rbx
    0x27a7038: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a703d: mov    r14,rax
    0x27a7040: mov    edi,DWORD PTR [rsp]
    0x27a7043: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27a7048: mov    rdi,r14
    0x27a704b: mov    esi,eax
    0x27a704d: call   1ed1110 <GameCore::Cache::Player::Resources::GetResourceAmount(GameCore::ResourceTypes) const@plt>
    0x27a7052: mov    rdi,rbx
    0x27a7055: mov    esi,eax
    0x27a7057: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a705c: mov    eax,0x1
    0x27a7061: add    rsp,0x8
    0x27a7065: pop    rbx
    0x27a7066: pop    r14
    0x27a7068: ret
    */
    xp2::unimplemented(0x27a7010);
}

// XP2 pending 0x27a7070
int32_t IPlayerResources::lHasResource(lua_State * L) {
    /* XP2 assembly
    0x27a7070: push   r14
    0x27a7072: push   rbx
    0x27a7073: push   rax
    0x27a7074: mov    rbx,rdi
    0x27a7077: mov    esi,0x2
    0x27a707c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a7081: mov    rdi,rsp
    0x27a7084: mov    esi,eax
    0x27a7086: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a708b: mov    esi,0x1
    0x27a7090: mov    edx,0x1
    0x27a7095: mov    rdi,rbx
    0x27a7098: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a709d: mov    r14,rax
    0x27a70a0: mov    edi,DWORD PTR [rsp]
    0x27a70a3: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27a70a8: mov    rdi,r14
    0x27a70ab: mov    esi,eax
    0x27a70ad: call   1efa650 <GameCore::Cache::Player::Resources::HasResource(GameCore::ResourceTypes) const@plt>
    0x27a70b2: movzx  esi,al
    0x27a70b5: mov    rdi,rbx
    0x27a70b8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a70bd: mov    eax,0x1
    0x27a70c2: add    rsp,0x8
    0x27a70c6: pop    rbx
    0x27a70c7: pop    r14
    0x27a70c9: ret
    */
    xp2::unimplemented(0x27a7070);
}

// XP2 pending 0x27a70d0
int32_t IPlayerResources::lGetExportedResourceAmount(lua_State * L) {
    /* XP2 assembly
    0x27a70d0: push   r14
    0x27a70d2: push   rbx
    0x27a70d3: push   rax
    0x27a70d4: mov    rbx,rdi
    0x27a70d7: mov    esi,0x2
    0x27a70dc: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a70e1: mov    rdi,rsp
    0x27a70e4: mov    esi,eax
    0x27a70e6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a70eb: mov    esi,0x1
    0x27a70f0: mov    edx,0x1
    0x27a70f5: mov    rdi,rbx
    0x27a70f8: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a70fd: mov    r14,rax
    0x27a7100: mov    edi,DWORD PTR [rsp]
    0x27a7103: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27a7108: mov    rdi,r14
    0x27a710b: mov    esi,eax
    0x27a710d: call   1f43000 <GameCore::Cache::Player::Resources::GetExportedResourceAmount(GameCore::ResourceTypes) const@plt>
    0x27a7112: mov    rdi,rbx
    0x27a7115: mov    esi,eax
    0x27a7117: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a711c: mov    eax,0x1
    0x27a7121: add    rsp,0x8
    0x27a7125: pop    rbx
    0x27a7126: pop    r14
    0x27a7128: ret
    */
    xp2::unimplemented(0x27a70d0);
}

// XP2 pending 0x27a7130
int32_t IPlayerResources::lHasExportedResource(lua_State * L) {
    /* XP2 assembly
    0x27a7130: push   r14
    0x27a7132: push   rbx
    0x27a7133: push   rax
    0x27a7134: mov    rbx,rdi
    0x27a7137: mov    esi,0x2
    0x27a713c: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a7141: mov    rdi,rsp
    0x27a7144: mov    esi,eax
    0x27a7146: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a714b: mov    esi,0x1
    0x27a7150: mov    edx,0x1
    0x27a7155: mov    rdi,rbx
    0x27a7158: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a715d: mov    r14,rax
    0x27a7160: mov    edi,DWORD PTR [rsp]
    0x27a7163: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27a7168: mov    rdi,r14
    0x27a716b: mov    esi,eax
    0x27a716d: call   1e3b730 <GameCore::Cache::Player::Resources::HasExportedResource(GameCore::ResourceTypes) const@plt>
    0x27a7172: movzx  esi,al
    0x27a7175: mov    rdi,rbx
    0x27a7178: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a717d: mov    eax,0x1
    0x27a7182: add    rsp,0x8
    0x27a7186: pop    rbx
    0x27a7187: pop    r14
    0x27a7189: ret
    */
    xp2::unimplemented(0x27a7130);
}

// XP2 pending 0x27a7190
int32_t IPlayerResources::lGetResourceAllocationCities(lua_State * L) {
    /* XP2 assembly
    0x27a7190: push   rbp
    0x27a7191: push   r15
    0x27a7193: push   r14
    0x27a7195: push   r13
    0x27a7197: push   r12
    0x27a7199: push   rbx
    0x27a719a: sub    rsp,0x28
    0x27a719e: mov    r14,rdi
    0x27a71a1: mov    esi,0x2
    0x27a71a6: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x27a71ab: lea    rdi,[rsp+0x8]
    0x27a71b0: mov    esi,eax
    0x27a71b2: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27a71b7: lea    rdi,[rsp+0x10]
    0x27a71bc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a71c1: mov    esi,0x1
    0x27a71c6: mov    edx,0x1
    0x27a71cb: mov    rdi,r14
    0x27a71ce: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a71d3: mov    rbx,rax
    0x27a71d6: mov    edi,DWORD PTR [rsp+0x8]
    0x27a71da: call   1e2a5b0 <GameCore::Types::GetIndex(GameCore::ResourceTypes)@plt>
    0x27a71df: lea    rdx,[rsp+0x10]
    0x27a71e4: mov    rdi,rbx
    0x27a71e7: mov    esi,eax
    0x27a71e9: call   1f3a590 <GameCore::Cache::Player::Resources::GetResourceAllocationCities(GameCore::ResourceTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27a71ee: lea    rdi,[rsp+0x10]
    0x27a71f3: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a71f8: xor    edx,edx
    0x27a71fa: mov    rdi,r14
    0x27a71fd: mov    esi,eax
    0x27a71ff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a7204: lea    rbp,[rsp+0x10]
    0x27a7209: mov    rdi,rbp
    0x27a720c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a7211: mov    rbx,rax
    0x27a7214: mov    rdi,rbp
    0x27a7217: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a721c: mov    r15,rax
    0x27a721f: cmp    rbx,r15
    0x27a7222: je     27a7299
    0x27a7224: mov    ebp,0x1
    0x27a7229: lea    r12,[rip+0x7e25f2]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x27a7230: mov    r13d,DWORD PTR [rbx]
    0x27a7233: xor    esi,esi
    0x27a7235: mov    edx,0x2
    0x27a723a: mov    rdi,r14
    0x27a723d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a7242: mov    rdi,r14
    0x27a7245: mov    esi,r13d
    0x27a7248: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a724d: mov    esi,0xfffffffe
    0x27a7252: mov    rdi,r14
    0x27a7255: mov    rdx,r12
    0x27a7258: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a725d: mov    esi,0x1
    0x27a7262: mov    rdi,r14
    0x27a7265: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a726a: mov    esi,0xfffffffe
    0x27a726f: mov    rdi,r14
    0x27a7272: lea    rdx,[rip+0x76adab]        # 2f12024 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0x184>
    0x27a7279: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a727e: mov    esi,0xfffffffe
    0x27a7283: mov    rdi,r14
    0x27a7286: mov    edx,ebp
    0x27a7288: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a728d: add    ebp,0x1
    0x27a7290: add    rbx,0x4
    0x27a7294: cmp    r15,rbx
    0x27a7297: jne    27a7230
    0x27a7299: lea    rdi,[rsp+0x10]
    0x27a729e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a72a3: mov    eax,0x1
    0x27a72a8: add    rsp,0x28
    0x27a72ac: pop    rbx
    0x27a72ad: pop    r12
    0x27a72af: pop    r13
    0x27a72b1: pop    r14
    0x27a72b3: pop    r15
    0x27a72b5: pop    rbp
    0x27a72b6: ret
    0x27a72b7: jmp    27a72b9
    0x27a72b9: mov    rbx,rax
    0x27a72bc: lea    rdi,[rsp+0x10]
    0x27a72c1: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a72c6: mov    rdi,rbx
    0x27a72c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a7190);
}

// XP2 pending 0x27a72d0
int32_t IPlayerResources::lGetCityResourceAllocations(lua_State * L) {
    /* XP2 assembly
    0x27a72d0: push   rbp
    0x27a72d1: push   r15
    0x27a72d3: push   r14
    0x27a72d5: push   r13
    0x27a72d7: push   r12
    0x27a72d9: push   rbx
    0x27a72da: sub    rsp,0x18
    0x27a72de: mov    r14,rdi
    0x27a72e1: mov    esi,0x2
    0x27a72e6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a72eb: mov    ebx,eax
    0x27a72ed: mov    rdi,rsp
    0x27a72f0: call   1ed6be0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a72f5: mov    esi,0x1
    0x27a72fa: mov    edx,0x1
    0x27a72ff: mov    rdi,r14
    0x27a7302: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a7307: mov    rdx,rsp
    0x27a730a: mov    rdi,rax
    0x27a730d: mov    esi,ebx
    0x27a730f: call   1f05be0 <GameCore::Cache::Player::Resources::GetCityResourceAllocations(unsigned int, Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27a7314: mov    rdi,rsp
    0x27a7317: call   1f896e0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a731c: xor    edx,edx
    0x27a731e: mov    rdi,r14
    0x27a7321: mov    esi,eax
    0x27a7323: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a7328: mov    rbp,rsp
    0x27a732b: mov    rdi,rbp
    0x27a732e: call   1f69ef0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a7333: mov    rbx,rax
    0x27a7336: mov    rdi,rbp
    0x27a7339: call   1e91130 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a733e: mov    r15,rax
    0x27a7341: cmp    rbx,r15
    0x27a7344: je     27a73c9
    0x27a734a: mov    ebp,0x1
    0x27a734f: lea    r12,[rip+0x65339e]        # 2dfa6f4 <_fini+0x720>
    0x27a7356: cs nop WORD PTR [rax+rax*1+0x0]
    0x27a7360: mov    r13d,DWORD PTR [rbx]
    0x27a7363: xor    esi,esi
    0x27a7365: mov    edx,0x2
    0x27a736a: mov    rdi,r14
    0x27a736d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a7372: mov    rdi,r14
    0x27a7375: mov    esi,r13d
    0x27a7378: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a737d: mov    esi,0xfffffffe
    0x27a7382: mov    rdi,r14
    0x27a7385: mov    rdx,r12
    0x27a7388: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a738d: mov    esi,0x1
    0x27a7392: mov    rdi,r14
    0x27a7395: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a739a: mov    esi,0xfffffffe
    0x27a739f: mov    rdi,r14
    0x27a73a2: lea    rdx,[rip+0x76ac7b]        # 2f12024 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0x184>
    0x27a73a9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a73ae: mov    esi,0xfffffffe
    0x27a73b3: mov    rdi,r14
    0x27a73b6: mov    edx,ebp
    0x27a73b8: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a73bd: add    ebp,0x1
    0x27a73c0: add    rbx,0x4
    0x27a73c4: cmp    r15,rbx
    0x27a73c7: jne    27a7360
    0x27a73c9: mov    rdi,rsp
    0x27a73cc: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a73d1: mov    eax,0x1
    0x27a73d6: add    rsp,0x18
    0x27a73da: pop    rbx
    0x27a73db: pop    r12
    0x27a73dd: pop    r13
    0x27a73df: pop    r14
    0x27a73e1: pop    r15
    0x27a73e3: pop    rbp
    0x27a73e4: ret
    0x27a73e5: jmp    27a73e7
    0x27a73e7: mov    rbx,rax
    0x27a73ea: mov    rdi,rsp
    0x27a73ed: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a73f2: mov    rdi,rbx
    0x27a73f5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a72d0);
}

// XP2 pending 0x27a7400
int32_t IPlayerResources::lIsResourceExtractableAt(lua_State * L) {
    /* XP2 assembly
    0x27a7400: push   r14
    0x27a7402: push   rbx
    0x27a7403: push   rax
    0x27a7404: mov    rbx,rdi
    0x27a7407: mov    esi,0x2
    0x27a740c: mov    edx,0x1
    0x27a7411: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a7416: mov    r14,rax
    0x27a7419: mov    esi,0x1
    0x27a741e: mov    edx,0x1
    0x27a7423: mov    rdi,rbx
    0x27a7426: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a742b: mov    rdi,rax
    0x27a742e: mov    rsi,r14
    0x27a7431: call   1f87ff0 <GameCore::Cache::Player::Resources::IsResourceExtractableAt(GameCore::Cache::Map::Plot::Instance const*) const@plt>
    0x27a7436: movzx  esi,al
    0x27a7439: mov    rdi,rbx
    0x27a743c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a7441: mov    eax,0x1
    0x27a7446: add    rsp,0x8
    0x27a744a: pop    rbx
    0x27a744b: pop    r14
    0x27a744d: ret
    */
    xp2::unimplemented(0x27a7400);
}

// XP2 pending 0x27a7450
int32_t IPlayerResources::lGetResourcesExtractedByCity(lua_State * L) {
    /* XP2 assembly
    0x27a7450: push   rbp
    0x27a7451: push   r15
    0x27a7453: push   r14
    0x27a7455: push   r13
    0x27a7457: push   r12
    0x27a7459: push   rbx
    0x27a745a: sub    rsp,0x18
    0x27a745e: mov    r14,rdi
    0x27a7461: mov    esi,0x2
    0x27a7466: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a746b: mov    ebx,eax
    0x27a746d: mov    esi,0x3
    0x27a7472: mov    edx,0xb096d09d
    0x27a7477: mov    rdi,r14
    0x27a747a: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27a747f: mov    rdi,rsp
    0x27a7482: cmp    eax,0xb096d09d
    0x27a7487: jne    27a75be
    0x27a748d: call   1f6c4f0 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a7492: mov    esi,0x1
    0x27a7497: mov    edx,0x1
    0x27a749c: mov    rdi,r14
    0x27a749f: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a74a4: mov    rdx,rsp
    0x27a74a7: mov    rdi,rax
    0x27a74aa: mov    esi,ebx
    0x27a74ac: call   1e03f50 <GameCore::Cache::Player::Resources::GetResourcesExtractedByCity(unsigned int, Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x27a74b1: mov    rdi,rsp
    0x27a74b4: call   1e53cd0 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a74b9: mov    rdi,rsp
    0x27a74bc: test   eax,eax
    0x27a74be: je     27a76c9
    0x27a74c4: call   1e53cd0 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a74c9: xor    edx,edx
    0x27a74cb: mov    rdi,r14
    0x27a74ce: mov    esi,eax
    0x27a74d0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a74d5: mov    rbp,rsp
    0x27a74d8: mov    rdi,rbp
    0x27a74db: call   1e14390 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a74e0: mov    rbx,rax
    0x27a74e3: mov    rdi,rbp
    0x27a74e6: call   1f00670 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a74eb: mov    r15,rax
    0x27a74ee: cmp    rbx,r15
    0x27a74f1: je     27a75ac
    0x27a74f7: mov    ebp,0x1
    0x27a74fc: lea    r12,[rip+0x7d97f0]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x27a7503: lea    r13,[rip+0x6f16ac]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x27a750a: xor    esi,esi
    0x27a750c: mov    edx,0x4
    0x27a7511: mov    rdi,r14
    0x27a7514: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a7519: mov    esi,DWORD PTR [rbx]
    0x27a751b: mov    rdi,r14
    0x27a751e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a7523: mov    esi,0xfffffffe
    0x27a7528: mov    rdi,r14
    0x27a752b: mov    rdx,r12
    0x27a752e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7533: mov    esi,DWORD PTR [rbx+0x4]
    0x27a7536: mov    rdi,r14
    0x27a7539: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a753e: mov    esi,0xfffffffe
    0x27a7543: mov    rdi,r14
    0x27a7546: mov    rdx,r13
    0x27a7549: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a754e: mov    esi,DWORD PTR [rbx+0x8]
    0x27a7551: mov    rdi,r14
    0x27a7554: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a7559: mov    esi,0xfffffffe
    0x27a755e: mov    rdi,r14
    0x27a7561: lea    rdx,[rip+0x7d9ac4]        # 2f8102c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x86c>
    0x27a7568: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a756d: movzx  esi,BYTE PTR [rbx+0xc]
    0x27a7571: mov    rdi,r14
    0x27a7574: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a7579: mov    esi,0xfffffffe
    0x27a757e: mov    rdi,r14
    0x27a7581: lea    rdx,[rip+0x762faf]        # 2f0a537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd7>
    0x27a7588: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a758d: mov    esi,0xfffffffe
    0x27a7592: mov    rdi,r14
    0x27a7595: mov    edx,ebp
    0x27a7597: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a759c: add    ebp,0x1
    0x27a759f: add    rbx,0x10
    0x27a75a3: cmp    rbx,r15
    0x27a75a6: jne    27a750a
    0x27a75ac: mov    rdi,rsp
    0x27a75af: call   1ec59c0 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a75b4: mov    eax,0x1
    0x27a75b9: jmp    27a76d7
    0x27a75be: call   1f80890 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27a75c3: mov    esi,0x1
    0x27a75c8: mov    edx,0x1
    0x27a75cd: mov    rdi,r14
    0x27a75d0: call   1e4b2e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x27a75d5: mov    rdx,rsp
    0x27a75d8: mov    rdi,rax
    0x27a75db: mov    esi,ebx
    0x27a75dd: call   1f082e0 <GameCore::Cache::Player::Resources::GetResourcesExtractedByCity(unsigned int, Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x27a75e2: mov    rdi,rsp
    0x27a75e5: call   1f45d20 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a75ea: mov    rdi,rsp
    0x27a75ed: test   eax,eax
    0x27a75ef: je     27a76d0
    0x27a75f5: call   1f45d20 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a75fa: xor    edx,edx
    0x27a75fc: mov    rdi,r14
    0x27a75ff: mov    esi,eax
    0x27a7601: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a7606: mov    rbp,rsp
    0x27a7609: mov    rdi,rbp
    0x27a760c: call   1f83010 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27a7611: mov    rbx,rax
    0x27a7614: mov    rdi,rbp
    0x27a7617: call   1f8def0 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27a761c: mov    r15,rax
    0x27a761f: cmp    rbx,r15
    0x27a7622: je     27a76ba
    0x27a7628: mov    ebp,0x1
    0x27a762d: lea    r12,[rip+0x7d96bf]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x27a7634: lea    r13,[rip+0x6f157b]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x27a763b: xor    esi,esi
    0x27a763d: mov    edx,0x3
    0x27a7642: mov    rdi,r14
    0x27a7645: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a764a: mov    esi,DWORD PTR [rbx]
    0x27a764c: mov    rdi,r14
    0x27a764f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a7654: mov    esi,0xfffffffe
    0x27a7659: mov    rdi,r14
    0x27a765c: mov    rdx,r12
    0x27a765f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7664: mov    esi,DWORD PTR [rbx+0x4]
    0x27a7667: mov    rdi,r14
    0x27a766a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a766f: mov    esi,0xfffffffe
    0x27a7674: mov    rdi,r14
    0x27a7677: mov    rdx,r13
    0x27a767a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a767f: movzx  esi,BYTE PTR [rbx+0x8]
    0x27a7683: mov    rdi,r14
    0x27a7686: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a768b: mov    esi,0xfffffffe
    0x27a7690: mov    rdi,r14
    0x27a7693: lea    rdx,[rip+0x76a99b]        # 2f12035 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>+0x195>
    0x27a769a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a769f: mov    esi,0xfffffffe
    0x27a76a4: mov    rdi,r14
    0x27a76a7: mov    edx,ebp
    0x27a76a9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a76ae: add    ebp,0x1
    0x27a76b1: add    rbx,0xc
    0x27a76b5: cmp    rbx,r15
    0x27a76b8: jne    27a763b
    0x27a76ba: mov    rdi,rsp
    0x27a76bd: call   1f68e90 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a76c2: mov    eax,0x1
    0x27a76c7: jmp    27a76d7
    0x27a76c9: call   1ec59c0 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a76ce: jmp    27a76d5
    0x27a76d0: call   1f68e90 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a76d5: xor    eax,eax
    0x27a76d7: add    rsp,0x18
    0x27a76db: pop    rbx
    0x27a76dc: pop    r12
    0x27a76de: pop    r13
    0x27a76e0: pop    r14
    0x27a76e2: pop    r15
    0x27a76e4: pop    rbp
    0x27a76e5: ret
    0x27a76e6: jmp    27a76ea
    0x27a76e8: jmp    27a76fd
    0x27a76ea: mov    rbx,rax
    0x27a76ed: mov    rdi,rsp
    0x27a76f0: call   1f68e90 <Types::Vector<GameCore::Player::ResourceSourceSummary, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a76f5: mov    rdi,rbx
    0x27a76f8: call   1f76d40 <_Unwind_Resume@plt>
    0x27a76fd: mov    rbx,rax
    0x27a7700: mov    rdi,rsp
    0x27a7703: call   1ec59c0 <Types::Vector<GameCore::Player::ResourceSource, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27a7708: mov    rdi,rbx
    0x27a770b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27a7450);
}

// Linux XP2 RVA 0x27a7710
IPlayerResources::IPlayerResources() = default;

// XP2 pending 0x27a7730
int32_t IPlayerResources::lIsResourceVisible(lua_State * L) {
    /* XP2 assembly
    0x27a7730: mov    rsi,QWORD PTR [rip+0x1375e59]        # 3b1d590 <GameCore::Cache::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const+0x1335460>
    0x27a7737: xor    edx,edx
    0x27a7739: jmp    1fac870 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>::BasicLuaMethod<bool, GameCore::ResourceTypes>(lua_State*, bool (GameCore::Cache::Player::Resources::*)(GameCore::ResourceTypes) const)@plt>
    */
    xp2::unimplemented(0x27a7730);
}

// Linux XP2 RVA 0x279e920
const char* IPlayerResources::GetTypeName() { return "CachePlayerResources"; }

// Linux XP2 RVA 0x27a6e60
void IPlayerResources::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
