#include "GameCore/Cache/Lua/IBarbarians.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276efe0
void IBarbarians::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IBarbarians>();
}

// Linux XP2 RVA 0x276f060
void IBarbarians::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetTribeIndexAtLocation", lGetTribeIndexAtLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeType", lGetTribeType);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeNameType", lGetTribeNameType);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeCampLocation", lGetTribeCampLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeConversionPointsRequired", lGetTribeConversionPointsRequired);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeConversionPoints", lGetTribeConversionPoints);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeConversionPercent", lGetTribeConversionPercent);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeConversionDisabledHelp", lGetTribeConversionDisabledHelp);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeBribeTurnsRemaining", lGetTribeBribeTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeInciteTargetPlayer", lGetTribeInciteTargetPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeInciteSourcePlayer", lGetTribeInciteSourcePlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeInciteCost", lGetTribeInciteCost);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeInciteTargets", lGetTribeInciteTargets);
    GameCore::Lua::detail::setMethod(L, t, "GetTribeRansomUnit", lGetTribeRansomUnit);
    GameCore::Lua::detail::setMethod(L, t, "IsClanExcludeUnitType", lIsClanExcludeUnitType);
}

// XP2 pending 0x276f310
int32_t IBarbarians::lGetTribeCampLocation(lua_State * L) {
    /* XP2 assembly
    0x276f310: push   r14
    0x276f312: push   rbx
    0x276f313: push   rax
    0x276f314: mov    rbx,rdi
    0x276f317: mov    esi,0x1
    0x276f31c: mov    edx,0x1
    0x276f321: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f326: mov    r14,rax
    0x276f329: mov    esi,0x2
    0x276f32e: mov    rdi,rbx
    0x276f331: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f336: mov    rdi,rsp
    0x276f339: mov    rsi,r14
    0x276f33c: mov    edx,eax
    0x276f33e: call   1e4d7d0 <GameCore::Cache::Barbarian::Manager::GetTribeCampLocation(int) const@plt>
    0x276f343: mov    esi,DWORD PTR [rsp]
    0x276f346: mov    rdi,rbx
    0x276f349: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276f34e: mov    esi,DWORD PTR [rsp+0x4]
    0x276f352: mov    rdi,rbx
    0x276f355: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276f35a: mov    eax,0x2
    0x276f35f: add    rsp,0x8
    0x276f363: pop    rbx
    0x276f364: pop    r14
    0x276f366: ret
    */
    xp2::unimplemented(0x276f310);
}

