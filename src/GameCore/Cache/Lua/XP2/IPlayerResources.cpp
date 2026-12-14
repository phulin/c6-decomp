#include "GameCore/Cache/Lua/XP2/IPlayerResources.hpp"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813ad0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerResources>();
}

// Linux XP2 RVA 0x2813b40
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerResources::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetReservedResourceAmount", lGetReservedResourceAmount);
    GameCore::Lua::detail::setMethod(L, t, "IsResourceBanned", lIsResourceBanned);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceAccumulationPerTurn", lGetResourceAccumulationPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceImportPerTurn", lGetResourceImportPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetBonusResourcePerTurn", lGetBonusResourcePerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitResourceDemandPerTurn", lGetUnitResourceDemandPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetPowerResourceDemandPerTurn", lGetPowerResourceDemandPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetResourceStockpileCap", lGetResourceStockpileCap);
}

// XP2 pending 0x2813cc0
int32_t IPlayerResources::lGetReservedResourceAmount(lua_State * L) {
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
    xp2::unimplemented(0x2813cc0);
}

// XP2 pending 0x2813d20
int32_t IPlayerResources::lIsResourceBanned(lua_State * L) {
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
    xp2::unimplemented(0x2813d20);
}

// XP2 pending 0x2813d80
int32_t IPlayerResources::lGetResourceAccumulationPerTurn(lua_State * L) {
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
    xp2::unimplemented(0x2813d80);
}

// XP2 pending 0x2813de0
int32_t IPlayerResources::lGetResourceImportPerTurn(lua_State * L) {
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
    xp2::unimplemented(0x2813de0);
}

// XP2 pending 0x2813e40
int32_t IPlayerResources::lGetBonusResourcePerTurn(lua_State * L) {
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
    xp2::unimplemented(0x2813e40);
}

// XP2 pending 0x2813ea0
int32_t IPlayerResources::lGetUnitResourceDemandPerTurn(lua_State * L) {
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
    xp2::unimplemented(0x2813ea0);
}

// XP2 pending 0x2813f00
int32_t IPlayerResources::lGetPowerResourceDemandPerTurn(lua_State * L) {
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
    xp2::unimplemented(0x2813f00);
}

// XP2 pending 0x2813f60
int32_t IPlayerResources::lGetResourceStockpileCap(lua_State * L) {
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
    xp2::unimplemented(0x2813f60);
}

// Linux XP2 RVA 0x2813fc0
IPlayerResources::IPlayerResources() = default;

} // namespace GameCore::Cache::Lua::XP2
