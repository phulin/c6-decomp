#include "GameCore/Cache/Lua/IPlayerUnits.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a98e0
void IPlayerUnits::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerUnits>();
}

// Linux XP2 RVA 0x27a9960
void IPlayerUnits::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
    GameCore::Lua::detail::setMethod(L, t, "GetFirstReadyUnit", lGetFirstReadyUnit);
    GameCore::Lua::detail::setMethod(L, t, "GetNextExtractingArchaeologist", lGetNextExtractingArchaeologist);
    GameCore::Lua::detail::setMethod(L, t, "GetProcessingState", lGetProcessingState);
}

// XP2 pending 0x27a9aa0
int32_t IPlayerUnits::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x27a9aa0: push   rbp
    0x27a9aa1: push   r14
    0x27a9aa3: push   rbx
    0x27a9aa4: sub    rsp,0x10
    0x27a9aa8: mov    r14,rdi
    0x27a9aab: mov    esi,0x1
    0x27a9ab0: mov    edx,0x1
    0x27a9ab5: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9aba: mov    rbx,rax
    0x27a9abd: mov    esi,0x2
    0x27a9ac2: mov    rdi,r14
    0x27a9ac5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a9aca: mov    ebp,eax
    0x27a9acc: mov    DWORD PTR [rsp+0xc],ebp
    0x27a9ad0: mov    rdi,rbx
    0x27a9ad3: call   1eee880 <GameCore::Cache::Player::Units::GetList() const@plt>
    0x27a9ad8: lea    rsi,[rsp+0xc]
    0x27a9add: mov    rdi,rax
    0x27a9ae0: test   ebp,ebp
    0x27a9ae2: je     27a9aeb
    0x27a9ae4: call   1f123d0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x27a9ae9: jmp    27a9af0
    0x27a9aeb: call   1f45b30 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x27a9af0: mov    rbx,rax
    0x27a9af3: test   rbx,rbx
    0x27a9af6: je     27a9b16
    0x27a9af8: mov    esi,DWORD PTR [rsp+0xc]
    0x27a9afc: mov    rdi,r14
    0x27a9aff: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9b04: mov    rdi,r14
    0x27a9b07: mov    rsi,rbx
    0x27a9b0a: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9b0f: mov    eax,0x2
    0x27a9b14: jmp    27a9b18
    0x27a9b16: xor    eax,eax
    0x27a9b18: add    rsp,0x10
    0x27a9b1c: pop    rbx
    0x27a9b1d: pop    r14
    0x27a9b1f: pop    rbp
    0x27a9b20: ret
    */
    xp2::unimplemented(0x27a9aa0);
}

// XP2 pending 0x27a9b30
int32_t IPlayerUnits::lMembers(lua_State * L) {
    /* XP2 assembly
    0x27a9b30: push   rbx
    0x27a9b31: mov    rbx,rdi
    0x27a9b34: mov    esi,0xffffd8ed
    0x27a9b39: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a9b3e: mov    esi,0x1
    0x27a9b43: mov    rdi,rbx
    0x27a9b46: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a9b4b: xor    esi,esi
    0x27a9b4d: mov    rdi,rbx
    0x27a9b50: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9b55: mov    eax,0x3
    0x27a9b5a: pop    rbx
    0x27a9b5b: ret
    */
    xp2::unimplemented(0x27a9b30);
}

// XP2 pending 0x27a9b60
int32_t IPlayerUnits::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x27a9b60: push   rbx
    0x27a9b61: mov    rbx,rdi
    0x27a9b64: mov    esi,0x1
    0x27a9b69: mov    edx,0x1
    0x27a9b6e: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9b73: mov    rdi,rax
    0x27a9b76: call   1eee880 <GameCore::Cache::Player::Units::GetList() const@plt>
    0x27a9b7b: mov    rdi,rax
    0x27a9b7e: call   1ed8f90 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x27a9b83: mov    rdi,rbx
    0x27a9b86: mov    esi,eax
    0x27a9b88: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9b8d: mov    eax,0x1
    0x27a9b92: pop    rbx
    0x27a9b93: ret
    */
    xp2::unimplemented(0x27a9b60);
}

// XP2 pending 0x27a9ba0
int32_t IPlayerUnits::lFindID(lua_State * L) {
    /* XP2 assembly
    0x27a9ba0: push   r14
    0x27a9ba2: push   rbx
    0x27a9ba3: push   rax
    0x27a9ba4: mov    rbx,rdi
    0x27a9ba7: mov    esi,0x1
    0x27a9bac: mov    edx,0x1
    0x27a9bb1: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9bb6: mov    r14,rax
    0x27a9bb9: mov    esi,0x2
    0x27a9bbe: mov    rdi,rbx
    0x27a9bc1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a9bc6: mov    rdi,r14
    0x27a9bc9: mov    esi,eax
    0x27a9bcb: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27a9bd0: mov    rdi,rbx
    0x27a9bd3: mov    rsi,rax
    0x27a9bd6: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9bdb: mov    eax,0x1
    0x27a9be0: add    rsp,0x8
    0x27a9be4: pop    rbx
    0x27a9be5: pop    r14
    0x27a9be7: ret
    */
    xp2::unimplemented(0x27a9ba0);
}

// XP2 pending 0x27a9bf0
int32_t IPlayerUnits::lGetFirstReadyUnit(lua_State * L) {
    /* XP2 assembly
    0x27a9bf0: push   rbx
    0x27a9bf1: mov    rbx,rdi
    0x27a9bf4: mov    esi,0x1
    0x27a9bf9: mov    edx,0x1
    0x27a9bfe: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9c03: mov    rdi,rax
    0x27a9c06: call   1e989c0 <GameCore::Cache::Player::Units::GetFirstReadyUnit() const@plt>
    0x27a9c0b: mov    rdi,rbx
    0x27a9c0e: mov    rsi,rax
    0x27a9c11: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9c16: mov    eax,0x1
    0x27a9c1b: pop    rbx
    0x27a9c1c: ret
    */
    xp2::unimplemented(0x27a9bf0);
}