// XP2 pending 0x276f370
int32_t IBarbarians::lGetTribeConversionDisabledHelp(lua_State * L) {
    /* XP2 assembly
    0x276f370: push   rbp
    0x276f371: push   r14
    0x276f373: push   rbx
    0x276f374: sub    rsp,0x80
    0x276f37b: mov    r14,rdi
    0x276f37e: mov    esi,0x1
    0x276f383: mov    edx,0x1
    0x276f388: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f38d: mov    rbp,rax
    0x276f390: mov    esi,0x2
    0x276f395: mov    rdi,r14
    0x276f398: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f39d: mov    rbx,rsp
    0x276f3a0: mov    rdi,rbx
    0x276f3a3: mov    rsi,rbp
    0x276f3a6: mov    edx,eax
    0x276f3a8: call   1f2dd00 <GameCore::Cache::Barbarian::Manager::GetTribeConversionDisabledHelp(int) const@plt>
    0x276f3ad: mov    rdi,rbx
    0x276f3b0: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x276f3b5: xor    ebp,ebp
    0x276f3b7: test   al,al
    0x276f3b9: jne    276f3d3
    0x276f3bb: mov    rdi,rsp
    0x276f3be: call   1e68110 <Localization::String::toUTF8()@plt>
    0x276f3c3: mov    ebp,0x1
    0x276f3c8: mov    rdi,r14
    0x276f3cb: mov    rsi,rax
    0x276f3ce: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276f3d3: mov    rdi,rsp
    0x276f3d6: call   1e2f960 <Localization::String::~String()@plt>
    0x276f3db: mov    eax,ebp
    0x276f3dd: add    rsp,0x80
    0x276f3e4: pop    rbx
    0x276f3e5: pop    r14
    0x276f3e7: pop    rbp
    0x276f3e8: ret
    0x276f3e9: mov    rbx,rax
    0x276f3ec: mov    rdi,rsp
    0x276f3ef: call   1e2f960 <Localization::String::~String()@plt>
    0x276f3f4: mov    rdi,rbx
    0x276f3f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x276f370);
}

// XP2 pending 0x276f400
int32_t IBarbarians::lGetTribeInciteTargets(lua_State * L) {
    /* XP2 assembly
    0x276f400: push   rbp
    0x276f401: push   r15
    0x276f403: push   r14
    0x276f405: push   rbx
    0x276f406: sub    rsp,0x28
    0x276f40a: mov    r14,rdi
    0x276f40d: mov    esi,0x1
    0x276f412: mov    edx,0x1
    0x276f417: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f41c: mov    r15,rax
    0x276f41f: mov    esi,0x2
    0x276f424: mov    rdi,r14
    0x276f427: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f42c: mov    ebp,eax
    0x276f42e: mov    esi,0x3
    0x276f433: mov    rdi,r14
    0x276f436: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x276f43b: mov    ecx,0xffffffff
    0x276f440: test   eax,eax
    0x276f442: jne    276f453
    0x276f444: mov    esi,0x3
    0x276f449: mov    rdi,r14
    0x276f44c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f451: mov    ecx,eax
    0x276f453: lea    rbx,[rsp+0x8]
    0x276f458: mov    rdi,rbx
    0x276f45b: mov    rsi,r15
    0x276f45e: mov    edx,ebp
    0x276f460: call   1f2d2e0 <GameCore::Cache::Barbarian::Manager::GetTribeInciteTargets(int, GameCore::PlayerTypes) const@plt>
    0x276f465: mov    rdi,rbx
    0x276f468: call   1e5c150 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::size() const@plt>
    0x276f46d: xor    edx,edx
    0x276f46f: mov    rdi,r14
    0x276f472: mov    esi,eax
    0x276f474: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276f479: lea    rbp,[rsp+0x8]
    0x276f47e: mov    rdi,rbp
    0x276f481: call   1e94c50 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::begin()@plt>
    0x276f486: mov    rbx,rax
    0x276f489: mov    rdi,rbp
    0x276f48c: call   1f96030 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::end()@plt>
    0x276f491: mov    r15,rax
    0x276f494: cmp    rbx,r15
    0x276f497: je     276f4c5
    0x276f499: mov    ebp,0x1
    0x276f49e: xchg   ax,ax
    0x276f4a0: mov    esi,DWORD PTR [rbx]
    0x276f4a2: mov    rdi,r14
    0x276f4a5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276f4aa: mov    esi,0xfffffffe
    0x276f4af: mov    rdi,r14
    0x276f4b2: mov    edx,ebp
    0x276f4b4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276f4b9: add    ebp,0x1
    0x276f4bc: add    rbx,0x4
    0x276f4c0: cmp    r15,rbx
    0x276f4c3: jne    276f4a0
    0x276f4c5: lea    rdi,[rsp+0x8]
    0x276f4ca: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x276f4cf: mov    eax,0x1
    0x276f4d4: add    rsp,0x28
    0x276f4d8: pop    rbx
    0x276f4d9: pop    r14
    0x276f4db: pop    r15
    0x276f4dd: pop    rbp
    0x276f4de: ret
    0x276f4df: jmp    276f4e1
    0x276f4e1: mov    rbx,rax
    0x276f4e4: lea    rdi,[rsp+0x8]
    0x276f4e9: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x276f4ee: mov    rdi,rbx
    0x276f4f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x276f400);
}

// XP2 pending 0x276f500
int32_t IBarbarians::lGetTribeRansomUnit(lua_State * L) {
    /* XP2 assembly
    0x276f500: push   rbp
    0x276f501: push   r15
    0x276f503: push   r14
    0x276f505: push   rbx
    0x276f506: push   rax
    0x276f507: mov    rbx,rdi
    0x276f50a: mov    r14d,0x1
    0x276f510: mov    esi,0x1
    0x276f515: mov    edx,0x1
    0x276f51a: call   1e50a10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x276f51f: mov    r15,rax
    0x276f522: mov    esi,0x2
    0x276f527: mov    rdi,rbx
    0x276f52a: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f52f: mov    ebp,eax
    0x276f531: mov    esi,0x3
    0x276f536: mov    rdi,rbx
    0x276f539: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x276f53e: mov    rdi,r15
    0x276f541: mov    esi,ebp
    0x276f543: mov    edx,eax
    0x276f545: call   1f23700 <GameCore::Cache::Barbarian::Manager::GetTribeRansomUnit(int, GameCore::PlayerTypes) const@plt>
    0x276f54a: test   rax,rax
    0x276f54d: je     276f55c
    0x276f54f: mov    rdi,rbx
    0x276f552: mov    rsi,rax
    0x276f555: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x276f55a: jmp    276f55f
    0x276f55c: xor    r14d,r14d
    0x276f55f: mov    eax,r14d
    0x276f562: add    rsp,0x8
    0x276f566: pop    rbx
    0x276f567: pop    r14
    0x276f569: pop    r15
    0x276f56b: pop    rbp
    0x276f56c: ret
    */
    xp2::unimplemented(0x276f500);
}

