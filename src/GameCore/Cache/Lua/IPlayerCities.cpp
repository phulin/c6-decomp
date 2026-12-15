#include "GameCore/Cache/Lua/IPlayerCities.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ec40
void IPlayerCities::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCities>();
}

// Linux XP2 RVA 0x279ecc0
void IPlayerCities::PushMethods(lua_State* L, int t) {
    lua_pushcclosure(L, lMembersAux, 0);
    GameCore::Lua::detail::setMethod(L, t, "Members", lMembers, 1);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "FindID", lFindID);
    GameCore::Lua::detail::setMethod(L, t, "GetCapitalCity", lGetCapitalCity);
    GameCore::Lua::detail::setMethod(L, t, "GetNextCapturedCity", lGetNextCapturedCity);
    GameCore::Lua::detail::setMethod(L, t, "GetFirstRangedAttackCity", lGetFirstRangedAttackCity);
    GameCore::Lua::detail::setMethod(L, t, "FindClosest", lFindClosest);
    GameCore::Lua::detail::setMethod(L, t, "IsCityWithinRange", lIsCityWithinRange);
}

// XP2 pending 0x279ee50
int32_t IPlayerCities::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x279ee50: push   rbp
    0x279ee51: push   r14
    0x279ee53: push   rbx
    0x279ee54: sub    rsp,0x10
    0x279ee58: mov    r14,rdi
    0x279ee5b: mov    esi,0x1
    0x279ee60: mov    edx,0x1
    0x279ee65: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279ee6a: mov    rbx,rax
    0x279ee6d: mov    esi,0x2
    0x279ee72: mov    rdi,r14
    0x279ee75: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ee7a: mov    ebp,eax
    0x279ee7c: mov    DWORD PTR [rsp+0xc],ebp
    0x279ee80: mov    rdi,rbx
    0x279ee83: call   1ebe530 <GameCore::Cache::Player::Cities::GetList() const@plt>
    0x279ee88: lea    rsi,[rsp+0xc]
    0x279ee8d: mov    rdi,rax
    0x279ee90: test   ebp,ebp
    0x279ee92: je     279ee9b
    0x279ee94: call   1f9e390 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x279ee99: jmp    279eea0
    0x279ee9b: call   1ec8f60 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x279eea0: mov    rbx,rax
    0x279eea3: test   rbx,rbx
    0x279eea6: je     279eec6
    0x279eea8: mov    esi,DWORD PTR [rsp+0xc]
    0x279eeac: mov    rdi,r14
    0x279eeaf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279eeb4: mov    rdi,r14
    0x279eeb7: mov    rsi,rbx
    0x279eeba: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279eebf: mov    eax,0x2
    0x279eec4: jmp    279eec8
    0x279eec6: xor    eax,eax
    0x279eec8: add    rsp,0x10
    0x279eecc: pop    rbx
    0x279eecd: pop    r14
    0x279eecf: pop    rbp
    0x279eed0: ret
    */
    xp2::unimplemented(0x279ee50);
}

// XP2 pending 0x279eee0
int32_t IPlayerCities::lMembers(lua_State * L) {
    /* XP2 assembly
    0x279eee0: push   rbx
    0x279eee1: mov    rbx,rdi
    0x279eee4: mov    esi,0xffffd8ed
    0x279eee9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279eeee: mov    esi,0x1
    0x279eef3: mov    rdi,rbx
    0x279eef6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279eefb: xor    esi,esi
    0x279eefd: mov    rdi,rbx
    0x279ef00: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ef05: mov    eax,0x3
    0x279ef0a: pop    rbx
    0x279ef0b: ret
    */
    xp2::unimplemented(0x279eee0);
}

// XP2 pending 0x279ef10
int32_t IPlayerCities::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x279ef10: push   rbx
    0x279ef11: mov    rbx,rdi
    0x279ef14: mov    esi,0x1
    0x279ef19: mov    edx,0x1
    0x279ef1e: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279ef23: mov    rdi,rax
    0x279ef26: call   1ebe530 <GameCore::Cache::Player::Cities::GetList() const@plt>
    0x279ef2b: mov    rdi,rax
    0x279ef2e: call   1e44730 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Size() const@plt>
    0x279ef33: mov    rdi,rbx
    0x279ef36: mov    esi,eax
    0x279ef38: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ef3d: mov    eax,0x1
    0x279ef42: pop    rbx
    0x279ef43: ret
    */
    xp2::unimplemented(0x279ef10);
}