// XP2 pending 0x27a9c20
int32_t IPlayerUnits::lGetNextExtractingArchaeologist(lua_State * L) {
    /* XP2 assembly
    0x27a9c20: push   rbx
    0x27a9c21: mov    rbx,rdi
    0x27a9c24: mov    esi,0x1
    0x27a9c29: mov    edx,0x1
    0x27a9c2e: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9c33: mov    rdi,rax
    0x27a9c36: call   1f2f120 <GameCore::Cache::Player::Units::GetNextExtractingArchaeologist() const@plt>
    0x27a9c3b: mov    rdi,rbx
    0x27a9c3e: mov    rsi,rax
    0x27a9c41: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9c46: mov    eax,0x1
    0x27a9c4b: pop    rbx
    0x27a9c4c: ret
    */
    xp2::unimplemented(0x27a9c20);
}

// XP2 pending 0x27a9c50
int32_t IPlayerUnits::lGetProcessingState(lua_State * L) {
    /* XP2 assembly
    0x27a9c50: push   rbp
    0x27a9c51: push   rbx
    0x27a9c52: sub    rsp,0x18
    0x27a9c56: mov    rbx,rdi
    0x27a9c59: mov    esi,0x1
    0x27a9c5e: mov    edx,0x1
    0x27a9c63: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9c68: mov    rdi,rax
    0x27a9c6b: call   1e8ada0 <GameCore::Cache::Player::Units::GetParent() const@plt>
    0x27a9c70: mov    rdi,rax
    0x27a9c73: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a9c78: mov    ebp,eax
    0x27a9c7a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27a9c7f: mov    rdi,rax
    0x27a9c82: mov    esi,ebp
    0x27a9c84: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27a9c89: mov    ecx,eax
    0x27a9c8b: xor    eax,eax
    0x27a9c8d: test   cl,cl
    0x27a9c8f: je     27a9d6f
    0x27a9c95: lea    rdi,[rsp+0x8]
    0x27a9c9a: call   1e66120 <GameCore::Player::Processor::UnitCounts::UnitCounts()@plt>
    0x27a9c9f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27a9ca4: mov    rcx,QWORD PTR [rax]
    0x27a9ca7: mov    rdi,rax
    0x27a9caa: call   QWORD PTR [rcx+0x48]
    0x27a9cad: test   al,al
    0x27a9caf: je     27a9cdb
    0x27a9cb1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27a9cb6: mov    rdi,rax
    0x27a9cb9: mov    esi,ebp
    0x27a9cbb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a9cc0: lea    rsi,[rsp+0x8]
    0x27a9cc5: mov    rdi,rax
    0x27a9cc8: call   1eadb50 <GameCore::Player::Processor::GetUnitCounts(GameCore::Player::Instance const&, GameCore::Player::Processor::UnitCounts&)@plt>
    0x27a9ccd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27a9cd2: mov    rcx,QWORD PTR [rax]
    0x27a9cd5: mov    rdi,rax
    0x27a9cd8: call   QWORD PTR [rcx+0x38]
    0x27a9cdb: xor    esi,esi
    0x27a9cdd: mov    edx,0x4
    0x27a9ce2: mov    rdi,rbx
    0x27a9ce5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a9cea: mov    esi,DWORD PTR [rsp+0x8]
    0x27a9cee: mov    rdi,rbx
    0x27a9cf1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9cf6: lea    rdx,[rip+0x66ce3d]        # 2e16b3a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xca>
    0x27a9cfd: mov    esi,0xfffffffe
    0x27a9d02: mov    rdi,rbx
    0x27a9d05: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d0a: mov    esi,DWORD PTR [rsp+0x14]
    0x27a9d0e: mov    rdi,rbx
    0x27a9d11: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9d16: lea    rdx,[rip+0x7c83dc]        # 2f720f9 <typeinfo name for GameCore::Unit::Instance+0x309>
    0x27a9d1d: mov    esi,0xfffffffe
    0x27a9d22: mov    rdi,rbx
    0x27a9d25: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d2a: mov    esi,DWORD PTR [rsp+0xc]
    0x27a9d2e: mov    rdi,rbx
    0x27a9d31: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9d36: lea    rdx,[rip+0x6eed06]        # 2e98a43 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3313>
    0x27a9d3d: mov    esi,0xfffffffe
    0x27a9d42: mov    rdi,rbx
    0x27a9d45: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d4a: mov    esi,DWORD PTR [rsp+0x10]
    0x27a9d4e: mov    rdi,rbx
    0x27a9d51: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9d56: lea    rdx,[rip+0x76994c]        # 2f136a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xf9>
    0x27a9d5d: mov    esi,0xfffffffe
    0x27a9d62: mov    rdi,rbx
    0x27a9d65: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d6a: mov    eax,0x1
    0x27a9d6f: add    rsp,0x18
    0x27a9d73: pop    rbx
    0x27a9d74: pop    rbp
    0x27a9d75: ret
    */
    xp2::unimplemented(0x27a9c50);
}

// Linux XP2 RVA 0x27a9d80
IPlayerUnits::IPlayerUnits() = default;

// Linux XP2 RVA 0x279e9c0
const char* IPlayerUnits::GetTypeName() { return "CachePlayerUnits"; }

// Linux XP2 RVA 0x27a9950
void IPlayerUnits::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