// Linux XP2 RVA 0x276f570
IBarbarians::IBarbarians() = default;

// XP2 pending 0x276f590
int32_t IBarbarians::lGetTribeIndexAtLocation(lua_State * L) {
    /* XP2 assembly
    0x276f590: mov    rsi,QWORD PTR [rip+0x13ae6c1]        # 3b1dc58 <GameCore::Cache::Barbarian::Manager::GetTribeIndexAtLocation(int, int) const+0x1415248>
    0x276f597: xor    edx,edx
    0x276f599: jmp    1e08190 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int, int) const)@plt>
    */
    xp2::unimplemented(0x276f590);
}

// XP2 pending 0x276f5a0
int32_t IBarbarians::lGetTribeType(lua_State * L) {
    /* XP2 assembly
    0x276f5a0: mov    rsi,QWORD PTR [rip+0x139f041]        # 3b0e5e8 <GameCore::Cache::Barbarian::Manager::GetTribeType(int) const+0x1405b88>
    0x276f5a7: xor    edx,edx
    0x276f5a9: jmp    1f68d30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::BarbarianTribeTypes, int>(lua_State*, GameCore::BarbarianTribeTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f5a0);
}

// XP2 pending 0x276f5b0
int32_t IBarbarians::lGetTribeNameType(lua_State * L) {
    /* XP2 assembly
    0x276f5b0: mov    rsi,QWORD PTR [rip+0x13ac0c9]        # 3b1b680 <GameCore::Cache::Barbarian::Manager::GetTribeNameType(int) const+0x1412bf0>
    0x276f5b7: xor    edx,edx
    0x276f5b9: jmp    1eec7e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::BarbarianNameTypes, int>(lua_State*, GameCore::BarbarianNameTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f5b0);
}

// XP2 pending 0x276f5c0
int32_t IBarbarians::lGetTribeConversionPointsRequired(lua_State * L) {
    /* XP2 assembly
    0x276f5c0: mov    rsi,QWORD PTR [rip+0x13afc11]        # 3b1f1d8 <GameCore::Cache::Barbarian::Manager::GetTribeConversionPointsRequired(int) const+0x14166d8>
    0x276f5c7: xor    edx,edx
    0x276f5c9: jmp    1faaef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f5c0);
}

// XP2 pending 0x276f5d0
int32_t IBarbarians::lGetTribeConversionPoints(lua_State * L) {
    /* XP2 assembly
    0x276f5d0: mov    rsi,QWORD PTR [rip+0x13aa039]        # 3b19610 <GameCore::Cache::Barbarian::Manager::GetTribeConversionPoints(int) const+0x1410ae0>
    0x276f5d7: xor    edx,edx
    0x276f5d9: jmp    1faaef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f5d0);
}

// XP2 pending 0x276f5e0
int32_t IBarbarians::lGetTribeConversionPercent(lua_State * L) {
    /* XP2 assembly
    0x276f5e0: mov    rsi,QWORD PTR [rip+0x13a4a39]        # 3b14020 <GameCore::Cache::Barbarian::Manager::GetTribeConversionPercent(int) const+0x140b4c0>
    0x276f5e7: xor    edx,edx
    0x276f5e9: jmp    1faaef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f5e0);
}

// XP2 pending 0x276f5f0
int32_t IBarbarians::lGetTribeBribeTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x276f5f0: mov    rsi,QWORD PTR [rip+0x139aae1]        # 3b0a0d8 <GameCore::Cache::Barbarian::Manager::GetTribeBribeTurnsRemaining(int, GameCore::PlayerTypes) const+0x14014a8>
    0x276f5f7: xor    edx,edx
    0x276f5f9: jmp    1f5b150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276f5f0);
}

// XP2 pending 0x276f600
int32_t IBarbarians::lGetTribeInciteTargetPlayer(lua_State * L) {
    /* XP2 assembly
    0x276f600: mov    rsi,QWORD PTR [rip+0x13b1139]        # 3b20740 <GameCore::Cache::Barbarian::Manager::GetTribeInciteTargetPlayer(int) const+0x1417a80>
    0x276f607: xor    edx,edx
    0x276f609: jmp    1f20fa0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f600);
}

// XP2 pending 0x276f610
int32_t IBarbarians::lGetTribeInciteSourcePlayer(lua_State * L) {
    /* XP2 assembly
    0x276f610: mov    rsi,QWORD PTR [rip+0x139cc59]        # 3b0c270 <GameCore::Cache::Barbarian::Manager::GetTribeInciteSourcePlayer(int) const+0x1403560>
    0x276f617: xor    edx,edx
    0x276f619: jmp    1f20fa0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::*)(int) const)@plt>
    */
    xp2::unimplemented(0x276f610);
}

