#include "GameCore/Lua/IPlayerResources.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc2e0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerResources>();
}

// Linux XP2 RVA 0x2cdc360
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetResourceAmount", lGetResourceAmount);
    GameCore::Lua::detail::setMethod(L, t, "HasResource", lHasResource);
}

// XP2 pending 0x2cdc3d0
int32_t IPlayerResources::lGetResourceAmount(lua_State * L) {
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
    xp2::unimplemented(0x2cdc3d0);
}

// XP2 pending 0x2cdc430
int32_t IPlayerResources::lHasResource(lua_State * L) {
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
    xp2::unimplemented(0x2cdc430);
}

// Linux XP2 RVA 0x2cdc4a0
IPlayerResources::IPlayerResources() = default;

// Linux XP2 RVA 0x2cd62a0
const char* IPlayerResources::GetTypeName() { return "PlayerResources"; }

// Linux XP2 RVA 0x2cdc350
void IPlayerResources::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