// XP2 pending 0x279ef50
int32_t IPlayerCities::lFindID(lua_State * L) {
    /* XP2 assembly
    0x279ef50: push   r14
    0x279ef52: push   rbx
    0x279ef53: push   rax
    0x279ef54: mov    rbx,rdi
    0x279ef57: mov    esi,0x1
    0x279ef5c: mov    edx,0x1
    0x279ef61: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279ef66: mov    r14,rax
    0x279ef69: mov    esi,0x2
    0x279ef6e: mov    rdi,rbx
    0x279ef71: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ef76: mov    rdi,r14
    0x279ef79: mov    esi,eax
    0x279ef7b: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x279ef80: mov    rdi,rbx
    0x279ef83: mov    rsi,rax
    0x279ef86: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279ef8b: mov    eax,0x1
    0x279ef90: add    rsp,0x8
    0x279ef94: pop    rbx
    0x279ef95: pop    r14
    0x279ef97: ret
    */
    xp2::unimplemented(0x279ef50);
}

// XP2 pending 0x279efa0
int32_t IPlayerCities::lGetCapitalCity(lua_State * L) {
    /* XP2 assembly
    0x279efa0: push   rbx
    0x279efa1: mov    rbx,rdi
    0x279efa4: mov    esi,0x1
    0x279efa9: mov    edx,0x1
    0x279efae: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279efb3: mov    rdi,rax
    0x279efb6: call   1f88330 <GameCore::Cache::Player::Cities::GetCapitalCity() const@plt>
    0x279efbb: mov    rdi,rbx
    0x279efbe: mov    rsi,rax
    0x279efc1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279efc6: mov    eax,0x1
    0x279efcb: pop    rbx
    0x279efcc: ret
    */
    xp2::unimplemented(0x279efa0);
}

// XP2 pending 0x279efd0
int32_t IPlayerCities::lGetNextCapturedCity(lua_State * L) {
    /* XP2 assembly
    0x279efd0: push   rbx
    0x279efd1: mov    rbx,rdi
    0x279efd4: mov    esi,0x1
    0x279efd9: mov    edx,0x1
    0x279efde: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279efe3: mov    rdi,rax
    0x279efe6: call   1ed0be0 <GameCore::Cache::Player::Cities::GetNextCapturedCity() const@plt>
    0x279efeb: mov    rdi,rbx
    0x279efee: mov    rsi,rax
    0x279eff1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279eff6: mov    eax,0x1
    0x279effb: pop    rbx
    0x279effc: ret
    */
    xp2::unimplemented(0x279efd0);
}

// XP2 pending 0x279f000
int32_t IPlayerCities::lGetFirstRangedAttackCity(lua_State * L) {
    /* XP2 assembly
    0x279f000: push   rbx
    0x279f001: mov    rbx,rdi
    0x279f004: mov    esi,0x1
    0x279f009: mov    edx,0x1
    0x279f00e: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279f013: mov    rdi,rax
    0x279f016: call   1efb070 <GameCore::Cache::Player::Cities::GetFirstRangedAttackCity() const@plt>
    0x279f01b: mov    rdi,rbx
    0x279f01e: mov    rsi,rax
    0x279f021: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279f026: mov    eax,0x1
    0x279f02b: pop    rbx
    0x279f02c: ret
    */
    xp2::unimplemented(0x279f000);
}