// XP2 pending 0x276f620
int32_t IBarbarians::lGetTribeInciteCost(lua_State * L) {
    /* XP2 assembly
    0x276f620: mov    rsi,QWORD PTR [rip+0x13b14e1]        # 3b20b08 <GameCore::Cache::Barbarian::Manager::GetTribeInciteCost(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const+0x1417da8>
    0x276f627: xor    edx,edx
    0x276f629: jmp    1f413d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<int, int, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x276f620);
}

// XP2 pending 0x276f630
int32_t IBarbarians::lIsClanExcludeUnitType(lua_State * L) {
    /* XP2 assembly
    0x276f630: mov    rsi,QWORD PTR [rip+0x13b23d9]        # 3b21a10 <GameCore::Cache::Barbarian::Manager::IsClanExcludeUnitType(GameCore::UnitTypes) const+0x1418b00>
    0x276f637: xor    edx,edx
    0x276f639: jmp    1e669c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>::BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State*, bool (GameCore::Cache::Barbarian::Manager::*)(GameCore::UnitTypes) const)@plt>
    */
    xp2::unimplemented(0x276f630);
}

// Linux XP2 RVA 0x276f050
void IBarbarians::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276ff30
const char* IBarbarians::GetTypeName() { return "CacheBarbarians"; }

} // namespace GameCore::Cache::Lua