// XP2 pending 0x279f030
int32_t IPlayerCities::lFindClosest(lua_State * L) {
    /* XP2 assembly
    0x279f030: push   r15
    0x279f032: push   r14
    0x279f034: push   r12
    0x279f036: push   rbx
    0x279f037: sub    rsp,0x18
    0x279f03b: mov    r15,rdi
    0x279f03e: mov    esi,0x1
    0x279f043: mov    edx,0x1
    0x279f048: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279f04d: mov    r14,rax
    0x279f050: lea    r12,[rsp+0x8]
    0x279f055: mov    rdi,r12
    0x279f058: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x279f05d: xor    ebx,ebx
    0x279f05f: mov    edx,0x2
    0x279f064: xor    ecx,ecx
    0x279f066: xor    r8d,r8d
    0x279f069: mov    rdi,r15
    0x279f06c: mov    rsi,r12
    0x279f06f: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x279f074: test   al,al
    0x279f076: je     279f0b6
    0x279f078: lea    rbx,[rsp+0x10]
    0x279f07d: lea    rsi,[rsp+0x8]
    0x279f082: mov    rdi,rbx
    0x279f085: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279f08a: lea    rdx,[rsp+0x4]
    0x279f08f: mov    rdi,r14
    0x279f092: mov    rsi,rbx
    0x279f095: call   1eeed40 <GameCore::Cache::Player::Cities::FindClosest(GameCore::PlotCoord, int*) const@plt>
    0x279f09a: mov    rdi,r15
    0x279f09d: mov    rsi,rax
    0x279f0a0: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279f0a5: mov    esi,DWORD PTR [rsp+0x4]
    0x279f0a9: mov    rdi,r15
    0x279f0ac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279f0b1: mov    ebx,0x2
    0x279f0b6: mov    eax,ebx
    0x279f0b8: add    rsp,0x18
    0x279f0bc: pop    rbx
    0x279f0bd: pop    r12
    0x279f0bf: pop    r14
    0x279f0c1: pop    r15
    0x279f0c3: ret
    */
    xp2::unimplemented(0x279f030);
}

// XP2 pending 0x279f0d0
int32_t IPlayerCities::lIsCityWithinRange(lua_State * L) {
    /* XP2 assembly
    0x279f0d0: push   rbp
    0x279f0d1: push   r15
    0x279f0d3: push   r14
    0x279f0d5: push   rbx
    0x279f0d6: sub    rsp,0x18
    0x279f0da: mov    rbx,rdi
    0x279f0dd: mov    esi,0x1
    0x279f0e2: mov    edx,0x1
    0x279f0e7: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279f0ec: mov    r14,rax
    0x279f0ef: lea    r15,[rsp+0x8]
    0x279f0f4: mov    rdi,r15
    0x279f0f7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x279f0fc: lea    r8,[rsp+0x4]
    0x279f101: mov    edx,0x2
    0x279f106: mov    ecx,0x1
    0x279f10b: mov    rdi,rbx
    0x279f10e: mov    rsi,r15
    0x279f111: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x279f116: mov    ecx,eax
    0x279f118: xor    eax,eax
    0x279f11a: test   cl,cl
    0x279f11c: je     279f15b
    0x279f11e: mov    esi,DWORD PTR [rsp+0x4]
    0x279f122: mov    rdi,rbx
    0x279f125: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279f12a: mov    ebp,eax
    0x279f12c: lea    r15,[rsp+0x10]
    0x279f131: lea    rsi,[rsp+0x8]
    0x279f136: mov    rdi,r15
    0x279f139: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279f13e: mov    rdi,r14
    0x279f141: mov    rsi,r15
    0x279f144: mov    edx,ebp
    0x279f146: call   1e5a3e0 <GameCore::Cache::Player::Cities::IsCityWithinRange(GameCore::PlotCoord, int) const@plt>
    0x279f14b: movzx  esi,al
    0x279f14e: mov    rdi,rbx
    0x279f151: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279f156: mov    eax,0x1
    0x279f15b: add    rsp,0x18
    0x279f15f: pop    rbx
    0x279f160: pop    r14
    0x279f162: pop    r15
    0x279f164: pop    rbp
    0x279f165: ret
    */
    xp2::unimplemented(0x279f0d0);
}

// Linux XP2 RVA 0x279f170
IPlayerCities::IPlayerCities() = default;

// Linux XP2 RVA 0x279e980
const char* IPlayerCities::GetTypeName() { return "CachePlayerCities"; }

// Linux XP2 RVA 0x279ecb0
void IPlayerCities::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
